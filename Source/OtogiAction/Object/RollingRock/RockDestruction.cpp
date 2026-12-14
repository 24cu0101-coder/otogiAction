//担当：飯島
//岩の破壊演出処理

#include "RockDestruction.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Field/FieldSystemComponent.h"
#include "TimerManager.h"

// コンストラクタ
ARockDestruction::ARockDestruction()
{
    PrimaryActorTick.bCanEverTick = false;

    GeometryCollection =CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));

    SetRootComponent(GeometryCollection);

    GeometryCollection->SetSimulatePhysics(true);

    // プレイヤー・敵との衝突を無効化
    GeometryCollection->SetCollisionResponseToChannel(
        ECC_Pawn,
        ECR_Ignore
    );

    FieldSystem =CreateDefaultSubobject<UFieldSystemComponent>(TEXT("FieldSystem"));

    FieldSystem->SetupAttachment(GeometryCollection);


}

// ゲーム開始時
void ARockDestruction::BeginPlay()
{
    Super::BeginPlay();

    // 物理オブジェクトの初期化を考慮して
    // 次のTickで破壊処理を行う
    BreakTimerHandle =GetWorldTimerManager().SetTimerForNextTick( this,&ARockDestruction::BreakRock);

    // 一定時間後にActorを破棄
    SetLifeSpan(FMath::Max(DestroyDelay, 0.1f));
}

// 岩の破壊処理
void ARockDestruction::BreakRock()
{
    const FVector BreakLocation =GetActorLocation();

    const float ScaledRadius =BreakRadius * GetActorScale3D().X;

    // GeometryCollectionに破壊用の力を加える
    FieldSystem->ApplyStrainField(true, BreakLocation, ScaledRadius, BreakStrength, 2);

    // 破片を放射状に飛ばす
    FieldSystem->ApplyRadialVectorFalloffForce(true, BreakLocation,ScaledRadius,ExplosionPower);

    // BP側の破壊演出
    OnRockDestroyed();
}