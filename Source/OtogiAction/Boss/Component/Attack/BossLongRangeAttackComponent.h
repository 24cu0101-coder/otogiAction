#pragma once

#include "CoreMinimal.h"
#include "../Base/BossBaseAttackComponent.h"
#include "BossLongRangeAttackComponent.generated.h"

class UNiagaraSystem;

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UBossLongRangeAttackComponent : public UBossBaseAttackComponent
{
	GENERATED_BODY()

public:
	virtual void StartAttack_Implementation() override;
	virtual void EndAttack_Implementation() override;

	// AnimNotify（アニメーションの特定タイミング）から呼び出せるようにBlueprintCallableにしておくのもおすすめ
	UFUNCTION(BlueprintCallable, Category = "Attack|LongRange")
	void TriggerMuzzleEffect();

protected:
	// エディタ上で設定する遠距離攻撃エフェクト
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Effect")
	TObjectPtr<UNiagaraSystem> MuzzleEffect;

	// エフェクトを出すボーン名（例: "hand_r", "Muzzle" など）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Effect")
	FName MuzzleBoneName = FName("hand_r");
};