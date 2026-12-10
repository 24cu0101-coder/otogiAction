// Fill out your copyright notice in the Description page of Project Settings.


#include "BossComboAttackComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"

UBossComboAttackComponent::UBossComboAttackComponent()
{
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

	else
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】:fasfdas"));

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

void UBossComboAttackComponent::BossDirection()
{
	if (!m_blackboardComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】:No_m_blackboardComp"));

		return;
	}

	// ブラックボードのtargetを取得
	UObject* TargetOb = m_blackboardComp->GetValueAsObject(FName("TargetActor"));
	AActor* Target = Cast<AActor>(TargetOb);

	//UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】:DodgeLocationStart"));

	// targetいないなら何もしない
	if (!Target)
	{
		UE_LOG(LogTemp, Warning, TEXT("【UBossComboAttackComponent.cpp】:No_Target"));

		return;
	}

	// ボスの向きをプレイヤーに向ける
	FVector BossDerection = (Target->GetActorLocation() - m_bossCharacter->GetActorLocation());
	BossDerection.Z = 0.0f;
	BossDerection.Normalize();

	FRotator rotate = BossDerection.Rotation();
	m_bossCharacter->SetActorRotation(rotate, ETeleportType::TeleportPhysics);

}

//攻撃終了関数
void UBossComboAttackComponent::EndAttack_Implementation()
{
	// ここに近接攻撃特有の終了処理を書く（例：武器のコリジョンを無効化）
	UE_LOG(LogTemp, Log, TEXT("Melee Attack Ended!"));

	// 親クラスの処理を実行
	Super::EndAttack_Implementation();
}
