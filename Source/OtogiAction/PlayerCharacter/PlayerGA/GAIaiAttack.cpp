
#include "GAIaiAttack.h"

#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"

#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

#include "OtogiAction/GameFlow/Actor/tutorialActor.h"
#include "Kismet/GameplayStatics.h"

#include "../PlayerComponent/PlayerTargetComponent.h"

#include "AbilitySystemComponent.h"
#include "TimerManager.h"
#include "Animation/AnimInstance.h"


UGAIaiAttack::UGAIaiAttack()
{
	m_playerActor = nullptr;
	m_ASC = nullptr;
	m_char = nullptr;
	m_ownerCharacter = nullptr;
	m_playerTargetComp = nullptr;

	m_warpTargetActor = nullptr;

	m_SwordStance = false;
	m_montageLength = 0.0f;
}


//Ability開始
void UGAIaiAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(
		Handle,
		ActorInfo,
		ActivationInfo,
		TriggerEventData
	);

	//AbilitySystemComponent取得
	m_ASC = GetAbilitySystemComponentFromActorInfo();

	//プレイヤー取得
	m_playerActor = Cast<APlayerCharacter>(
		GetAvatarActorFromActorInfo()
	);

	m_ownerCharacter = Cast<ACharacter>(
		GetAvatarActorFromActorInfo()
	);

	m_char = Cast<ACharacter>(
		GetAvatarActorFromActorInfo()
	);

	//必要なものがなければ終了
	if (!m_ASC || !m_playerActor || !m_char ||
		!m_iaiStanceMontage || !m_iaiAttackMontage)
	{
		EndAbility(
			Handle,
			ActorInfo,
			ActivationInfo,
			true,
			true
		);

		return;
	}

	//Iai.breakタグ取得
	m_IaiBreakTag = FGameplayTag::RequestGameplayTag(
		FName("Iai.break")
	);

	//2段目入力タグ取得
	m_secondInputTag = FGameplayTag::RequestGameplayTag(
		FName("Iai.SecondInput")
	);

	//攻撃モンタージュの長さ
	m_montageLength = m_iaiAttackMontage->GetPlayLength() / 2.5f;


	//納刀イベントタグ
	FGameplayTag SheathingTag =
		FGameplayTag::RequestGameplayTag(
			FName("Iai.Sheathing")
		);


	//納刀イベント待機
	UAbilityTask_WaitGameplayEvent* SheathingEvent =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
			this,
			SheathingTag,
			nullptr,
			false,
			false
		);

	if (SheathingEvent)
	{
		SheathingEvent->EventReceived.AddDynamic(
			this,
			&UGAIaiAttack::Sheathing
		);

		SheathingEvent->ReadyForActivation();
	}

	//納刀開始
	SheathingSword();
}


//納刀処理
void UGAIaiAttack::SheathingSword()
{
	if (!m_iaiAttackMontage)
	{
		IaiAttackAbilityEnd();
		return;
	}

	//攻撃モンタージュ再生
	UAbilityTask_PlayMontageAndWait* IaiMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this,
			NAME_None,
			m_iaiAttackMontage
		);

	if (IaiMontageTask)
	{
		IaiMontageTask->OnCompleted.AddDynamic(
			this,
			&UGAIaiAttack::IaiAttackAbilityEnd
		);

		IaiMontageTask->OnInterrupted.AddDynamic(
			this,
			&UGAIaiAttack::IaiAttackAbilityEnd
		);

		IaiMontageTask->OnCancelled.AddDynamic(
			this,
			&UGAIaiAttack::IaiAttackAbilityEnd
		);

		IaiMontageTask->ReadyForActivation();
	}


	//一定時間後にステップ処理
	if (GetWorld())
	{
		FTimerHandle EndDodgeTimer;

		GetWorld()->GetTimerManager().SetTimer(
			EndDodgeTimer,
			this,
			&UGAIaiAttack::Iaistep,
			m_montageLength,
			false
		);
	}


	//2段目入力イベント待機
	UAbilityTask_WaitGameplayEvent* WaitEventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
			this,
			m_secondInputTag,
			nullptr,
			false,
			false
		);

	if (WaitEventTask)
	{
		WaitEventTask->EventReceived.AddDynamic(
			this,
			&UGAIaiAttack::IaiSlash
		);

		WaitEventTask->ReadyForActivation();
	}
}


