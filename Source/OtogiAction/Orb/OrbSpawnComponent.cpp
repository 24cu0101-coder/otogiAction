#include "OrbSpawnComponent.h"
#include "OrbActor.h"

UOrbSpawnComponent::UOrbSpawnComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UOrbSpawnComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UOrbSpawnComponent::SpawnOrbs(AActor* OwnerEnemy,float Damage,int32 OrbMultiplier)
{
    if (!OrbClass || !OwnerEnemy)
    {
        return;
    }

    float RemainingDamage = Damage;

    OrbMultiplier = FMath::Max(1, OrbMultiplier);

    while (RemainingDamage > 0.f &&CurrentOrbCount < MaxOrbSpawn)
    {
        float OrbDamage = FMath::Min(10.f, RemainingDamage);

        // 倍率分のOrbを生成
        for (int32 i = 0;i < OrbMultiplier && CurrentOrbCount < MaxOrbSpawn; i++)
        {
            // 飛び出し先をランダムに決める
            float MinRadius = 100.f;
            float MaxRadius = 600.f;

            float Angle = FMath::RandRange(0.f, 360.f);
            float Radius = FMath::RandRange(MinRadius, MaxRadius);

            FVector RandomOffset( FMath::Cos(FMath::DegreesToRadians(Angle)) * Radius,FMath::Sin(FMath::DegreesToRadians(Angle)) * Radius,FMath::RandRange(50.f, 350.f) );

            FVector TargetLocation =
                OwnerEnemy->GetActorLocation() + RandomOffset;

            //敵の体内に生成
            FVector SpawnLocation = OwnerEnemy->GetActorLocation();

            AOrbActor* SpawnedOrb =
                GetWorld()->SpawnActor<AOrbActor>(OrbClass,SpawnLocation,FRotator::ZeroRotator );

            if (SpawnedOrb)
            {
                SpawnedOrb->SetOwnerEnemy(OwnerEnemy);
                SpawnedOrb->SetOrbDamage(OrbDamage);
                SpawnedOrb->SetSpawnComponent(this);

                //目標位置まで飛び出す
                SpawnedOrb->SetEmergenceTarget(TargetLocation);

                CurrentOrbCount++;
            }
        }

        RemainingDamage -= OrbDamage;
    }
}
void UOrbSpawnComponent::ReturnOrb()
{
    CurrentOrbCount = FMath::Max(0, CurrentOrbCount - 1);
}