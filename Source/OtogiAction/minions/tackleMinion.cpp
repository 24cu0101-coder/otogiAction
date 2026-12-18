
#include "tackleMinion.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "minionsAttackComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BrainComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AtackleMinion::AtackleMinion()
{
    PrimaryActorTick.bCanEverTick = true;

    //攻撃予兆用メッシュ
    TackleWarningMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TackleWarningMesh"));

    TackleWarningMesh->SetupAttachment(RootComponent);

    //エンジン標準のPlaneを使用
    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane"));

    if (PlaneMesh.Succeeded())
    {
        TackleWarningMesh->SetStaticMesh(PlaneMesh.Object);
    }

    //当たり判定を無効化
    TackleWarningMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    //初期状態では非表示
    TackleWarningMesh->SetVisibility(false);
}

void AtackleMinion::BeginPlay()
{
    Super::BeginPlay();

    //動的マテリアルを作成
    if (TackleWarningMesh && TackleWarningMaterial)
    {
        TackleWarningMID = TackleWarningMesh->CreateDynamicMaterialInstance(0,TackleWarningMaterial );

        if (TackleWarningMID)
        {
            //最初は全体を薄い赤色にする
            TackleWarningMID->SetScalarParameterValue( TEXT("FillAmount"), -0.05f );
        }
    }

    if (TackleWarningMesh)
    {
        TackleWarningMesh->SetVisibility(false);
    }
}

void AtackleMinion::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    switch (TackleState)
    {
    case ETackleState::Idle:
    {
        //Playerを発見しているか確認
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
        //AIControllerを取得
        AAIController* AI = Cast<AAIController>(GetController());

        if (AI && AI->GetBlackboardComponent())
        {
            //プレイヤーを取得
            AActor* Player = Cast<AActor>(AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer") );

            if (Player)
            {
                //プレイヤーの最新座標を取得
                TargetLocation = Player->GetActorLocation();

                //プレイヤーの方向を向く
                FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal2D();

                if (!Direction.IsNearlyZero())
                {
                    SetActorRotation(Direction.Rotation());
                }

                //攻撃予兆の位置と向きを更新
                UpdateTackleWarning();
            }
        }

        //チャージ時間を計測
        StateTimer += DeltaTime;

        //チャージ進行度を計算
        float Progress = FMath::Clamp(StateTimer / FMath::Max(ChargeDuration, 0.001f),0.0f,1.0f );

        //濃い赤色が広がる範囲を更新
        if (TackleWarningMID)
        {
            //マテリアルの境界幅を考慮して最後まで塗りつぶす
            float Fill = FMath::Lerp(-0.05f, 1.05f, Progress);

            TackleWarningMID->SetScalarParameterValue(TEXT("FillAmount"), Fill);
        }

        //チャージ終了で突進
        if (StateTimer >= ChargeDuration)
        {
            StartTackle();
        }

        break;
    }

    case ETackleState::Tackling:
    {
        FVector CurrentLocation = GetActorLocation();

        //固定した突進方向を使用
        FVector Direction = TackleDirection;

        FVector NextLocation = CurrentLocation + Direction * TackleSpeed * DeltaTime;

        float MovedDistance = FVector::Dist2D(StartLocation, NextLocation);

        if (MovedDistance >= TackleDistance)
        {
            StartResting();
            break;
        }

        //突進移動
        SetActorLocation(NextLocation, true);

        //まだ攻撃が当たっていない場合だけ判定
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

            //Behavior Treeを再開
            if (AAIController* AI = Cast<AAIController>(GetController()))
            {
                if (AI->GetBrainComponent())
                {
                    AI->GetBrainComponent()->ResumeLogic(TEXT("Tackle Finished"));
                }
            }
        }

        break;
    }
    }
}

