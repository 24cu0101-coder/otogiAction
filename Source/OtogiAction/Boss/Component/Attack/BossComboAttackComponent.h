// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OtogiAction/Boss/Main/BossCharacter.h"
#include "../Base/BossBaseAttackComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BossComboAttackComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UBossComboAttackComponent : public UBossBaseAttackComponent
{
	GENERATED_BODY()

	UBossComboAttackComponent();


public:

	virtual void BeginPlay() override;

	virtual void StartAttack_Implementation() override;
	virtual void EndAttack_Implementation() override;

	UFUNCTION(BlueprintCallable, Category = "BossAttack")
	void BossDirection() ;


private:

	UPROPERTY()
	UBlackboardComponent* m_blackboardComp;

	ABossCharacter* m_bossCharacter;

};
