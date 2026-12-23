#include "MinionsCharacter.h"
#include "minionsAttackComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "OtogiAction/Component/Status/StatusComponent.h"
#include "Ability/GA_minionsAttack_Normal.h"
#include "Ability/GA_minionsAttack_Middle.h"
#include "Ability/GA_minionsAttack_Strong.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "InputCoreTypes.h"
#include "BrainComponent.h"
#include "../Orb/OrbActor.h"
#include "Components/WidgetComponent.h"
#include "../UI/EnemyHPWidget.h"
#include "OtogiAction/Component/Collision/SphereCollisionComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "OtogiAction/GameFlow/Actor/tutorialActor.h"
#include "OtogiAction/minions/MinionsHitReactionComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "TimerManager.h"
#include "Components/CapsuleComponent.h"
#include "OtogiAction/PlayerCharacter/HitReactionComponent.h"

AMinionsCharacter::AMinionsCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	//ステータス
	StatusComponent = CreateDefaultSubobject<UStatusComponent>(TEXT("StatusComponent"));

	//攻撃コンポーネント
	AttackComponent = CreateDefaultSubobject<UminionsAttackComponent>(TEXT("AttackComponent"));

	//GASコンポーネント生成
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));

	//オーブスポーンコンポーネント
	OrbSpawnComponent = CreateDefaultSubobject<UOrbSpawnComponent>(TEXT("OrbSpawnComponent"));

	//Audioコンポーネント
	CharacterAudioComponent = CreateDefaultSubobject<UCharacterAudioComponent>(TEXT("CharacterAudioComponent"));

	//SphereCollisonComponent
	SphereCollisionComponent = CreateDefaultSubobject<USphereCollisionComponent>(TEXT("SphereCollisionComponent"));

	//HitReaction
	HitReactionComponent = CreateDefaultSubobject<UMinionsHitReactionComponent>(TEXT("HitReactionComponent"));

	//HPwidget
	/*HPWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HPWidget"));

	HPWidgetComponent->SetupAttachment(RootComponent);

	HPWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 120.f));

	HPWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);*/

	//盾
	ShieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShieldMesh"));

	ShieldMesh->SetupAttachment(GetMesh(), TEXT("ShieldSocket"));

	ShieldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;
}

UAbilitySystemComponent* AMinionsCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMinionsCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//UpdateHPWidgetVisibility();
}

void AMinionsCharacter::BeginPlay()
{
	Super::BeginPlay();

	//盾の耐久値を初期化
	CurrentShieldDurability = MaxShieldDurability;

	//プレイヤーが金太郎状態ならフラグOn
	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		if (PlayerPawn->ActorHasTag(FName("KintaroActive")))
		{
			bIsKintaroSkillActive = true;
		}
	}

	GetWorld()->GetTimerManager().SetTimer(ShieldInputTimerHandle, this, &AMinionsCharacter::CheckShieldGuardInput, 0.02f, true);

	//Kintaro専用敵はゲーム開始時はダメージ無効
	if (bKintaroOnlyEnemy)
	{
		bCanTakeDamage = false;

	}

	//ダメージを受けたらOnDamageを呼ぶ
	OnTakeAnyDamage.AddDynamic(this, &AMinionsCharacter::OnDamage);

	if (StatusComponent)
	{
		StatusComponent->OnDead.AddDynamic(this, &AMinionsCharacter::Dead);

		//HP変更時にHPバー更新
		StatusComponent->OnDamaged.AddDynamic(this, &AMinionsCharacter::UpdateHPWidget);
	}
	if (!AbilitySystemComponent)
	{
		return;
	}

	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	GiveDefaultAbilities();

	//AttackComponent->Attack();

	/*if (UEnemyHPWidget* HPWidget = Cast<UEnemyHPWidget>(HPWidgetComponent->GetUserWidgetObject()))
	{
		HPWidget->SetHP(StatusComponent->GetCurrentHP(), StatusComponent->GetMaxHP());
	}*/
}

