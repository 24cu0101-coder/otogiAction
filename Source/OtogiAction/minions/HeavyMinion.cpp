#include "HeavyMinion.h"

#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "OtogiAction/minions/新しいフォルダー/HeavyRockActor.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"

AHeavyMinion::AHeavyMinion()
{
    PrimaryActorTick.bCanEverTick = true;

    // ハンマーメッシュ
    HammerMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("HammerMesh"));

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

// Strong攻撃：岩を5個生成
void AHeavyMinion::SpawnHeavyRocks()
{
    // 新しい強攻撃なので命中フラグをリセット
    bStrongAttackHitPlayer = false;

    if (!HeavyRockClass || !GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("HeavyRockClass is not set!"));
        return;
    }


    TWeakObjectPtr<AHeavyMinion> WeakThis(this);

    for (int32 i = 0; i < StrongRockCount; i++)
    {
        float Delay = i * StrongRockInterval;

        FTimerHandle TimerHandle;

        GetWorld()->GetTimerManager().SetTimer(
            TimerHandle,
            [WeakThis, i]()
            {
                if (!WeakThis.IsValid()) return;

                AHeavyMinion* Minion = WeakThis.Get();

                if (!Minion->HeavyRockClass) return;

                // 敵の正面方向を取得
                FVector Direction = Minion->GetActorForwardVector();

                // 1個目は300、2個目は520、3個目は740...
                float Distance = 300.0f + (i * 220.0f);

                // 正面方向に一直線に配置
                FVector SpawnLocation =
                    Minion->GetActorLocation() + Direction * Distance;

                // 地面より下から出現させる
                SpawnLocation.Z -=
                    Minion->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();

                FRotator SpawnRotation = Direction.Rotation();

                FActorSpawnParameters SpawnParams;
                SpawnParams.Owner = Minion;
                SpawnParams.Instigator = Minion;

                Minion->GetWorld()->SpawnActor<AHeavyRockActor>(
                    Minion->HeavyRockClass,
                    SpawnLocation,
                    SpawnRotation,
                    SpawnParams
                );
            },
            Delay,
            false
        );
    }

}

bool AHeavyMinion::TryRegisterStrongAttackHit()
{
    if (bStrongAttackHitPlayer)
    {
        return false;
    }

    bStrongAttackHitPlayer = true;
    return true;
}