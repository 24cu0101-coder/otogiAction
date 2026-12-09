
#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Animation/AnimMontage.h"
#include "GA_HeavyStrongAttack.generated.h"

class AHeavyRockActor;

UCLASS()
class OTOGIACTION_API UGA_HeavyStrongAttack : public UGameplayAbility
{
    GENERATED_BODY()

public:

    UGA_HeavyStrongAttack();

    virtual void ActivateAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData
    ) override;

protected:

    // 予備動作Montage
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UAnimMontage> PreAttackMontage;

    // 本攻撃Montage
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UAnimMontage> AttackMontage;

    UFUNCTION()
    void OnPreAttackCompleted();

    UFUNCTION()
    void OnPreAttackInterrupted();

    UFUNCTION()
    void OnMontageCompleted();

    UFUNCTION()
    void OnMontageInterrupted();

private:

    FGameplayAbilitySpecHandle CurrentSpecHandle;

    const FGameplayAbilityActorInfo* CurrentActorInfo;

    FGameplayAbilityActivationInfo CurrentActivationInfo;
};
