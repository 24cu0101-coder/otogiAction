//担当：飯島
//閉じ込めの門ギミック

#include "LockGateGimmick.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

// コンストラクタ
ALockGateGimmick::ALockGateGimmick()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;

    bAutoActivate = false;

    // ルート
    SceneRoot =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("SceneRoot"));

    SetRootComponent(SceneRoot);

    // 門の枠
    GateFrameMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("GateFrameMesh"));

    GateFrameMesh->SetupAttachment(SceneRoot);

    // 開閉する門
    GateMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("GateMesh"));

    GateMesh->SetupAttachment(SceneRoot);

    GateMesh->SetMobility(EComponentMobility::Movable);

    GateMesh->SetSimulatePhysics(false);

    GateMesh->SetCollisionProfileName(
        TEXT("BlockAllDynamic"));
}

void ALockGateGimmick::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (CurrentState == ELockGateState::Opening || CurrentState == ELockGateState::Closing)
    {
        UpdateGateMove(DeltaTime);
    }
}

void ALockGateGimmick::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    if (bStartClosed)
    {
        GateMesh->SetRelativeLocation(CloseLocation);

        CurrentState = ELockGateState::Closed;
    }
    else
    {
        GateMesh->SetRelativeLocation(OpenLocation);

        CurrentState = ELockGateState::Opened;
    }
}

void ALockGateGimmick::OpenGate()
{
    if (CurrentState == ELockGateState::Opened ||
        CurrentState == ELockGateState::Opening)
    {
        return;
    }

    StartGateMove(true);
}

// 門を閉める
void ALockGateGimmick::CloseGate()
{
    if (CurrentState == ELockGateState::Closed ||
        CurrentState == ELockGateState::Closing)
    {
        return;
    }

    StartGateMove(false);
}

// 門の移動開始
void ALockGateGimmick::StartGateMove(bool bOpen)
{
    ElapsedTime = 0.0f;

    // 現在座標を移動開始地点にする
    MoveStartLocation =
        GateMesh->GetRelativeLocation();

    if (bOpen)
    {
        CurrentState = ELockGateState::Opening;

        MoveTargetLocation = OpenLocation;

        CurrentDuration = OpenDuration;
    }
    else
    {
        CurrentState = ELockGateState::Closing;

        MoveTargetLocation = CloseLocation;

        CurrentDuration = CloseDuration;
    }

    // 移動途中で開閉を切り替えた場合の
    // 移動時間を補正
    const float TotalDistance =
        FVector::Distance(OpenLocation, CloseLocation);

    const float RemainingDistance =
        FVector::Distance(
            MoveStartLocation,
            MoveTargetLocation);

    if (TotalDistance > KINDA_SMALL_NUMBER)
    {
        CurrentDuration *=
            RemainingDistance / TotalDistance;
    }

    CurrentDuration =
        FMath::Max(CurrentDuration, 0.01f);

    SetActorTickEnabled(true);
}

// 門の移動更新
void ALockGateGimmick::UpdateGateMove(float DeltaTime)
{
    ElapsedTime += DeltaTime;

    // 移動進行度
    const float Alpha = FMath::Clamp(
        ElapsedTime / CurrentDuration,
        0.0f,
        1.0f);

    // 開閉時で補間方法を変更
    float MoveAlpha = Alpha;

    if (CurrentState == ELockGateState::Closing)
    {
        // 加速しながら閉じる
        MoveAlpha = FMath::InterpEaseIn(
            0.0f, 1.0f, Alpha, 2.0f);
    }
    else
    {
        // 滑らかに開く
        MoveAlpha = FMath::InterpEaseInOut(
            0.0f, 1.0f, Alpha, 2.0f);
    }

    // 移動座標計算
    const FVector NewLocation = FMath::Lerp(
        MoveStartLocation,
        MoveTargetLocation,
        MoveAlpha);

    GateMesh->SetRelativeLocation(NewLocation);

    // 移動完了
    if (Alpha >= 1.0f)
    {
        FinishGateMove();
    }
}

// 開閉完了処理
void ALockGateGimmick::FinishGateMove()
{
    // 最終座標を確定
    GateMesh->SetRelativeLocation(
        MoveTargetLocation);

    // Tick停止
    SetActorTickEnabled(false);

    if (CurrentState == ELockGateState::Opening)
    {
        CurrentState = ELockGateState::Opened;

        // 開放完了通知
        OnGateOpened.Broadcast();
    }
    else if (CurrentState == ELockGateState::Closing)
    {
        CurrentState = ELockGateState::Closed;

        // 閉鎖完了通知
        OnGateClosed.Broadcast();
    }
}

// ギミック発動
void ALockGateGimmick::OnActivate()
{
    Super::OnActivate();

    CloseGate();
}

// ギミック停止
void ALockGateGimmick::OnDeactivate()
{
    Super::OnDeactivate();

    OpenGate();
}

// ギミックリセット
void ALockGateGimmick::OnReset()
{
    Super::OnReset();

    SetActorTickEnabled(false);

    ElapsedTime = 0.0f;

    if (bStartClosed)
    {
        GateMesh->SetRelativeLocation(CloseLocation);

        CurrentState = ELockGateState::Closed;
    }
    else
    {
        GateMesh->SetRelativeLocation(OpenLocation);

        CurrentState = ELockGateState::Opened;
    }
}