//担当：飯島
//振り子の丸太ギミック

#include "PendulumLogGimmick.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "../Component/GimmickDamageComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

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

    // 攻撃判定用Box
    DamageCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("DamageCollision"));

    DamageCollision->SetupAttachment(LogMesh);

    DamageCollision->SetBoxExtent(
        FVector(150.0f, 50.0f, 50.0f));

    // 判定範囲の取得にのみ使用する
    DamageCollision->SetCollisionEnabled(
        ECollisionEnabled::NoCollision);

    DamageCollision->SetGenerateOverlapEvents(false);

    // 共通ダメージコンポーネント
    DamageComponent =
        CreateDefaultSubobject<UGimmickDamageComponent>(
            TEXT("DamageComponent"));
}

// 毎フレーム処理
void APendulumLogGimmick::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!IsGimmickActive()) return;

    // 移動前の攻撃判定のTransform
    const FTransform PreviousTransform =
        DamageCollision->GetComponentTransform();

    // 振り子更新
    UpdatePendulum(DeltaTime);

    // 移動後の攻撃判定のTransform
    const FTransform CurrentTransform =
        DamageCollision->GetComponentTransform();

    // 攻撃判定
    CheckDamageCollision(
        PreviousTransform,
        CurrentTransform);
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
    // 丸太の位置を更新
    LogMesh->SetRelativeLocation(
        FVector(0.0f, 0.0f, -ArmLength)
    );

    // 縄の長さと位置を更新
    UpdateRopeTransform();
}

void APendulumLogGimmick::UpdateRopeTransform()
{
    if (!IsValid(RopeMesh)) return;

    if (RopeMeshLength <= KINDA_SMALL_NUMBER)
        return;

    // 縄の長さの倍率を計算
    const float LengthScale =
        ArmLength / RopeMeshLength;

    // 縄の長さと太さを設定
    RopeMesh->SetRelativeScale3D(
        FVector(
            RopeThickness,
            RopeThickness,
            LengthScale
        )
    );

    // 縄を中心点と丸太の中間に配置
    RopeMesh->SetRelativeLocation(
        FVector(
            0.0f,
            0.0f,
            -ArmLength * 0.5f
        )
    );
}

void APendulumLogGimmick::CheckDamageCollision(const FTransform& PreviousTransform, const FTransform& CurrentTransform)
{
    if (!IsValid(DamageComponent)) return;

    if (!GetWorld()) return;

    // 移動前後の座標
    const FVector StartLocation =
        PreviousTransform.GetLocation();

    const FVector EndLocation =
        CurrentTransform.GetLocation();

    // 移動前後の回転
    const FQuat StartRotation =
        PreviousTransform.GetRotation();

    const FQuat EndRotation =
        CurrentTransform.GetRotation();

    // 拡大後のBoxのサイズ
    const FVector BoxExtent =
        DamageCollision->GetScaledBoxExtent();

    // 回転角度の差
    const float RotationDelta =
        FMath::RadiansToDegrees(
            StartRotation.AngularDistance(
                EndRotation));

    // 判定回数を計算
    const int32 SweepCount = FMath::Max(
        1,
        FMath::CeilToInt(
            RotationDelta /
            FMath::Max(MaxSweepAngle, 1.0f)));

    // 判定対象
    FCollisionObjectQueryParams ObjectParams;

    ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

    // 自分自身を除外
    FCollisionQueryParams QueryParams;

    QueryParams.AddIgnoredActor(this);
    QueryParams.bFindInitialOverlaps = true;

    // 同一フレームでの重複判定防止
    TSet<AActor*> HitActors;

    // 分割してSweep
    for (int32 i = 0; i < SweepCount; ++i)
    {
        const float StartAlpha =
            static_cast<float>(i) / SweepCount;

        const float EndAlpha =
            static_cast<float>(i + 1) / SweepCount;

        // 区間内の座標
        const FVector SweepStart =
            FMath::Lerp(
                StartLocation,
                EndLocation,
                StartAlpha);

        const FVector SweepEnd =
            FMath::Lerp(
                StartLocation,
                EndLocation,
                EndAlpha);

        // 区間内の回転
        const FQuat SweepRotation =
            FQuat::Slerp(
                StartRotation,
                EndRotation,
                (StartAlpha + EndAlpha) * 0.5f);

        // 判定結果
        TArray<FHitResult> HitResults;

        GetWorld()->SweepMultiByObjectType(
            HitResults,
            SweepStart,
            SweepEnd,
            SweepRotation,
            ObjectParams,
            FCollisionShape::MakeBox(BoxExtent),
            QueryParams);

        // 丸太の移動方向
        const FVector MoveDirection =
            (SweepEnd - SweepStart).GetSafeNormal();

        for (const FHitResult& Hit : HitResults)
        {
            AActor* HitActor = Hit.GetActor();

            if (!IsValid(HitActor)) continue;

            if (HitActors.Contains(HitActor))
                continue;

            HitActors.Add(HitActor);

            // ダメージ・吹き飛ばし
            DamageComponent->ApplyGimmickDamage(
                HitActor,
                MoveDirection);
        }
    }

    // デバッグ表示
    if (bShowDamageCollision)
    {
        DrawDebugBox(
            GetWorld(),
            EndLocation,
            BoxExtent,
            EndRotation,
            FColor::Red,
            false,
            0.0f,
            0,
            2.0f);
    }
}

// ギミック発動
void APendulumLogGimmick::OnActivate()
{
    Super::OnActivate();

    ElapsedTime = 0.0f;

    UpdateLogPosition();
    UpdatePendulum(0.0f);

    if (IsValid(DamageComponent))
    {
        DamageComponent->ResetHitHistory();
    }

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

    if (IsValid(DamageComponent))
    {
        DamageComponent->ResetHitHistory();
    }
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

