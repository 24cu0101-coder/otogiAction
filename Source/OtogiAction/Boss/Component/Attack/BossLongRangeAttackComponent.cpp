#include "BossLongRangeAttackComponent.h"

void UBossLongRangeAttackComponent::StartAttack_Implementation()
{
	if (bIsAttacking)
	{
		return;
	}

	Super::StartAttack_Implementation();

	if (PlayAttackMontage(AttackMontage))
	{
		UE_LOG(LogTemp, Log, TEXT("LongRange Montage Played!"));

		//// 攻撃開始と同時にボーンからエフェクトを出す場合（追従あり）
		//SpawnAttackEffectAtBone(MuzzleEffect, MuzzleBoneName, true);
	}
	else
	{
		EndAttack();
	}
}

void UBossLongRangeAttackComponent::TriggerMuzzleEffect()
{
	// 発射の瞬間など、モンタージュ途中のタイミングでその場にエフェクトを出す場合（追従なし）
	SpawnAttackEffectAtBone(MuzzleEffect, MuzzleBoneName, false);
}

void UBossLongRangeAttackComponent::EndAttack_Implementation()
{
	Super::EndAttack_Implementation();
}