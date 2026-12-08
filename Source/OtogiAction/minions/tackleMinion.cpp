
#include "tackleMinion.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AtackleMinion::AtackleMinion()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AtackleMinion::BeginPlay()
{
    Super::BeginPlay();

    if (GetMesh())
    {
        UE_LOG(LogTemp, Warning, TEXT("Tackle Mesh: %s"),
            *GetMesh()->GetName());

        UE_LOG(LogTemp, Warning, TEXT("Tackle SkeletalMesh: %s"),
            GetMesh()->GetSkeletalMeshAsset()
            ? *GetMesh()->GetSkeletalMeshAsset()->GetName()
            : TEXT("NULL"));

        UE_LOG(LogTemp, Warning, TEXT("Tackle AnimInstance: %s"),
            GetMesh()->GetAnimInstance()
            ? TEXT("取得成功")
            : TEXT("NULL"));
    }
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
            AActor* Player = Cast<AActor>(
                AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer")
            );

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
            AActor* Player = Cast<AActor>(
                AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer")
            );

            if (Player)
            {
                // プレイヤーの最新座標を取得し続ける
                TargetLocation = Player->GetActorLocation();

                // プレイヤーの方向を向く
                FVector Direction =
                    (TargetLocation - GetActorLocation()).GetSafeNormal2D();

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

        FVector Direction =
            (TargetLocation - StartLocation).GetSafeNormal2D();

        FVector NextLocation =
            CurrentLocation + Direction * TackleSpeed * DeltaTime;

        float MovedDistance =
            FVector::Dist2D(StartLocation, NextLocation);

        if (MovedDistance >= TackleDistance)
        {
            StartResting();
            break;
        }

        SetActorLocation(NextLocation, true);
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

    AActor* Player = Cast<AActor>(
        AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer")
    );

    if (!Player)
    {
        return;
    }

    // AIの移動を停止
    AI->StopMovement();

    // Playerの位置を記録
    TargetLocation = Player->GetActorLocation();

    // Playerの方向を向く
    FVector Direction =
        (TargetLocation - GetActorLocation()).GetSafeNormal2D();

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

    if (!MeshComp)
    {
        UE_LOG(LogTemp, Error, TEXT("Mesh is NULL"));
        return;
    }

    UAnimInstance* AnimInstance = MeshComp->GetAnimInstance();

    if (!AnimInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("AnimInstance is NULL"));
        return;
    }

    UE_LOG(LogTemp, Warning,
        TEXT("AnimInstance: %s"),
        *AnimInstance->GetClass()->GetName());

    UE_LOG(LogTemp, Warning,
        TEXT("Montage: %s"),
        ChargeMontage ? *ChargeMontage->GetName() : TEXT("NULL"));

    float Result = AnimInstance->Montage_Play(ChargeMontage);

    UE_LOG(LogTemp, Warning,
        TEXT("Montage_Play Result: %f"), Result);
}


// 突進開始
void AtackleMinion::StartTackle()
{
    // 突進開始位置を記録
    StartLocation = GetActorLocation();

    // 状態変更
    TackleState = ETackleState::Tackling;
    StateTimer = 0.0f;

    // AIの移動を停止
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();
    }

    // 突進Montage再生
    if (TackleMontage)
    {
        PlayAnimMontage(TackleMontage);
    }
}


// 休憩開始
void AtackleMinion::StartResting()
{
    // 状態変更
    TackleState = ETackleState::Resting;
    StateTimer = 0.0f;

    // 休憩Montage再生
    if (RestMontage)
    {
        PlayAnimMontage(RestMontage);
    }
}
