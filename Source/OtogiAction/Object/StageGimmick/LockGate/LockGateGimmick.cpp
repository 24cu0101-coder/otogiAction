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

    const EStageGateState State = GetGateState();

    if (State == EStageGateState::Opening ||
        State == EStageGateState::Closing)
    {
        UpdateGateMove(DeltaTime);
    }
}

// 開放開始
void ALockGateGimmick::OnOpeningStart()
{
    StartGateMove(true);
}

// 閉鎖開始
void ALockGateGimmick::OnClosingStart()
{
    StartGateMove(false);
}

// 門の移動開始
void ALockGateGimmick::StartGateMove(bool bOpen)
{
    ElapsedTime = 0.0f;

    // 現在座標を移動開始地点にする
    MoveStartLocation =
        GateMesh->GetRelativeLocation();

    // 移動先を設定
    MoveTargetLocation =
        bOpen ? OpenLocation : CloseLocation;

    // 移動時間を設定
    CurrentDuration =
        bOpen ? OpenDuration : CloseDuration;

    // 門の全移動距離
    const float TotalDistance =
        FVector::Distance(
            OpenLocation,
            CloseLocation);

    // 残り移動距離
    const float RemainingDistance =
        FVector::Distance(
            MoveStartLocation,
            MoveTargetLocation);

    // 移動途中で開閉を切り替えた際の時間補正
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

    float MoveAlpha = Alpha;

    // 閉鎖時
    if (GetGateState() == EStageGateState::Closing)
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

    // 開放完了
    if (GetGateState() == EStageGateState::Opening)
    {
        FinishOpening();
    }
    // 閉鎖完了
    else if (GetGateState() == EStageGateState::Closing)
    {
        FinishClosing();
    }
}

// 門の初期化
void ALockGateGimmick::OnGateReset(bool bClosed)
{
    // 移動停止
    SetActorTickEnabled(false);

    // 移動情報初期化
    ElapsedTime = 0.0f;
    CurrentDuration = 0.0f;

    // 初期座標へ戻す
    GateMesh->SetRelativeLocation(
        bClosed ? CloseLocation : OpenLocation);

    MoveStartLocation =
        GateMesh->GetRelativeLocation();

    MoveTargetLocation = MoveStartLocation;
}

