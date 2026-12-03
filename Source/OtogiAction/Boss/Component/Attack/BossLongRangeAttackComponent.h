// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Base/BossBaseAttackComponent.h"
#include "BossLongRangeAttackComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UBossLongRangeAttackComponent : public UBossBaseAttackComponent
{
	GENERATED_BODY()
	
public:
	virtual void StartAttack_Implementation() override;
	virtual void EndAttack_Implementation() override;

};
