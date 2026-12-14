//担当：飯島
//転がる岩処理


#include "RollingRock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SplineComponent.h"
#include "RockDestruction.h"
#include "Engine/World.h"
#include "../StageGimmick/Component/GimmickDamageComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

//コンストラクタ
ARollingRock::ARollingRock()
{
	PrimaryActorTick.bCanEverTick = true;

    PrimaryActorTick.bStartWithTickEnabled = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

    SetRootComponent(SceneRoot);

    RockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RockMesh"));

    RockMesh->SetupAttachment(SceneRoot);

    RockMesh->SetSimulatePhysics(false);
    RockMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // ダメージコンポーネントの生成
    DamageComponent = CreateDefaultSubobject<UGimmickDamageComponent>(TEXT("DamageComponent"));
}

//毎フレーム処理
void ARollingRock::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 移動前の座標
    const FVector PreviousLocation =
        GetActorLocation();

    switch (CurrentState)
    {
    case ERollingRockState::Falling:

        UpdateFalling(DeltaTime);
        break;

    case ERollingRockState::Landing:

        UpdateLanding(DeltaTime);
        break;

    case ERollingRockState::Rolling:

        UpdateRolling(DeltaTime);
        break;

    default:

        return;
    }

    // プールへ返却された場合は処理しない
    if (!IsRockActive()) return;

    // 移動後の座標
    const FVector CurrentLocation =
        GetActorLocation();

    // 攻撃判定
    CheckDamageCollision(
        PreviousLocation,
        CurrentLocation
    );

    // 攻撃判定後に破壊処理
    if (bReachedEnd && IsRockActive())
    {
        OnReachedEnd();
    }
}

// 移動開始
void ARollingRock::StartRolling(USplineComponent* InSpline,float InSpeed)
{
    if (!IsValid(InSpline)) return;

    if (CurrentState != ERollingRockState::Inactive) return;

    TargetSpline = InSpline;

    RollingSpeed = FMath::Max(InSpeed, 0.0f);

    CurrentDistance = 0.0f;

    // 着地点を取得
    LandingLocation = TargetSpline->GetLocationAtDistanceAlongSpline( 0.0f, ESplineCoordinateSpace::World);

    // メッシュの回転初期化
    RockMesh->SetRelativeRotation( FRotator::ZeroRotator);

    // 落下状態へ変更
    ChangeState(ERollingRockState::Falling);

    // 表示・当たり判定を有効化
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
}

// 移動停止
void ARollingRock::StopRolling()
{
    DeactivateRock();
}

void ARollingRock::DeactivateRock()
{
    // ステートを待機状態にする
    ChangeState(ERollingRockState::Inactive);

    // Tickを停止
    SetActorTickEnabled(false);

    // 非表示
    SetActorHiddenInGame(true);

    // 当たり判定を無効化
    SetActorEnableCollision(false);

    // 移動情報を初期化
    CurrentDistance = 0.0f;
    FallSpeed = 0.0f;
    LandingElapsedTime = 0.0f;

    // スプライン参照解除
    TargetSpline = nullptr;

    // 終点到達フラグ初期化
    bReachedEnd = false;

    // ダメージ履歴初期化
    if (IsValid(DamageComponent))
    {
        DamageComponent->ResetHitHistory();
    }
}

// 移動処理
void ARollingRock::UpdateRolling(float DeltaTime)
{
    if (!IsValid(TargetSpline))
    {
        StopRolling();
        return;
    }

    const float SplineLength =TargetSpline->GetSplineLength();

    const float PreviousDistance = CurrentDistance;

    // 移動距離更新
    CurrentDistance = FMath::Clamp(CurrentDistance + RollingSpeed * DeltaTime, 0.0f,SplineLength);

    // 移動先の座標
    const FVector NewLocation =TargetSpline->GetLocationAtDistanceAlongSpline( CurrentDistance, ESplineCoordinateSpace::World);

    // スプラインの進行方向
    const FVector MoveDirection =TargetSpline->GetDirectionAtDistanceAlongSpline( CurrentDistance, ESplineCoordinateSpace::World);

    // スプラインの上方向
    const FVector UpDirection =TargetSpline->GetUpVectorAtDistanceAlongSpline( CurrentDistance, ESplineCoordinateSpace::World);

    // 座標更新
    SetActorLocation(NewLocation);

    // メッシュ回転
    UpdateRockRotation( CurrentDistance - PreviousDistance, MoveDirection, UpDirection);

    // 終点到達
    if (CurrentDistance >= SplineLength)
    {
        // 終点に到達したことを通知
        bReachedEnd = true;
    }
}

// メッシュの回転
void ARollingRock::UpdateRockRotation( float MoveDistance, const FVector& MoveDirection, const FVector& UpDirection)
{
    // 岩のサイズ倍率
    const float Scale = GetActorScale3D().X;

    // 拡大後の半径
    const float ScaledRadius = RockRadius * Scale;

    if (ScaledRadius <= KINDA_SMALL_NUMBER) return;

    // 回転軸
    const FVector RotationAxis =
        FVector::CrossProduct(
            UpDirection,
            MoveDirection
        ).GetSafeNormal();

    if (RotationAxis.IsNearlyZero()) return;

    // サイズによる回転速度補正
    const float ScaleCorrection =
        FMath::Pow(Scale, ScaleRotationPower);

    // 回転角度
    const float RotationAngle =
        (MoveDistance / ScaledRadius)
        * RotationSpeedMultiplier
        * ScaleCorrection;

    const FQuat RotationQuat(
        RotationAxis,
        RotationAngle
    );

    RockMesh->AddWorldRotation(RotationQuat);
}