//抜刀・居合攻撃処理
void UGAIaiAttack::IaiSlash(FGameplayEventData Payload)
{
	if (!m_ASC)
	{
		return;
	}

	//攻撃モンタージュ再生
	StartMontage();

	//ワーピング処理
	IaiWarping();


	//チュートリアル取得
	ATutorialActor* TutorialManager =
		Cast<ATutorialActor>(
			UGameplayStatics::GetActorOfClass(
				GetWorld(),
				ATutorialActor::StaticClass()
			)
		);

	//チュートリアル進行
	if (TutorialManager)
	{
		TutorialManager->CompleteStep(3);
	}


	//既存のAbility終了処理
	IaiAttackMontageEnd();
}


//居合開始の処理
void UGAIaiAttack::Iaistep()
{
	if (!GetWorld())
	{
		return;
	}

	FTimerHandle VisibleTimer;

	GetWorld()->GetTimerManager().SetTimer(
		VisibleTimer,
		this,
		&UGAIaiAttack::StopMontage,
		m_iaiTime,
		false
	);
}


//モンタージュ再スタート用の移動処理
void UGAIaiAttack::RestartIaiAttackMontage()
{
	if (!m_playerActor)
	{
		return;
	}

	//プレイヤー正面
	FVector IaiForward =
		m_playerActor->GetActorForwardVector();

	IaiForward.Z = 0.0f;
	IaiForward.Normalize();

	//移動位置
	FVector IaiLocation =
		m_playerActor->GetActorLocation() +
		(IaiForward * m_iaiDistance *
			GetWorld()->DeltaTimeSeconds);

	//プレイヤー移動
	m_playerActor->SetActorLocation(
		IaiLocation,
		true
	);
}


//回転処理
void UGAIaiAttack::Rotate(FVector TargetLocation)
{
	if (!m_ownerCharacter || !m_playerActor)
	{
		return;
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(m_iaiTimer);
	}


	//納刀モンタージュ再生
	UAbilityTask_PlayMontageAndWait* SheathingMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this,
			NAME_None,
			m_iaiStanceMontage
		);

	if (!SheathingMontageTask)
	{
		IaiAttackAbilityEnd();
		return;
	}

	SheathingMontageTask->OnCompleted.AddDynamic(
		this,
		&UGAIaiAttack::IaiAttackAbilityEnd
	);

	SheathingMontageTask->OnInterrupted.AddDynamic(
		this,
		&UGAIaiAttack::IaiAttackAbilityEnd
	);

	SheathingMontageTask->OnCancelled.AddDynamic(
		this,
		&UGAIaiAttack::IaiAttackAbilityEnd
	);

	SheathingMontageTask->ReadyForActivation();


	//プレイヤーのカプセルコリジョン設定
	if (UCapsuleComponent* CapsuleComp =
		m_playerActor->GetCapsuleComponent())
	{
		CapsuleComp->SetCollisionResponseToChannel(
			ECC_Pawn,
			ECR_Block
		);
	}


	//相手の方向を取得
	FVector MyLoc =
		m_ownerCharacter->GetActorLocation();

	FVector Direction =
		TargetLocation - MyLoc;

	Direction.Z = 0.0f;
	Direction.Normalize();

	FRotator TargetRot = Direction.Rotation();

	//プレイヤーを相手の方向へ向ける
	m_ownerCharacter->SetActorRotation(TargetRot);
}


