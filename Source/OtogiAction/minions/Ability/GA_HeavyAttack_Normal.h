
#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Animation/AnimMontage.h"
#include "NiagaraSystem.h"
#include "GA_HeavyAttack_Normal.generated.h"

UCLASS()
class OTOGIACTION_API UGA_HeavyAttack_Normal : public UGameplayAbility
{
    GENERATED_BODY()

public:

    UGA_HeavyAttack_Normal();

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

    // ダメージ
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
    float Damage = 50.0f;

    // 攻撃エフェクト
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
    TObjectPtr<UNiagaraSystem> AttackEffect;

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