//チャージ開始
void AtackleMinion::StartCharging()
{
    AAIController* AI = Cast<AAIController>(GetController());

    if (!AI || !AI->GetBlackboardComponent())
    {
        return;
    }

    AActor* Player = Cast<AActor>( AI->GetBlackboardComponent()->GetValueAsObject("TargetPlayer"));

    if (!Player)
    {
        return;
    }

    //AIの移動を停止
    AI->StopMovement();

    //Behavior Treeを一時停止
    if (AI->GetBrainComponent())
    {
        AI->GetBrainComponent()->PauseLogic(TEXT("Tackle Charging"));
    }

    //Playerの位置を記録
    TargetLocation = Player->GetActorLocation();

    //Playerの方向を向く
    FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal2D();

    if (!Direction.IsNearlyZero())
    {
        SetActorRotation(Direction.Rotation());
    }

    //状態変更
    TackleState = ETackleState::Charging;
    StateTimer = 0.0f;

    //赤色の進行度をリセット
    if (TackleWarningMID)
    {
        TackleWarningMID->SetScalarParameterValue(TEXT("FillAmount"),-0.05f);
    }

    //攻撃予兆を表示
    UpdateTackleWarning();

    //チャージMontage再生
    if (ChargeMontage && GetMesh())
    {
        if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
        {
            AnimInstance->Montage_Play(ChargeMontage);
        }
    }
}

//突進開始
void AtackleMinion::StartTackle()
{
    //突進開始位置を記録
    StartLocation = GetActorLocation();

    //突進方向を固定
    TackleDirection = (TargetLocation - StartLocation).GetSafeNormal2D();

    //方向が取得できない場合は現在の前方を使用
    if (TackleDirection.IsNearlyZero())
    {
        TackleDirection = GetActorForwardVector().GetSafeNormal2D();
    }

    //突進方向に向きを固定
    SetActorRotation(TackleDirection.Rotation());

    //攻撃予兆を最後まで濃い赤色にする
    if (TackleWarningMID)
    {
        TackleWarningMID->SetScalarParameterValue( TEXT("FillAmount"),1.05f );
    }

    //攻撃予兆を消す
    if (TackleWarningMesh)
    {
        TackleWarningMesh->SetVisibility(false);
    }

    TackleState = ETackleState::Tackling;
    StateTimer = 0.0f;

    //突進開始時に攻撃判定をリセット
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

    //突進Montage再生
    if (TackleMontage)
    {
        PlayAnimMontage(TackleMontage);
    }
}

//休憩開始
void AtackleMinion::StartResting()
{
    //旋回設定を元に戻す
    bUseControllerRotationYaw = bPreviousUseControllerRotationYaw;

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->bOrientRotationToMovement = bPreviousOrientRotationToMovement;
        Movement->bUseControllerDesiredRotation = bPreviousUseControllerDesiredRotation;
    }

    //状態変更
    TackleState = ETackleState::Resting;
    StateTimer = 0.0f;

    //休憩Montage再生
    if (RestMontage)
    {
        PlayAnimMontage(RestMontage);
    }
}

float AtackleMinion::ModifyIncomingDamage(float Damage) const
{
    //Rest中だけ被ダメージ3倍
    if (TackleState == ETackleState::Resting)
    {
        return Damage * 3.0f;
    }

    return Damage;
}

//攻撃予兆の位置と向きを更新
void AtackleMinion::UpdateTackleWarning()
{
    if (!TackleWarningMesh)
    {
        return;
    }

    //プレイヤー方向を取得
    FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal2D();

    if (Direction.IsNearlyZero())
    {
        return;
    }

    //突進方向の中央位置
    FVector WarningLocation = GetActorLocation() + Direction * (TackleDistance * 0.5f);

    //地面の高さに合わせる
    float GroundOffset = 5.0f;

    if (GetCapsuleComponent())
    {
        WarningLocation.Z -= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    }

    WarningLocation.Z += GroundOffset;

    //突進方向に回転
    FRotator WarningRotation = Direction.Rotation();

    //位置と回転を設定
    TackleWarningMesh->SetWorldLocation(WarningLocation);
    TackleWarningMesh->SetWorldRotation(WarningRotation);

    //Planeの大きさを設定
    TackleWarningMesh->SetWorldScale3D( FVector(TackleDistance / 100.0f,WarningWidth / 100.0f, 1.0f) );

    //予兆を表示
    TackleWarningMesh->SetVisibility(true);
}
