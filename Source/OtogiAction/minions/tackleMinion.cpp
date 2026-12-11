
#include "tackleMinion.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "minionsAttackComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AtackleMinion::AtackleMinion()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AtackleMinion::BeginPlay()
{
    Super::BeginPlay();

}
void AtackleMinion::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    switch (TackleState)
    {
    case ETackleState::Idle:
    {
        // Playerを発見しているか確認
        AAIController* AI = Cast<AAIController>(GetController());

        if (AI && AI->GetBlackboardComponent())
        {
            AActor* Player = Cast<AActor>(AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

            if (Player)
            {
                StartCharging();
            }
        }
        break;
    }

    case ETackleState::Charging:
    {
        // AIControllerを取得
        AAIController* AI = Cast<AAIController>(GetController());

        if (AI && AI->GetBlackboardComponent())
        {
            // プレイヤーを取得
            AActor* Player = Cast<AActor>(AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

            if (Player)
            {
                // プレイヤーの最新座標を取得し続ける
                TargetLocation = Player->GetActorLocation();

                // プレイヤーの方向を向く
                FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal2D();

                if (!Direction.IsNearlyZero())
                {
                    SetActorRotation(Direction.Rotation());
                }
            }
        }

        // 溜め時間を計測
        StateTimer += DeltaTime;

        // 溜め時間が終了したら突進
        if (StateTimer >= ChargeDuration)
        {
            StartTackle();
        }

        break;
    }

    case ETackleState::Tackling:
    {
        FVector CurrentLocation = GetActorLocation();

        FVector Direction = (TargetLocation - StartLocation).GetSafeNormal2D();

        FVector NextLocation = CurrentLocation + Direction * TackleSpeed * DeltaTime;

        float MovedDistance = FVector::Dist2D(StartLocation, NextLocation);

        if (MovedDistance >= TackleDistance)
        {
            StartResting();
            break;
        }

        // 突進移動
        SetActorLocation(NextLocation, true);

        // まだ攻撃が当たっていない場合だけ判定
        if (!bHasHitPlayerDuringTackle)
        {
            if (AttackComponent)
            {
                if (AttackComponent->ExecuteTackleHit())
                {
                    bHasHitPlayerDuringTackle = true;
                }
            }
        }

        break;
    }

    case ETackleState::Resting:
    {
        StateTimer += DeltaTime;

        if (StateTimer >= RestDuration)
        {
            TackleState = ETackleState::Idle;
            StateTimer = 0.0f;
        }
        break;
    }
    }
}


// チャージ開始
void AtackleMinion::StartCharging()
{
    AAIController* AI = Cast<AAIController>(GetController());

    if (!AI || !AI->GetBlackboardComponent())
    {
        return;
    }

    AActor* Player = Cast<AActor>(AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

    if (!Player)
    {
        return;
    }

    // AIの移動を停止
    AI->StopMovement();

    // Playerの位置を記録
    TargetLocation = Player->GetActorLocation();

    // Playerの方向を向く
    FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal2D();

    SetActorRotation(Direction.Rotation());

    // 状態変更
    TackleState = ETackleState::Charging;
    StateTimer = 0.0f;

    // チャージMontage再生
    /*if (ChargeMontage)
    {
        float Result = PlayAnimMontage(ChargeMontage);

        UE_LOG(LogTemp, Warning,
            TEXT("Charge Montage Result: %f"), Result);
    }
    else
    {
        UE_LOG(LogTemp, Error,
            TEXT("ChargeMontage is NULL"));
    }*/
    USkeletalMeshComponent* MeshComp = GetMesh();

    UAnimInstance* AnimInstance = MeshComp->GetAnimInstance();

    float Result = AnimInstance->Montage_Play(ChargeMontage);
}


// 突進開始
void AtackleMinion::StartTackle()
{
    StartLocation = GetActorLocation();

    TackleState = ETackleState::Tackling;
    StateTimer = 0.0f;

    // 突進開始時に攻撃判定をリセット
    bHasHitPlayerDuringTackle = false;

    bPreviousUseControllerRotationYaw = bUseControllerRotationYaw;

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        bPreviousOrientRotationToMovement = Movement->bOrientRotationToMovement;

        bPreviousUseControllerDesiredRotation = Movement->bUseControllerDesiredRotation;

        Movement->bOrientRotationToMovement = false;
        Movement->bUseControllerDesiredRotation = false;
    }

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();

        //プレイヤーの方向を向かなくする
        AI->ClearFocus(EAIFocusPriority::Gameplay);
    }

    bUseControllerRotationYaw = false;

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->bOrientRotationToMovement = false;
        Movement->bUseControllerDesiredRotation = false;
    }


    if (TackleMontage)
    {
        PlayAnimMontage(TackleMontage);
    }
}

// 休憩開始
void AtackleMinion::StartResting()
{
    bUseControllerRotationYaw = bPreviousUseControllerRotationYaw;

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->bOrientRotationToMovement = bPreviousOrientRotationToMovement;

        Movement->bUseControllerDesiredRotation = bPreviousUseControllerDesiredRotation;
    }
    // 状態変更
    TackleState = ETackleState::Resting;
    StateTimer = 0.0f;

    // 休憩Montage再生
    if (RestMontage)
    {
        PlayAnimMontage(RestMontage);
    }
}

float AtackleMinion::ModifyIncomingDamage(float Damage) const
{
    // Rest中だけ被ダメージ3倍
    if (TackleState == ETackleState::Resting)
    {
        return Damage * 3.0f;
    }

    return Damage;
}