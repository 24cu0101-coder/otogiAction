
#include "HeavyMinion.h"
#include "Components/StaticMeshComponent.h"
#include "OtogiAction/minions/Ability/GA_HeavyStrongAttack.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"

AHeavyMinion::AHeavyMinion()
{
    PrimaryActorTick.bCanEverTick = true;

    // ハンマーメッシュ
    HammerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HammerMesh"));

    HammerMesh->SetupAttachment(GetMesh(), TEXT("HammerSocket"));

    HammerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHeavyMinion::BeginPlay()
{
    Super::BeginPlay();

    // 移動速度
    GetCharacterMovement()->MaxWalkSpeed = HeavyMoveSpeed;

    // 攻撃力
    AttackPower = 50.0f;
}

void AHeavyMinion::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

/*void AHeavyMinion::SpawnHeavyRocks()
{
    if (!HeavyRockClass || !GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("HeavyRockClass is not set!"));
        return;
    }

    int32 RockCount = 5;

    // 岩を1個ずつ時間差で生成
    for (int32 i = 0; i < RockCount; i++)
    {
        float Delay = i * StrongRockInterval;

        FTimerHandle TimerHandle;

        TWeakObjectPtr<AHeavyMinion> WeakThis(this);

        GetWorld()->GetTimerManager().SetTimer(
            TimerHandle,
            [WeakThis, i]()
            {
                if (!WeakThis.IsValid())
                {
                    return;
                }

                AHeavyMinion* Minion = WeakThis.Get();

                // 中央から左右に20度ずつ広げる
                float Angle = (i - 2) * 20.0f;

                FVector Direction =
                    Minion->GetActorForwardVector().RotateAngleAxis(
                        Angle,
                        FVector::UpVector);

                // 岩の出現位置
                FVector SpawnLocation =
                    Minion->GetActorLocation() + Direction * 300.0f;

                // 岩の向き
                FRotator SpawnRotation = Direction.Rotation();

                FActorSpawnParameters SpawnParams;
                SpawnParams.Owner = Minion;
                SpawnParams.Instigator = Minion;

                Minion->GetWorld()->SpawnActor<AHeavyRockActor>(
                    Minion->HeavyRockClass,
                    SpawnLocation,
                    SpawnRotation,
                    SpawnParams);
            },
            Delay,
            false
        );
    }
}*/