void AMinionsCharacter::GiveDefaultAbilities()
{
	if (!AbilitySystemComponent)
	{
		return;
	}
	if (HasAuthority())
	{
		int32 InputID = 0;

		//ブループリント側で設定されたアビリティをループで全て付与
		for (TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
		{
			if (AbilityClass)
			{
				AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass, 1, InputID));

				InputID++;
			}
		}
	}
}

void AMinionsCharacter::OnDamage(
	AActor* DamagedActor,
	float Damage,
	const UDamageType* DamageType,
	AController* InstigatedBy,
	AActor* DamageCauser)
{
	// プレイヤーを取得
	APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	// プレイヤーのASCを取得
	UAbilitySystemComponent* PlayerASC = nullptr;

	if (PlayerPawn)
	{
		PlayerASC =
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(PlayerPawn);
	}

	// ジャスト回避後のカウンター攻撃中か確認
	bool bIsCounterAttack = false;

	if (PlayerASC)
	{
		const FGameplayTag CounterTag =
			FGameplayTag::RequestGameplayTag(FName("IsDodge.Counter"));

		bIsCounterAttack =
			PlayerASC->HasMatchingGameplayTag(CounterTag);
	}

	// 居合の盾崩しタグを確認
	bool bIsIaiBreak = false;
	UE_LOG(LogTemp, Warning, TEXT("Iai.break Tag: %s"), bIsIaiBreak ? TEXT("ON") : TEXT("OFF"));

	if (PlayerASC)
	{
		const FGameplayTag IaiBreakTag =
			FGameplayTag::RequestGameplayTag(FName("Iai.break"));

		bIsIaiBreak =
			PlayerASC->HasMatchingGameplayTag(IaiBreakTag);
	}


	// 盾を持っている敵の処理
	if (bHasShield)
	{
		const bool bIsGuarding =
			(HitReactionComponent &&
				HitReactionComponent->IsShieldGuarding());


		UE_LOG(LogTemp, Warning,
			TEXT("[Shield] Guarding=%d Counter=%d IaiBreak=%d"),
			bIsGuarding,
			bIsCounterAttack,
			bIsIaiBreak);

		// 居合による盾崩し
		// 盾を構えているときにIai.breakタグがあれば
		if (bIsGuarding && bIsIaiBreak)
		{
			UE_LOG(
				LogTemp,
				Warning,
				TEXT("%s : Iai Break Hit!"),
				*GetName()
			);
			UE_LOG(LogTemp, Warning, TEXT("Iai Shield Break Stun!"));

			// 敵だけを約1秒間スタンさせる
			if (HitReactionComponent)
			{
				HitReactionComponent->PlayShieldBreakStun();
			}

			// 盾耐久値・HP・Orbには影響させない
			// プレイヤーにもガードスタンを与えない
			return;
		}


		// 通常の盾ガード
		// カウンター攻撃中は盾ガードを無視する
		if (bIsGuarding && !bIsCounterAttack)
		{
			// プレイヤーがKintaroSkill中か確認
			bool bPlayerInKintaro = bIsKintaroSkillActive;

			if (PlayerPawn)
			{
				if (PlayerPawn->ActorHasTag(FName("KintaroActive")))
				{
					bPlayerInKintaro = true;
				}
			}

			// KintaroSkillなら盾へのダメージを増やす
			const float ShieldDamage =
				bPlayerInKintaro
				? KintaroSkillShieldDamage
				: NormalAttackShieldDamage;

			CurrentShieldDurability -= ShieldDamage;


			// 盾耐久値が0以下なら盾破壊
			if (CurrentShieldDurability <= 0.f)
			{
				CurrentShieldDurability = 0.f;

				BreakShield();
			}
			else
			{
				// 盾で防いだときのエフェクト
				if (ShieldGuardEffect)
				{
					const FVector EffectLocation =
						ShieldMesh
						? ShieldMesh->GetComponentLocation()
						: GetActorLocation()
						+ GetActorForwardVector() * 50.f
						+ FVector(0.f, 0.f, 40.f);

					UNiagaraFunctionLibrary::SpawnSystemAtLocation(
						GetWorld(),
						ShieldGuardEffect,
						EffectLocation,
						GetActorRotation()
					);
				}
			}


			//プレイヤーを弾く
			if (PlayerPawn)
			{
				UE_LOG(LogTemp, Warning, TEXT("[Shield] PlayerPawn=%s"), *PlayerPawn->GetName());

				UHitReactionComponent* PlayerHitReaction =
					PlayerPawn->FindComponentByClass<UHitReactionComponent>();

				if (PlayerHitReaction)
				{
					UE_LOG(LogTemp, Warning, TEXT("[Shield] PlayerHitReaction Found"));

					UE_LOG(LogTemp, Warning, TEXT("[Shield] PlayGuardStun Called"));

					PlayerHitReaction->PlayGuardStun(this);
				}
				else
				{
					UE_LOG(LogTemp, Error, TEXT("[Shield] PlayerHitReaction NOT FOUND"));
				}
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[Shield] PlayerPawn NOT FOUND"));
			}

			// ガード成功時は本体ダメージなし
			return;
		}
	}

	// 敵ごとの被ダメージ倍率を反映
	const float FinalDamage = ModifyIncomingDamage(Damage);

	// NotifyStateで攻撃中か判断
	const bool bIgnoreHitReaction = bIsAttackInProgress;

	// 攻撃中でなければ通常の被弾
	if (!bIgnoreHitReaction)
	{
		SetIsHitFlg(true);

		// 攻撃中断
		if (IsAttacking())
		{
			CancelAttack();
		}
	}


	// 被弾音
	if (CharacterAudioComponent)
	{
		CharacterAudioComponent->PlayCharacterSound(
			ECharacterSoundType::Damage
		);
	}

	// 被弾エフェクト
	if (HitEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			HitEffect,
			GetActorLocation() + FVector(0.f, 0.f, 40.f)
		);
	}

	if (!StatusComponent)
	{
		return;
	}


	// Tutorial中はHPを減らさない
	if (!bTutorialNoDamage)
	{
		StatusComponent->TakeDamage(FinalDamage);
	}


	// ヒットリアクション
	if (!bIgnoreHitReaction &&
		HitReactionComponent &&
		!bHasShield)
	{
		HitReactionComponent->SetHitDirection(DamageCauser);

		if (!HitReactionComponent->IsStanceBroken())
		{
			HitReactionComponent->AddStance(FinalDamage);
		}

		if (HitReactionComponent->IsStanceBreak())
		{
			HitReactionComponent->PlayHitReaction(FinalDamage);

			HitReactionComponent->SetStanceBroken(true);
			HitReactionComponent->ResetStance();
		}
	}


	// Orb生成
	if (OrbSpawnComponent)
	{
		if (!bKintaroOnlyEnemy || bCanSpawnOrb)
		{
			int32 OrbMultiplier = 1;

			if (PlayerASC)
			{
				// ジャスト回避後の反撃可能タグを確認
				const FGameplayTag CounterReadyTag =
					FGameplayTag::RequestGameplayTag(
						FName("IsDodge.Counter")
					);

				if (PlayerASC->HasMatchingGameplayTag(CounterReadyTag))
				{
					// 設定された倍率を適用
					OrbMultiplier =
						OrbSpawnComponent->JustDodgeOrbMultiplier;
				}

				// Orb生成
				OrbSpawnComponent->SpawnOrbs(
					this,
					FinalDamage,
					OrbMultiplier
				);

				// 反撃タグを消費
				if (OrbMultiplier > 1)
				{
					PlayerASC->RemoveLooseGameplayTag(
						CounterReadyTag
					);
				}
			}
			else
			{
				// ASCが取得できなかった場合は通常生成
				OrbSpawnComponent->SpawnOrbs(
					this,
					FinalDamage,
					OrbMultiplier
				);
			}
		}
	}


	// チュートリアル：敵に攻撃を当てた
	if (DamageCauser &&
		DamageCauser->IsA(ACharacter::StaticClass()))
	{
		ATutorialActor* TutorialManager =
			Cast<ATutorialActor>(
				UGameplayStatics::GetActorOfClass(
					GetWorld(),
					ATutorialActor::StaticClass()
				)
			);

		if (TutorialManager)
		{
			TutorialManager->CompleteStep(1);
		}
	}
}
//HPWidget
void AMinionsCharacter::UpdateHPWidget(float CurrentHP)
{
	if (!StatusComponent)
	{
		return;
	}

	//if (UEnemyHPWidget* HPWidget = Cast<UEnemyHPWidget>(HPWidgetComponent->GetUserWidgetObject()))
	//{
	//	HPWidget->SetHP(CurrentHP, StatusComponent->GetMaxHP());
	//}
}

