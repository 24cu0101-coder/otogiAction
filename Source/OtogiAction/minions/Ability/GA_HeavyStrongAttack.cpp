
#include "GA_HeavyStrongAttack.h"

#include "OtogiAction/minions/HeavyMinion.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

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

    // 予備動作中はPlayerを追えるようにする
    Minion->SetAttackRotationLock(false);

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

    // 本攻撃直前にPlayerの位置を取得
    ACharacter* Player =
        UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);

    if (Player)
    {
        FVector Direction =
            Player->GetActorLocation() - Minion->GetActorLocation();

        // 上下方向は無視して水平方向だけ向く
        Direction.Z = 0.0f;

        if (!Direction.IsNearlyZero())
        {
            FRotator TargetRotation = Direction.Rotation();

            // 本攻撃直前にPlayerへ向く
            Minion->SetActorRotation(
                FRotator(0.0f, TargetRotation.Yaw, 0.0f)
            );
        }
    }

    // 本攻撃中は回転を固定
    Minion->SetAttackRotationLock(true);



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