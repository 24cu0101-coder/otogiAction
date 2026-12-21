// Fill out your copyright notice in the Description page of Project Settings.


#include "BossComboAttackComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UBossComboAttackComponent::UBossComboAttackComponent()
{
	// ベースのコンストラクタ設定を上書きし、ジャンプ中だけTickを回すように最適化
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UBossComboAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (m_rotation)
	{
		UpdateBossDirection(DeltaTime);
	}


	if (m_sideStep)
	{
		// サイドstepの処理
		UpdateSideStep(DeltaTime);
	}

	if (m_Charge)
	{
		// 突進の処理
		UpdateCharge(DeltaTime);
	}

	if (!bIsJumping || !CachedOwnerCharacter)
	{
		return;
	}

	ElapsedTime += DeltaTime;
	const float Alpha = FMath::Clamp(ElapsedTime / JumpDuration, 0.0f, 1.0f);

	// 水平移動の補間
	FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);

	// サイン波による放物線（山の高さ）を加算
	NewLocation.Z += FMath::Sin(Alpha * PI) * JumpArcHeight;

	// Sweep=true で壁や床へのめり込みを防止
	CachedOwnerCharacter->SetActorLocation(NewLocation, true);

	if (Alpha >= 1.0f)
	{
		EndJumpMovement();
	}

	
}

void UBossComboAttackComponent::BeginPlay()
{
	Super::BeginPlay();
}

//攻撃開始関数
void UBossComboAttackComponent::StartAttack_Implementation()
{
	m_bossCharacter = Cast <ABossCharacter>(GetOwner());

	if (m_bossCharacter)
	{
		if (AAIController* AICon = Cast<AAIController>(m_bossCharacter->GetController()))
		{
			m_blackboardComp = AICon->GetBlackboardComponent();
		}
	}


	// 既に攻撃中なら処理を中断
	if (bIsAttacking)
	{
		return;
	}

	// 親クラスの攻撃開始処理（bIsAttacking = true など）を実行
	Super::StartAttack_Implementation();

	// 子クラス側でモンタージュを再生する
	// （親のヘルパー関数を使う場合）
	if (PlayAttackMontage(AttackMontage))
	{
		// モンタージュ再生に成功したときの近接攻撃固有処理
		UE_LOG(LogTemp, Log, TEXT("Melee Montage Played!"));
	}
	else
	{
		// 再生に失敗した場合は攻撃状態をリセット
		EndAttack();
	}
}

// ボスがプレイヤーを向く関数
void UBossComboAttackComponent::BossDirection()
{
	
}

// ボス回転開始
void UBossComboAttackComponent::BeginBossDirection(float Duration)
{
	// ボスキャラクタ取得
	if (!m_bossCharacter)
	{
		m_bossCharacter = Cast<ABossCharacter>(GetOwner());
	}


	// 開始角度保存
	StartRotation = m_bossCharacter->GetActorRotation();

	 
	RotateDuration = Duration;
	RotateElapsedTime = 0.0f;
	 
	// 回転フラグon
	m_rotation = true;

	SetComponentTickEnabled(true);
}

// ボス回転終了
void UBossComboAttackComponent::EndBossDirection()
{
	m_rotation = false;
	
	SetComponentTickEnabled(true);

}


// サイドステップ開始
void UBossComboAttackComponent::BeginSideStep()
{
	if (!m_blackboardComp) return;
	m_bossCharacter = Cast<ABossCharacter>(GetOwner());
	
	if (!m_bossCharacter)return;

	// サイドステップ開始の処理
	m_sideStep = true;

	// Tickの処理開始
	SetComponentTickEnabled(true);

}

// サイドステップ終了
void UBossComboAttackComponent::EndSideStep()
{
	m_sideStep = false;
	SetComponentTickEnabled(true);
}

// 突進の開始
void UBossComboAttackComponent::BeginCharge()
{
	if (!m_blackboardComp) return;
	m_bossCharacter = Cast<ABossCharacter>(GetOwner());

	if (!m_bossCharacter)return;

	// サイドステップ開始の処理
	m_Charge = true;

	// Tickの処理開始
	SetComponentTickEnabled(true);
}

void UBossComboAttackComponent::EndCharge()
{
	m_Charge = false;
	SetComponentTickEnabled(true);
}