//死
void AMinionsCharacter::Dead()
{
	if (bIsDead) return;

	bIsDead = true;

	Tags.Remove(FName("Enemy"));

	//死亡中は回転しない
	bUseControllerRotationYaw = false;

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->StopMovementImmediately();

		GetCharacterMovement()->bUseControllerDesiredRotation = false;
		GetCharacterMovement()->bOrientRotationToMovement = false;
	}

	if (AAIController* AI = Cast<AAIController>(GetController()))
	{
		if (AI->BrainComponent)
		{
			AI->BrainComponent->StopLogic(TEXT("Dead"));
		}
	}

	if (HitReactionComponent)
	{
		HitReactionComponent->CancelStunRecovery();
	}

	bIsAttacking = false;
	bIsAttackInProgress = false;

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->CancelAllAbilities();
	}

	if (AAIController* AI = Cast<AAIController>(GetController()))
	{
		if (AI->BrainComponent)
		{
			AI->BrainComponent->StopLogic(TEXT("Dead"));
		}
	}

	//当たり判定を無効化
	//SetActorEnableCollision(false);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	//再生中のMontageを停止
	if (GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->StopAllMontages(0.0f);
	}

	//DeathAnimationを再生
	float AnimDuration = 0.0f;

	if (DeathMontage && GetMesh() && GetMesh()->GetAnimInstance())
	{
		AnimDuration = PlayAnimMontage(DeathMontage, 1.0f);
	}

	//Montageが再生できなかった場合は即座に削除
	if (AnimDuration <= 0.0f)
	{
		Destroy();
		return;
	}

	//Montage終了後に削除
	GetWorldTimerManager().SetTimer(DeathTimerHandle, this, &AMinionsCharacter::PlayDeathEffect, AnimDuration, false);
}

void AMinionsCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AMinionsCharacter::CancelAttack()
{

	bIsAttacking = false;


	//GAS攻撃停止
	if (AbilitySystemComponent)
	{

		FGameplayTagContainer AttackTags;


		AttackTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Attack.Normal")));


		AttackTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Attack.Middle")));


		AttackTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Attack.Strong")));



		AbilitySystemComponent->CancelAbilities(&AttackTags);

	}



}

void AMinionsCharacter::SetCanSpawnOrb(bool bEnable)
{
	bCanSpawnOrb = bEnable;

}

void AMinionsCharacter::UpdateHPWidgetVisibility()
{
	if (!HPWidgetComponent)
	{
		return;
	}

	if (bIsDead)
	{
		HPWidgetComponent->SetVisibility(false);
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (!PlayerPawn)
	{
		return;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), PlayerPawn->GetActorLocation());

	const float VisibleDistanceSquared = FMath::Square(HPWidgetVisibleDistance);

	const bool bShouldShow = DistanceSquared <= VisibleDistanceSquared;

	HPWidgetComponent->SetVisibility(bShouldShow);
}

void AMinionsCharacter::SetAttackInProgress(bool bInProgress)
{
	bIsAttackInProgress = bInProgress;
}

void AMinionsCharacter::PlayDeathEffect()
{
	//HPバーを非表示
	if (HPWidgetComponent)
	{
		HPWidgetComponent->SetVisibility(false);
		HPWidgetComponent->SetHiddenInGame(true);
	}

	//Blueprint側でラグドール化
	OnDeathAnimationFinished();

	//死亡エフェクト
	if (DeathEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DeathEffect, GetActorLocation() + FVector(0.f, 0.f, 40.f));
	}
}

