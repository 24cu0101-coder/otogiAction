
#include "MinionsHitReactionComponent.h"

#include "MinionsCharacter.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "AIController.h"
#include "BrainComponent.h"

#include "TimerManager.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"

#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"


UMinionsHitReactionComponent::UMinionsHitReactionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	CurrentStance = MaxStance;
}


// =========================================
// Stance追加
// =========================================

void UMinionsHitReactionComponent::AddStance(float Value)
{
	// 大スタン中はStanceを減らさない
	if (bIsStunned)
	{
		return;
	}

	// 姿勢崩壊済みなら処理しない
	if (bStanceBroken)
	{
		return;
	}

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (Minion && Minion->IsDead())
	{
		return;
	}

	CurrentStance -= Value;

	CurrentStance = FMath::Clamp(
		CurrentStance,
		0.f,
		MaxStance
	);

	// 姿勢崩壊前だけ軽い怯み
	if (CurrentStance > 0.f)
	{
		TryPlayLightHit();
	}
}


// Stance Break
bool UMinionsHitReactionComponent::IsStanceBreak() const
{
	return CurrentStance <= 0.f;
}


// Stance Reset
void UMinionsHitReactionComponent::ResetStance()
{
	CurrentStance = MaxStance;
	bStanceBroken = false;
}


// =========================================
// 大きい怯み
// =========================================

void UMinionsHitReactionComponent::PlayHitReaction(float DamageAmount)
{
	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	// 盾崩しスタン中は通常怯みを発生させない
	if (bIsShieldBreakStunned)
	{
		return;
	}

	// 攻撃中は軽い怯みを発生させない
	if (Minion && Minion->bIsAttackInProgress)
	{
		return;
	}

	if (Minion && Minion->IsDead())
	{
		return;
	}

	if (Minion)
	{
		if (Minion->IsAttacking())
		{
			Minion->SetIsAttacking(false);
			Minion->StopAnimMontage();
		}
	}

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	float Dot = FVector::DotProduct(
		Character->GetActorForwardVector(),
		HitDirection
	);

	if (Dot > 0)
	{
		if (FrontHitMontage)
		{
			Character->PlayAnimMontage(FrontHitMontage);
		}
	}
	else
	{
		if (BackHitMontage)
		{
			Character->PlayAnimMontage(BackHitMontage);
		}
	}
}


// =========================================
// FearMax
// =========================================

void UMinionsHitReactionComponent::OnFearMax()
{
	Super::OnFearMax();
}


// =========================================
// 通常スタン
// =========================================

void UMinionsHitReactionComponent::OnStunMax()
{
	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (Minion && Minion->IsDead())
	{
		return;
	}

	Super::OnStunMax();

	StopMovement();
	StopAI();

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (Character && StunKnockdownMontage)
	{
		Character->PlayAnimMontage(StunKnockdownMontage);
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			StunRecoverTimerHandle,
			this,
			&UMinionsHitReactionComponent::RecoverFromStun,
			StunDownDuration,
			false
		);
	}
}


// 通常スタン復帰
void UMinionsHitReactionComponent::RecoverFromStun()
{
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (Minion && Minion->IsDead())
	{
		return;
	}

	// 起き上がりモーションがある場合
	if (GetUpMontage)
	{
		Character->PlayAnimMontage(GetUpMontage);

		float MontageLength =
			GetUpMontage->GetPlayLength();

		if (GetWorld())
		{
			GetWorld()->GetTimerManager().SetTimer(
				GetUpTimerHandle,
				this,
				&UMinionsHitReactionComponent::FinishRecover,
				MontageLength,
				false
			);
		}
	}
	else
	{
		FinishRecover();
	}
}


// =========================================
// 移動停止
// =========================================

void UMinionsHitReactionComponent::StopMovement()
{
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	UCharacterMovementComponent* Move =
		Character->GetCharacterMovement();

	if (Move)
	{
		Move->StopMovementImmediately();
		Move->SetMovementMode(MOVE_None);
	}
}


// =========================================
// AI停止
// =========================================

void UMinionsHitReactionComponent::StopAI()
{
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	AAIController* AI =
		Cast<AAIController>(Character->GetController());

	if (AI)
	{
		AI->StopMovement();

		if (AI->BrainComponent)
		{
			AI->BrainComponent->StopLogic(
				TEXT("Stun")
			);
		}
	}
}


// =========================================
// AI復帰
// =========================================

void UMinionsHitReactionComponent::RestartAI()
{
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (Minion && Minion->IsDead())
	{
		return;
	}

	if (UCharacterMovementComponent* Move =
		Character->GetCharacterMovement())
	{
		Move->SetMovementMode(MOVE_Walking);
	}

	AAIController* AI =
		Cast<AAIController>(Character->GetController());

	if (!AI)
	{
		return;
	}

	AI->StopMovement();

	if (AI->BrainComponent)
	{
		AI->BrainComponent->RestartLogic();
	}
}


