// Fill out your copyright notice in the Description page of Project Settings.


#include "BossBackstepAttackComponent.h"
#include "GameFramework/Character.h"

void UBossBackstepAttackComponent::StartAttack_Implementation()
{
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

void UBossBackstepAttackComponent::EndAttack_Implementation()
{
	// 親クラスの処理を実行
	Super::EndAttack_Implementation();
}

//Backstep実行関数
void UBossBackstepAttackComponent::ExecuteBackstep()
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (!OwnerCharacter)
	{
		return;
	}

	//キャラクターの正面の逆方向を取得
	const FVector BackwardDir = -OwnerCharacter->GetActorForwardVector();

	//後ろ方向と上方向の速度ベクトルを合成
	const FVector LaunchVelocity = (BackwardDir * BackstepBackwardSpeed) + FVector(0.0f, 0.0f, BackstepUpwardSpeed);

	//既存の移動速度を上書きして後ろへ飛ばす
	OwnerCharacter->LaunchCharacter(LaunchVelocity, true, true);
}
