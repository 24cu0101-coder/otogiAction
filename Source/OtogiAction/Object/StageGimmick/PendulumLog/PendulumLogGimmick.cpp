//担当：飯島
//振り子の丸太ギミック

#include "PendulumLogGimmick.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

// コンストラクタ
APendulumLogGimmick::APendulumLogGimmick()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;

    bAutoActivate = true;

    // ルート
    SceneRoot =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("SceneRoot"));

    SetRootComponent(SceneRoot);

    // 振り子の中心点
    PendulumPivot =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("PendulumPivot"));

    PendulumPivot->SetupAttachment(SceneRoot);

    // 縄のメッシュ
    RopeMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("RopeMesh"));

    RopeMesh->SetupAttachment(PendulumPivot);

    RopeMesh->SetMobility(EComponentMobility::Movable);
    RopeMesh->SetSimulatePhysics(false);
    RopeMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision);

    // 丸太のメッシュ
    LogMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("LogMesh"));

    LogMesh->SetupAttachment(PendulumPivot);

    LogMesh->SetMobility(EComponentMobility::Movable);
    LogMesh->SetSimulatePhysics(false);
    LogMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision);
}

// 毎フレーム処理
void APendulumLogGimmick::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!IsGimmickActive()) return;

    UpdatePendulum(DeltaTime);
}

// エディター上での設定反映
void APendulumLogGimmick::OnConstruction(
    const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    UpdateLogPosition();

    ElapsedTime = 0.0f;

    UpdatePendulum(0.0f);
}

// 丸太の位置設定
void APendulumLogGimmick::UpdateLogPosition()
{
    LogMesh->SetRelativeLocation(
        FVector(0.0f, 0.0f, -ArmLength));
}

// ギミック発動
void APendulumLogGimmick::OnActivate()
{
    Super::OnActivate();

    ElapsedTime = 0.0f;

    UpdateLogPosition();
    UpdatePendulum(0.0f);

    SetActorTickEnabled(true);
}

// ギミック停止
void APendulumLogGimmick::OnDeactivate()
{
    Super::OnDeactivate();

    SetActorTickEnabled(false);
}

// ギミックリセット
void APendulumLogGimmick::OnReset()
{
    Super::OnReset();

    ElapsedTime = 0.0f;

    UpdateLogPosition();
    UpdatePendulum(0.0f);
}

// 振り子更新
void APendulumLogGimmick::UpdatePendulum(
    float DeltaTime)
{
    ElapsedTime += DeltaTime;

    // 開始位相をラジアンに変換
    const float Phase =
        FMath::DegreesToRadians(InitialPhase);

    // 現在の振り子角度
    const float CurrentAngle =
        MaxSwingAngle *
        FMath::Sin(
            ElapsedTime * SwingSpeed * 2.0f * PI
            + Phase);

    // 中心点を回転
    PendulumPivot->SetRelativeRotation(
        FRotator(0.0f, 0.0f, CurrentAngle));
}