// =========================================
// 攻撃方向
// =========================================

void UMinionsHitReactionComponent::SetHitDirection(AActor* Attacker)
{
	if (!Attacker || !GetOwner())
	{
		return;
	}

	FVector Direction =
		Attacker->GetActorLocation() -
		GetOwner()->GetActorLocation();

	Direction.Z = 0.f;

	HitDirection = Direction.GetSafeNormal();
}


// =========================================
// 軽い怯み
// =========================================

void UMinionsHitReactionComponent::TryPlayLightHit()
{
	// 大スタン中は小スタンを再生しない
	if (bIsStunned || bIsShieldBreakStunned)
	{
		return;
	}

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (Minion && Minion->IsDead())
	{
		return;
	}

	// 攻撃中は軽い怯みを発生させない
	if (Minion && Minion->bIsAttackInProgress)
	{
		return;
	}

	if (Minion)
	{
		if (Minion->IsAttacking())
		{
			Minion->SetIsAttacking(false);
			Minion->StopAnimMontage();
		}
	}

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	// 35%判定
	float RandomValue = FMath::FRand();

	if (RandomValue > LightHitChance)
	{
		return;
	}

	float Dot = FVector::DotProduct(
		Character->GetActorForwardVector(),
		HitDirection
	);

	// 正面軽いHit
	if (Dot > 0)
	{
		if (LightFrontHitMontage)
		{
			Character->PlayAnimMontage(LightFrontHitMontage);
		}
	}
	// 背面軽いHit
	else
	{
		if (LightBackHitMontage)
		{
			Character->PlayAnimMontage(LightBackHitMontage);
		}
	}
}


// =========================================
// Stance状態
// =========================================

void UMinionsHitReactionComponent::SetStanceBroken(bool Value)
{
	bStanceBroken = Value;
}


bool UMinionsHitReactionComponent::IsStanceBroken() const
{
	return bStanceBroken;
}


// =========================================
// 通常スタン復帰完了
// =========================================

void UMinionsHitReactionComponent::FinishRecover()
{
	ResetStun();
	RestartAI();
}


// =========================================
// 盾崩しスタン開始
// =========================================

void UMinionsHitReactionComponent::PlayShieldBreakStun()
{
	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Minion || !Character || Minion->IsDead())
	{
		return;
	}

	// すでに盾崩しスタン中ならタイマーを更新
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(
			ShieldBreakStunTimerHandle
		);
	}

	bIsShieldBreakStunned = true;

	// 盾ガードを解除
	EndShieldGuard();

	// 攻撃中なら攻撃をキャンセル
	if (Minion->IsAttacking())
	{
		Minion->CancelAttack();
	}

	// 移動とAIを停止
	StopMovement();
	StopAI();

	// 専用スタンMontage再生
	if (ShieldBreakStunMontage)
	{
		Character->PlayAnimMontage(
			ShieldBreakStunMontage
		);
	}

	// 指定時間後に復帰
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			ShieldBreakStunTimerHandle,
			this,
			&UMinionsHitReactionComponent::RecoverFromShieldBreakStun,
			ShieldBreakStunDuration,
			false
		);
	}
}


// =========================================
// 盾崩しスタン中か確認
// =========================================

bool UMinionsHitReactionComponent::IsShieldBreakStunned() const
{
	return bIsShieldBreakStunned;
}


// =========================================
// 盾崩しスタン復帰
// =========================================

void UMinionsHitReactionComponent::RecoverFromShieldBreakStun()
{
	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Minion || !Character || Minion->IsDead())
	{
		bIsShieldBreakStunned = false;
		return;
	}

	// 専用スタンMontageを停止
	if (Character->GetMesh() && ShieldBreakStunMontage)
	{
		if (UAnimInstance* AnimInstance =
			Character->GetMesh()->GetAnimInstance())
		{
			AnimInstance->Montage_Stop(
				0.15f,
				ShieldBreakStunMontage
			);
		}
	}

	bIsShieldBreakStunned = false;

	// 移動とAIを再開
	RestartAI();
}


// =========================================
// スタン復帰処理キャンセル
// =========================================

void UMinionsHitReactionComponent::CancelStunRecovery()
{
	if (!GetWorld())
	{
		return;
	}

	// 通常スタン復帰タイマー停止
	GetWorld()->GetTimerManager().ClearTimer(
		StunRecoverTimerHandle
	);

	// 起き上がりタイマー停止
	GetWorld()->GetTimerManager().ClearTimer(
		GetUpTimerHandle
	);

	// 盾崩しスタンタイマー停止
	GetWorld()->GetTimerManager().ClearTimer(
		ShieldBreakStunTimerHandle
	);

	bIsShieldBreakStunned = false;

	// 起き上がりモーションを停止
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (Character && Character->GetMesh())
	{
		if (UAnimInstance* AnimInstance =
			Character->GetMesh()->GetAnimInstance())
		{
			if (GetUpMontage)
			{
				AnimInstance->Montage_Stop(
					0.0f,
					GetUpMontage
				);
			}

			if (ShieldBreakStunMontage)
			{
				AnimInstance->Montage_Stop(
					0.0f,
					ShieldBreakStunMontage
				);
			}
		}
	}
}


