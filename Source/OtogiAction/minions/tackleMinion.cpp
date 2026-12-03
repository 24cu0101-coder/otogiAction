
#include "tackleMinion.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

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
        AAIController* AI = Cast<AAIController>(GetController());

        if (AI && AI->GetBlackboardComponent())
        {
            AActor* Player = Cast<AActor>( AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

            if (Player)
            {
                StartCharging();
            }
        }
        break;
    }

    case ETackleState::Charging:
    {
        StateTimer += DeltaTime;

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

void AtackleMinion::StartCharging()
{
    AAIController* AI = Cast<AAIController>(GetController());

    if (!AI || !AI->GetBlackboardComponent())
        return;

    AActor* Player = Cast<AActor>(AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

    if (!Player)
        return;

    // Playerの座標を記録
    TargetLocation = Player->GetActorLocation();

    // Playerの方向を向く
    FVector Direction =
        (TargetLocation - GetActorLocation()).GetSafeNormal2D();

    SetActorRotation(Direction.Rotation());

    TackleState = ETackleState::Charging;
    StateTimer = 0.0f;

    // チャージモーション再生
    if (ChargeMontage)
    {
        PlayAnimMontage(ChargeMontage);
    }
}

void AtackleMinion::StartTackle()
{
    StartLocation = GetActorLocation();

    TackleState = ETackleState::Tackling;
    StateTimer = 0.0f;

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();
    }

    // 突進モーション再生
    if (TackleMontage)
    {
        PlayAnimMontage(TackleMontage);
    }
}


void AtackleMinion::StartResting()
{
    TackleState = ETackleState::Resting;
    StateTimer = 0.0f;

    // 休憩モーション再生
    if (RestMontage)
    {
        PlayAnimMontage(RestMontage);
    }
}