//納刀イベント
void UGAIaiAttack::Sheathing(FGameplayEventData Payload)
{
	if (!m_char || !m_char->GetMesh())
	{
		return;
	}

	UAnimInstance* SheathingAnimInstance =
		m_char->GetMesh()->GetAnimInstance();

	if (!SheathingAnimInstance)
	{
		return;
	}

	//納刀モンタージュを一時停止
	SheathingAnimInstance->Montage_SetPlayRate(
		m_iaiStanceMontage,
		0.001f
	);


	//0.9秒後に再開処理
	if (GetWorld())
	{
		FTimerHandle SheathingTimer;

		GetWorld()->GetTimerManager().SetTimer(
			SheathingTimer,
			this,
			&UGAIaiAttack::RestartMontage,
			0.9f,
			false
		);
	}
}


//居合専用ワーピング処理
void UGAIaiAttack::IaiWarping()
{
	PlayerVisible(true);

	if (!m_char)
	{
		return;
	}

	m_playerTargetComp =
		m_char->FindComponentByClass<UPlayerTargetComponent>();

	if (!m_playerTargetComp)
	{
		return;
	}

	m_warpTargetActor =
		m_playerTargetComp->GetSoftLockTarget(600.0f);

	if (m_warpTargetActor)
	{
		Rotate(m_warpTargetActor->GetActorLocation());
	}
	else
	{
		IaiAttackMontageEnd();
	}
}


//プレイヤーの表示切り替え
void UGAIaiAttack::PlayerVisible(bool Visible)
{
	if (!m_char)
	{
		return;
	}

	if (USkeletalMeshComponent* Mesh = m_char->GetMesh())
	{
		Mesh->SetVisibility(Visible, true);
	}
}


//姿を消す関数
void UGAIaiAttack::IaiVisible()
{
	//PlayerVisible(false);
}


//モンタージュ停止
void UGAIaiAttack::StopMontage()
{
	if (!m_char || !m_char->GetMesh())
	{
		return;
	}

	UAnimInstance* AnimInstance =
		m_char->GetMesh()->GetAnimInstance();

	if (AnimInstance)
	{
		AnimInstance->Montage_SetPlayRate(
			m_iaiAttackMontage,
			0.001f
		);
	}
}


//モンタージュ再生
void UGAIaiAttack::StartMontage()
{
	if (!m_char || !m_char->GetMesh())
	{
		return;
	}

	UAnimInstance* AnimInstance =
		m_char->GetMesh()->GetAnimInstance();

	if (AnimInstance)
	{
		AnimInstance->Montage_SetPlayRate(
			m_iaiAttackMontage,
			1.0f
		);
	}
}


//モンタージュ再開処理
void UGAIaiAttack::RestartMontage()
{
	if (!m_char || !m_char->GetMesh())
	{
		return;
	}

	UAnimInstance* AnimInstance =
		m_char->GetMesh()->GetAnimInstance();

	if (AnimInstance)
	{
		IaiAttackMontageEnd();
	}
}


//モンタージュ終了時
void UGAIaiAttack::IaiAttackMontageEnd()
{
	if (m_ASC && m_secondInputTag.IsValid())
	{
		m_ASC->RemoveLooseGameplayTag(m_secondInputTag);
	}

	IaiAttackAbilityEnd();
}


//Ability終了時
void UGAIaiAttack::IaiAttackAbilityEnd()
{
	if (!IsActive())
	{
		return;
	}

	EndAbility(
		CurrentSpecHandle,
		CurrentActorInfo,
		CurrentActivationInfo,
		true,
		false
	);
}


//GAS標準のAbility終了処理
void UGAIaiAttack::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	//ステップ用タイマー解除
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(m_iaiTimer);
	}

	//2段目入力タグ削除
	if (m_ASC && m_secondInputTag.IsValid())
	{
		m_ASC->RemoveLooseGameplayTag(m_secondInputTag);
	}

	//居合の盾崩しタグが残っていた場合は削除
	if (m_ASC && m_IaiBreakTag.IsValid())
	{
		if (m_ASC->HasMatchingGameplayTag(m_IaiBreakTag))
		{
			m_ASC->RemoveLooseGameplayTag(m_IaiBreakTag);
		}
	}

	Super::EndAbility(
		Handle,
		ActorInfo,
		ActivationInfo,
		bReplicateEndAbility,
		bWasCancelled
	);
}
