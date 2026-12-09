
#include "GA_HeavyAttack_Normal.h"

#include "OtogiAction/minions/HeavyMinion.h"
#include "AbilitySystemComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UGA_HeavyAttack_Normal::UGA_HeavyAttack_Normal()
{
    InstancingPolicy =
        EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_HeavyAttack_Normal::ActivateAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(
        Handle,
        ActorInfo,
        ActivationInfo,
        TriggerEventData);

    CurrentSpecHandle = Handle;
    CurrentActorInfo = ActorInfo;
    CurrentActivationInfo = ActivationInfo;

    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (!Minion)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    // 攻撃開始
    Minion->SetIsAttacking(true);

    // 攻撃中は回転をロック
    Minion->SetAttackRotationLock(true);

    // 攻撃中は移動を停止
    Minion->GetCharacterMovement()->StopMovementImmediately();

    float PlayRate = Minion->AttackPlayRate;

    // 予備動作Montage
    if (PreAttackMontage)
    {
        UAbilityTask_PlayMontageAndWait* MontageTask =
            UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
                this,
                NAME_None,
                PreAttackMontage,
                PlayRate);

        MontageTask->OnCompleted.AddDynamic(
            this,
            &UGA_HeavyAttack_Normal::OnPreAttackCompleted);

        MontageTask->OnInterrupted.AddDynamic(
            this,
            &UGA_HeavyAttack_Normal::OnPreAttackInterrupted);

        MontageTask->ReadyForActivation();
        return;
    }

    OnPreAttackCompleted();
}

// 予備動作終了
void UGA_HeavyAttack_Normal::OnPreAttackCompleted()
{
    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    float PlayRate = 1.0f;

    if (Minion)
    {
        PlayRate = Minion->AttackPlayRate;
    }

    // 攻撃エフェクト
    if (AttackEffect && Minion)
    {
        UNiagaraFunctionLibrary::SpawnSystemAttached(
            AttackEffect,
            Minion->GetRootComponent(),
            NAME_None,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            EAttachLocation::SnapToTarget,
            true);
    }

    // 本攻撃Montage
    if (AttackMontage)
    {
        UAbilityTask_PlayMontageAndWait* MontageTask =
            UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
                this,
                NAME_None,
                AttackMontage,
                PlayRate);

        MontageTask->OnCompleted.AddDynamic(
            this,
            &UGA_HeavyAttack_Normal::OnMontageCompleted);

        MontageTask->OnInterrupted.AddDynamic(
            this,
            &UGA_HeavyAttack_Normal::OnMontageInterrupted);

        MontageTask->ReadyForActivation();
    }
    else
    {
        if (Minion && !Minion->IsDead())
        {
            Minion->SetIsAttacking(false);
            Minion->SetAttackRotationLock(false);
        }

        EndAbility(
            CurrentSpecHandle,
            CurrentActorInfo,
            CurrentActivationInfo,
            true,
            false);
    }
}

// 予備動作中断
void UGA_HeavyAttack_Normal::OnPreAttackInterrupted()
{
    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion && !Minion->IsDead())
    {
        Minion->SetIsAttacking(false);
        Minion->SetAttackRotationLock(false);
    }

    EndAbility(
        CurrentSpecHandle,
        CurrentActorInfo,
        CurrentActivationInfo,
        true,
        false);
}

// 本攻撃終了
void UGA_HeavyAttack_Normal::OnMontageCompleted()
{
    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion && !Minion->IsDead())
    {
        Minion->SetIsAttacking(false);
        Minion->SetAttackRotationLock(false);
    }

    EndAbility(
        CurrentSpecHandle,
        CurrentActorInfo,
        CurrentActivationInfo,
        true,
        false);
}

// 本攻撃中断
void UGA_HeavyAttack_Normal::OnMontageInterrupted()
{
    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion)
    {
        Minion->SetIsAttacking(false);
        Minion->SetAttackRotationLock(false);
    }

    EndAbility(
        CurrentSpecHandle,
        CurrentActorInfo,
        CurrentActivationInfo,
        true,
        false);
}
