// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Base/BossBaseAttackComponent.h"
#include "BossBackstepAttackComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UBossBackstepAttackComponent : public UBossBaseAttackComponent
{
	GENERATED_BODY()

public:
	virtual void StartAttack_Implementation() override;
	virtual void EndAttack_Implementation() override;

	//AnimNotifyから呼び出すバックステップ実行関数
	UFUNCTION(BlueprintCallable, Category = "Attack|Backstep")
	void ExecuteBackstep();

protected:
	//後方への移動速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Backstep")
	float BackstepBackwardSpeed = 1200.0f;

	//上方向への跳躍速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Backstep")
	float BackstepUpwardSpeed = 300.0f;

};