// ボスがプレイヤー方向を向く処理()
void UBossComboAttackComponent::UpdateBossDirection(float DeltaTime)
{
	if (!m_bossCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】UpdateBossDirection :No m_bossCharacter"));

		return;
	}

	// ブラックボード取得
	if (AAIController* AICon = Cast<AAIController>(m_bossCharacter->GetController()))
	{
		m_blackboardComp = AICon->GetBlackboardComponent();
	}


	if (!m_blackboardComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】BeginBossDirection :No m_blackboardComp"));


		return;
	}



	// ブラックボードのtargetを取得
	UObject* TargetOb = m_blackboardComp->GetValueAsObject(FName("TargetActor"));
	AActor* Target = Cast<AActor>(TargetOb);


	if (!Target)
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】BeginBossDirection :No Target"));

		return;
	}

	// ターゲットへの水平ベクトル算出
	FVector BossDerection = (Target->GetActorLocation() - m_bossCharacter->GetActorLocation());
	BossDerection.Z = 0.0f;
	BossDerection.Normalize();

	// 目標角度保存
	TargetRotation = BossDerection.Rotation();



	RotateElapsedTime += DeltaTime;



	// 回転の割合算出
	float Alpha = FMath::Clamp(RotateElapsedTime / RotateDuration, 0.0f, 1.0f);

	// 割合から角度を決める
	FRotator NewRot = FMath::Lerp(StartRotation, TargetRotation, Alpha);
	m_bossCharacter->SetActorRotation(NewRot);

}


// サイドステップの処理
void UBossComboAttackComponent::UpdateSideStep(float DeltaTime)
{
	if (!m_bossCharacter)return;

	FVector RightDir = m_bossCharacter->GetActorRightVector() * -1.0f;

	FVector Move = RightDir * SideStepSpeed * DeltaTime;

	// プレイヤーの位置更新
	m_bossCharacter->AddActorWorldOffset(Move, true);


}

// 突進の処理
void UBossComboAttackComponent::UpdateCharge(float DeltaTime)
{
	if (!m_bossCharacter)return;

	// ボスの正面のベクトル
	FVector ForwardDir = m_bossCharacter->GetActorForwardVector() * +1.0f;

	FVector RightDir = m_bossCharacter->GetActorRightVector()*+0.3f;

	FVector s = ForwardDir + RightDir;

	FVector Move = s * ChargeSpeed * DeltaTime;

	m_bossCharacter->AddActorWorldOffset(Move, true);

}

//飛びつき開始処理
void UBossComboAttackComponent::BeginJumpMovement(AActor* TargetActor, float Duration, float ArcHeight)
{
	if (!bIsAttacking || !TargetActor || Duration <= 0.0f)
	{
		return;
	}

	if (!CachedOwnerCharacter)
	{
		CachedOwnerCharacter = Cast<ACharacter>(GetOwner());
	}
	if (!CachedOwnerCharacter)
	{
		return;
	}

	StartLocation = CachedOwnerCharacter->GetActorLocation();
	TargetLocation = TargetActor->GetActorLocation();

	// ターゲットの少し手前に着地するようにオフセット計算
	const FVector ToTarget2D = (TargetLocation - StartLocation).GetSafeNormal2D();
	if (!ToTarget2D.IsNearlyZero())
	{
		TargetLocation -= ToTarget2D * LandingOffsetDistance;

		// ターゲットの方向へボスの向きを合わせる
		FRotator LookAtRot = ToTarget2D.Rotation();
		CachedOwnerCharacter->SetActorRotation(LookAtRot);
	}

	JumpDuration = Duration;
	JumpArcHeight = ArcHeight;
	ElapsedTime = 0.0f;
	bIsJumping = true;

	// 重力の影響を切って放物線移動を制御する
	if (UCharacterMovementComponent* MoveComp = CachedOwnerCharacter->GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->SetMovementMode(MOVE_Flying);
	}

	SetComponentTickEnabled(true);

}

//飛びつき終了
void UBossComboAttackComponent::EndJumpMovement()
{
	if (!bIsJumping)
	{
		return;
	}

	bIsJumping = false;
	SetComponentTickEnabled(false);

	if (CachedOwnerCharacter)
	{
		if (UCharacterMovementComponent* MoveComp = CachedOwnerCharacter->GetCharacterMovement())
		{
			MoveComp->SetMovementMode(MOVE_Walking);
		}
	}
}


//攻撃終了関数
void UBossComboAttackComponent::EndAttack_Implementation()
{
	// ここに近接攻撃特有の終了処理を書く（例：武器のコリジョンを無効化）
	UE_LOG(LogTemp, Log, TEXT("Melee Attack Ended!"));

	// 親クラスの処理を実行
	Super::EndAttack_Implementation();
}
