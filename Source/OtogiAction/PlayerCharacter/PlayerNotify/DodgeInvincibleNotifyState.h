// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayTagContainer.h"
#include "DodgeInvincibleNotifyState.generated.h"

/**
 * 
 */
UCLASS()
class OTOGIACTION_API UDodgeInvincibleNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()

	// í ímÇÃèàóù
	virtual void NotifyBegin(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float TotalDuration,
		const FAnimNotifyEventReference& EventReference
	)override;


	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;


private:


	FGameplayTag m_isInvincibleTag = FGameplayTag::RequestGameplayTag(FName("Invincible"));


	
};
