//担当：飯島
//岩ステージギミック処理

#include "RollingRockGimmick.h"
#include "RollingRock.h"

#include "Components/SceneComponent.h"
#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// コンストラクタ
ARollingRockGimmick::ARollingRockGimmick()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

    SetRootComponent(SceneRoot);

    RockSpline = CreateDefaultSubobject<USplineComponent>(TEXT("RockSpline"));

    RockSpline->SetupAttachment(SceneRoot);
}

// ギミック発動
void ARollingRockGimmick::OnActivate()
{
    Super::OnActivate();

    // 最初の岩を発動
    SpawnRock();

    // 一定時間ごとに岩を発動
    GetWorldTimerManager().SetTimer( SpawnTimerHandle, this, &ARollingRockGimmick::SpawnRock, FMath::Max(SpawnInterval, 0.1f), true);
}

// ギミック停止
void ARollingRockGimmick::OnDeactivate()
{
    Super::OnDeactivate();

    // 発動タイマー停止
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    // 全ての岩をプールに返却
    ReleaseAllRocks();
}

void ARollingRockGimmick::BeginPlay()
{
    // プールの初期化
    InitializePool();

    Super::BeginPlay();
}

void ARollingRockGimmick::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    for (ARollingRock* Rock : RockPool)
    {
        if (!IsValid(Rock)) continue;

        Rock->Destroy();
    }

    RockPool.Empty();

    Super::EndPlay(EndPlayReason);
}

void ARollingRockGimmick::OnReset()
{
    Super::OnReset();

    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    ReleaseAllRocks();
}

void ARollingRockGimmick::InitializePool()
{
    if (!RockClass) return;

    if (!RockPool.IsEmpty()) return;

    RockPool.Reserve(PoolSize);

    FActorSpawnParameters SpawnParams;

    SpawnParams.Owner = this;

    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (int32 i = 0; i < PoolSize; ++i)
    {
        ARollingRock* Rock = GetWorld()->SpawnActor<ARollingRock>( RockClass, GetActorLocation(), FRotator::ZeroRotator, SpawnParams);

        if (!IsValid(Rock)) continue;

        // 岩のサイズを設定（追加）
        Rock->SetActorScale3D(FVector(RockScale));

        // 初期状態は非アクティブ
        Rock->DeactivateRock();

        // プールに登録
        RockPool.Add(Rock);
    }
}

ARollingRock* ARollingRockGimmick::AcquireRock()
{
    for (ARollingRock* Rock : RockPool)
    {
        if (!IsValid(Rock)) continue;

        // 使用されていない岩を取得
        if (!Rock->IsRockActive())
        {
            return Rock;
        }
    }

    // 全て使用中
    return nullptr;
}

void ARollingRockGimmick::ReleaseAllRocks()
{
    for (ARollingRock* Rock : RockPool)
    {
        if (!IsValid(Rock)) continue;

        Rock->DeactivateRock();
    }
}

// 岩の生成
void ARollingRockGimmick::SpawnRock()
{
    if (!IsGimmickActive()) return;

    if (!IsValid(RockSpline)) return;

    // プールから岩を取得
    ARollingRock* Rock = AcquireRock();

    if (!IsValid(Rock)) return;

    // 岩の発動
    Rock->StartRolling(RockSpline,RollingSpeed);
}