// 終点到達
void ARollingRock::OnReachedEnd()
{
    ChangeState(ERollingRockState::Breaking);

    // 破壊演出用クラスが設定されているか
    if (DestructionClass)
    {
        // メッシュの座標・回転・サイズを取得
        const FTransform SpawnTransform = RockMesh->GetComponentTransform();

        FActorSpawnParameters SpawnParams;

        SpawnParams.Owner = GetOwner();

        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        // 破壊用Actorを生成
        GetWorld()->SpawnActor<ARockDestruction>(
            DestructionClass,
            SpawnTransform,
            SpawnParams
        );
    }

    // 岩本体をプールに返却
    DeactivateRock();
}

void ARollingRock::ChangeState(ERollingRockState NewState)
{
    if (CurrentState == NewState) return;

    CurrentState = NewState;

    switch (CurrentState)
    {
    case ERollingRockState::Inactive:

        SetActorTickEnabled(false);
        break;

    case ERollingRockState::Falling:

        SetActorTickEnabled(true);
        OnFallingStart();
        break;

    case ERollingRockState::Landing:

        OnLandingStart();
        break;

    case ERollingRockState::Rolling:

        OnRollingStart();
        break;

    case ERollingRockState::Breaking:

        SetActorTickEnabled(false);
        break;
    }
}

void ARollingRock::UpdateFalling(float DeltaTime)
{
    FVector NewLocation = GetActorLocation();

    // 落下距離の計算
    const float FallDistance =FallSpeed * DeltaTime +0.5f * FallGravity * FMath::Square(DeltaTime);

    // 重力による加速
    FallSpeed += FallGravity * DeltaTime;

    NewLocation.Z -= FallDistance;

    // 着地点に到達
    if (NewLocation.Z <= LandingLocation.Z)
    {
        SetActorLocation(LandingLocation);

        ChangeState(ERollingRockState::Landing);

        return;
    }

    SetActorLocation(NewLocation);
}

void ARollingRock::UpdateLanding(float DeltaTime)
{
    LandingElapsedTime += DeltaTime;

    if (LandingElapsedTime >= LandingWaitTime)
    {
        ChangeState(ERollingRockState::Rolling);
    }
}

void ARollingRock::OnFallingStart()
{
    FallSpeed = 0.0f;

    // 落下開始座標
    const FVector DropLocation =LandingLocation +FVector(0.0f, 0.0f, DropHeight);

    SetActorLocation(DropLocation);
}

void ARollingRock::OnLandingStart()
{
    // 経過時間初期化
    LandingElapsedTime = 0.0f;

    // 落下速度初期化
    FallSpeed = 0.0f;

    // BP側の着地演出
    OnRockLanded();

    // 停止時間がない場合
    if (LandingWaitTime <= 0.0f)
    {
        ChangeState(ERollingRockState::Rolling);
    }
}

void ARollingRock::OnRollingStart()
{
    CurrentDistance = 0.0f;

    SetActorLocation(LandingLocation);
}

void ARollingRock::CheckDamageCollision(const FVector& StartLocation, const FVector& EndLocation)
{
    if (!IsRockActive()) return;

    if (!IsValid(DamageComponent)) return;

    if (!GetWorld()) return;

    // 拡大後の攻撃判定半径
    const float ScaledRadius =
        DamageRadius * GetActorScale3D().X;

    if (ScaledRadius <= KINDA_SMALL_NUMBER) return;

    // 判定結果
    TArray<FHitResult> HitResults;

    // 判定対象の設定
    FCollisionObjectQueryParams ObjectParams;

    ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

    // 自分自身を除外
    FCollisionQueryParams QueryParams;

    QueryParams.AddIgnoredActor(this);
    QueryParams.bFindInitialOverlaps = true;

    // 球体によるSweep判定
    GetWorld()->SweepMultiByObjectType(
        HitResults,
        StartLocation,
        EndLocation,
        FQuat::Identity,
        ObjectParams,
        FCollisionShape::MakeSphere(ScaledRadius),
        QueryParams
    );

    // 岩の移動方向
    const FVector MoveDirection =
        (EndLocation - StartLocation).GetSafeNormal();

    // ダメージ処理
    for (const FHitResult& Hit : HitResults)
    {
        AActor* HitActor = Hit.GetActor();

        if (!IsValid(HitActor)) continue;

        DamageComponent->ApplyGimmickDamage(
            HitActor,
            MoveDirection
        );
    }

    // デバッグ表示
    if (bShowDamageCollision)
    {
        DrawDebugSphere(
            GetWorld(),
            EndLocation,
            ScaledRadius,
            24,
            FColor::Red,
            false,
            0.0f
        );

        DrawDebugLine(
            GetWorld(),
            StartLocation,
            EndLocation,
            FColor::Green,
            false,
            0.0f,
            0,
            2.0f
        );
    }
}

