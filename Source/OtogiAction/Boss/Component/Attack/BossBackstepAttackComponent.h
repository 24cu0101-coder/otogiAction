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

};
