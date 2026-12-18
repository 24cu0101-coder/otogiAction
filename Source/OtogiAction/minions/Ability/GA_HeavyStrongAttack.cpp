
#include "GA_HeavyStrongAttack.h"

#include "OtogiAction/minions/HeavyMinion.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UGA_HeavyStrongAttack::UGA_HeavyStrongAttack()
{
    InstancingPolicy =
        EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_HeavyStrongAttack::ActivateAbility(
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

    // 移動停止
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
            &UGA_HeavyStrongAttack::OnPreAttackCompleted);

        MontageTask->OnInterrupted.AddDynamic(
            this,
            &UGA_HeavyStrongAttack::OnPreAttackInterrupted);

        MontageTask->ReadyForActivation();
        return;
    }

    // 予備動作がなければ本攻撃へ
    OnPreAttackCompleted();
}

// 予備動作終了
void UGA_HeavyStrongAttack::OnPreAttackCompleted()
{
    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (!Minion)
    {
        return;
    }

    float PlayRate = Minion->AttackPlayRate;

    // 本攻撃Montage
    if (AttackMontage)
    {
        UAbilityTask_PlayMontageAndWait* MontageTask =
            UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
                this,
                NAME_None,
                AttackMontage,
                PlayRate);

        UE_LOG(LogTemp, Warning,
            TEXT("[Before Montage] ActorScale: %s / MeshScale: %s"),
            *Minion->GetActorScale3D().ToString(),
            *Minion->GetMesh()->GetRelativeScale3D().ToString());

        MontageTask->OnCompleted.AddDynamic(
            this,
            &UGA_HeavyStrongAttack::OnMontageCompleted);

        MontageTask->OnInterrupted.AddDynamic(
            this,
            &UGA_HeavyStrongAttack::OnMontageInterrupted);

        MontageTask->ReadyForActivation();
    }
    else
    {
        Minion->SetIsAttacking(false);
        Minion->SetAttackRotationLock(false);

        EndAbility(
            CurrentSpecHandle,
            CurrentActorInfo,
            CurrentActivationInfo,
            true,
            false);
    }
}

// 予備動作中断
void UGA_HeavyStrongAttack::OnPreAttackInterrupted()
{
    AHeavyMinion* Minion =Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion)
    {
        //攻撃予兆を削除
        Minion->ClearHeavyRockWarnings();

        if (!Minion->IsDead())
        {
            Minion->SetIsAttacking(false);
            Minion->SetAttackRotationLock(false);
        }
    }

    EndAbility(
        CurrentSpecHandle,
        CurrentActorInfo,
        CurrentActivationInfo,
        true,
        false);
}
// 本攻撃終了
void UGA_HeavyStrongAttack::OnMontageCompleted()
{
    AHeavyMinion* Minion =Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion)
    {
        // 攻撃予兆を削除
        Minion->ClearHeavyRockWarnings();

        if (!Minion->IsDead())
        {
            Minion->SetIsAttacking(false);
            Minion->SetAttackRotationLock(false);
        }
    }

    EndAbility(
        CurrentSpecHandle,
        CurrentActorInfo,
        CurrentActivationInfo,
        true,
        false);
}
// 本攻撃中断
void UGA_HeavyStrongAttack::OnMontageInterrupted()
{
    AHeavyMinion* Minion =Cast<AHeavyMinion>(GetAvatarActorFromActorInfo());

    if (Minion)
    {
        // 攻撃予兆を削除
        Minion->ClearHeavyRockWarnings();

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