void AMinionsCharacter::FinishDeath()
{
	Destroy();
}



void AMinionsCharacter::SetAttackRotationLock(bool bLock)
{
	if (bIsDead)
	{
		return;
	}

	if (!GetCharacterMovement())
	{
		return;
	}

	if (bLock)
	{
		//元の設定を保存
		bOriginalUseControllerDesiredRotation = GetCharacterMovement()->bUseControllerDesiredRotation;

		//AIコントローラーに合わせた回転を停止
		GetCharacterMovement()->bUseControllerDesiredRotation = false;
	}
	else
	{
		//攻撃終了後に元へ戻す
		GetCharacterMovement()->bUseControllerDesiredRotation = bOriginalUseControllerDesiredRotation;
	}
}

//Playerの攻撃入力を監視して盾を構える
void AMinionsCharacter::CheckShieldGuardInput()
{
	if (!bHasShield || bIsDead)
	{
		return;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (!PC)
	{
		return;
	}

	APawn* PlayerPawn = PC->GetPawn();

	if (!PlayerPawn)
	{
		return;
	}

	//プレイヤーとの距離
	float DistanceSquared = FVector::DistSquared(GetActorLocation(), PlayerPawn->GetActorLocation());

	if (DistanceSquared > ShieldGuardRange * ShieldGuardRange)
	{
		bWasShieldInputPressed = false;
		return;
	}

	//入力確認
	bool bIsInputPressed =
		//キーボード・マウス
		PC->IsInputKeyDown(EKeys::LeftMouseButton) ||
		PC->IsInputKeyDown(EKeys::RightMouseButton) ||
		PC->IsInputKeyDown(EKeys::E) ||

		// コントローラー
		PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right) ||
		PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Left) ||
		PC->IsInputKeyDown(EKeys::Gamepad_RightShoulder);

	//押した瞬間だけ反応
	if (bIsInputPressed)
	{
		if (HitReactionComponent)
		{
			// 攻撃中ならキャンセルして盾ガードを優先する
			if (IsAttacking())
			{
				CancelAttack();
			}
			HitReactionComponent->PlayShieldGuard();
		}
	}
}
void AMinionsCharacter::BreakShield()
{
	//盾が壊れた時のエフェクト
	if (ShieldBreakEffect)
	{
		const FVector BreakLocation = ShieldMesh ? ShieldMesh->GetComponentLocation() : GetActorLocation() + FVector(0.f, 0.f, 40.f);

		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ShieldBreakEffect, BreakLocation, GetActorRotation());
	}

	// 盾所持フラグをオフにする
	bHasShield = false;

	// ガード状態とアニメーションを即座に解除
	if (HitReactionComponent)
	{
		HitReactionComponent->EndShieldGuard();
	}

	// 盾の見た目を消す
	if (ShieldMesh)
	{
		ShieldMesh->SetVisibility(false);
		ShieldMesh->SetHiddenInGame(true);
	}

	// 盾が壊れたときの大きな怯み（スタン）を発生させる
	if (HitReactionComponent)
	{
		HitReactionComponent->PlayHitReaction(0.f);
	}
}

//最終的なダメージを出す
float AMinionsCharacter::ModifyIncomingDamage(float Damage) const
{
	return Damage;
}