// =========================================
// 盾ガード入力
// =========================================

void UMinionsHitReactionComponent::PlayShieldGuard()
{
	// 盾崩しスタン中は盾を構えない
	if (bIsShieldBreakStunned)
	{
		return;
	}

	// プレイヤーがカウンター攻撃中なら盾を構えない
	APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (PlayerPawn)
	{
		UAbilitySystemComponent* PlayerASC =
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(
				PlayerPawn
			);

		if (PlayerASC)
		{
			const FGameplayTag CounterTag =
				FGameplayTag::RequestGameplayTag(
					FName("IsDodge.Counter")
				);

			if (PlayerASC->HasMatchingGameplayTag(CounterTag))
			{
				return;
			}
		}
	}

	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character || Character->IsPendingKillPending())
	{
		return;
	}

	bool bIsMontagePlaying = false;

	if (Character->GetMesh() && ShieldGuardMontage)
	{
		if (UAnimInstance* AnimInstance =
			Character->GetMesh()->GetAnimInstance())
		{
			bIsMontagePlaying =
				AnimInstance->Montage_IsPlaying(
					ShieldGuardMontage
				);
		}
	}

	// 最初の入力時、またはモンタージュが中断されていた場合は盾を構える
	if (!bIsShieldGuarding || !bIsMontagePlaying)
	{
		StartShieldGuard();
	}

	if (!bIsShieldGuarding)
	{
		return;
	}

	// ガード解除タイマーをリセット
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(
			ShieldGuardEndTimerHandle
		);

		GetWorld()->GetTimerManager().SetTimer(
			ShieldGuardEndTimerHandle,
			this,
			&UMinionsHitReactionComponent::EndShieldGuard,
			ShieldGuardDuration,
			false
		);
	}
}


// =========================================
// ガード開始
// =========================================

void UMinionsHitReactionComponent::StartShieldGuard()
{
	// 盾崩しスタン中は盾を構えない
	if (bIsShieldBreakStunned)
	{
		return;
	}

	// プレイヤーがカウンター攻撃中なら盾を構えない
	APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (PlayerPawn)
	{
		UAbilitySystemComponent* PlayerASC =
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(
				PlayerPawn
			);

		if (PlayerASC)
		{
			const FGameplayTag CounterTag =
				FGameplayTag::RequestGameplayTag(
					FName("IsDodge.Counter")
				);

			if (PlayerASC->HasMatchingGameplayTag(CounterTag))
			{
				EndShieldGuard();
				return;
			}
		}
	}

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(GetOwner());

	if (!Minion || !ShieldGuardMontage)
	{
		return;
	}

	// 盾を構える瞬間に敵が攻撃中ならキャンセル
	if (Minion->IsAttacking())
	{
		Minion->CancelAttack();
	}

	// ガード開始
	bIsShieldGuarding = true;

	Minion->PlayAnimMontage(ShieldGuardMontage);

	// 前のタイマーを解除
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(
			ShieldGuardHoldTimerHandle
		);

		// 0.55秒後に一時停止
		GetWorld()->GetTimerManager().SetTimer(
			ShieldGuardHoldTimerHandle,
			[this]()
			{
				// スタン中なら何もしない
				if (bIsShieldBreakStunned)
				{
					return;
				}

				ACharacter* OwnerCharacter =
					Cast<ACharacter>(GetOwner());

				if (!OwnerCharacter ||
					!bIsShieldGuarding ||
					!OwnerCharacter->GetMesh())
				{
					return;
				}

				UAnimInstance* AnimInstance =
					OwnerCharacter->GetMesh()->GetAnimInstance();

				if (AnimInstance && ShieldGuardMontage)
				{
					AnimInstance->Montage_Pause(
						ShieldGuardMontage
					);
				}
			},
			0.55f,
			false
		);
	}
}


// =========================================
// ガード解除
// =========================================

void UMinionsHitReactionComponent::EndShieldGuard()
{
	ACharacter* Character =
		Cast<ACharacter>(GetOwner());

	if (!Character)
	{
		return;
	}

	bIsShieldGuarding = false;

	if (GetWorld())
	{
		// 盾を構えるタイマーを停止
		GetWorld()->GetTimerManager().ClearTimer(
			ShieldGuardHoldTimerHandle
		);

		// ガード解除タイマーを停止
		GetWorld()->GetTimerManager().ClearTimer(
			ShieldGuardEndTimerHandle
		);
	}

	if (Character->GetMesh())
	{
		UAnimInstance* AnimInstance =
			Character->GetMesh()->GetAnimInstance();

		if (AnimInstance && ShieldGuardMontage)
		{
			AnimInstance->Montage_Stop(
				0.2f,
				ShieldGuardMontage
			);
		}
	}
}
