#include "HeavyMinion.h"

#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "OtogiAction/minions/新しいフォルダー/HeavyRockActor.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialInterface.h"
#include "Kismet/GameplayStatics.h"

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

// 岩の出現位置に攻撃予兆を表示
void AHeavyMinion::ShowHeavyRockWarnings()
{
    if (!GetWorld() || !HeavyRockWarningMaterial)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("[HeavyMinion] Warning Material is not set!"));
        return;
    }

    //前回の予兆が残っていたら削除
    ClearHeavyRockWarnings();

    //敵の正面方向
    FVector Direction = GetActorForwardVector();

    for (int32 i = 0; i < StrongRockCount; i++)
    {
        //岩と同じ距離計算
        float Distance = 300.0f + (i * 220.0f);

        //岩と同じXY位置
        FVector WarningLocation = GetActorLocation() + Direction * Distance;

        //地面の高さに合わせる
        WarningLocation.Z -=GetCapsuleComponent()->GetScaledCapsuleHalfHeight();

        WarningLocation.Z += HeavyRockWarningGroundOffset;

        //地面に向けてデカールを配置
        FRotator WarningRotation(-90.0f, 0.0f, 0.0f);

        UDecalComponent* Warning =UGameplayStatics::SpawnDecalAtLocation( GetWorld(),HeavyRockWarningMaterial,HeavyRockWarningDecalSize,WarningLocation, WarningRotation,0.0f );

        if (Warning)
        {
            HeavyRockWarningDecals.Add(Warning);
        }

        // 3秒後に攻撃予兆を削除
        GetWorld()->GetTimerManager().SetTimer(
            HeavyRockWarningTimerHandle,
            this,
            &AHeavyMinion::ClearHeavyRockWarnings,
            3.0f,
            false
        );
    }
}


// 攻撃予兆をすべて削除
void AHeavyMinion::ClearHeavyRockWarnings()
{
    // タイマーを解除
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(HeavyRockWarningTimerHandle);
    }

    // 予兆を削除
    for (TObjectPtr<UDecalComponent>& Warning : HeavyRockWarningDecals)
    {
        if (Warning)
        {
            Warning->DestroyComponent();
        }
    }

    HeavyRockWarningDecals.Empty();
}
//Strong攻撃：岩を5個生成
void AHeavyMinion::SpawnHeavyRocks()
{
    //新しい強攻撃なので命中フラグをリセット
    bStrongAttackHitPlayer = false;
    //岩が出現するので予兆を消す
    ClearHeavyRockWarnings();

    if (!HeavyRockClass || !GetWorld())
    {
        return;
    }


    TWeakObjectPtr<AHeavyMinion> WeakThis(this);

    for (int32 i = 0; i < StrongRockCount; i++)
    {
        float Delay = i * StrongRockInterval;

        FTimerHandle TimerHandle;

        GetWorld()->GetTimerManager().SetTimer(TimerHandle, [WeakThis, i]()
            {
                if (!WeakThis.IsValid()) return;

                AHeavyMinion* Minion = WeakThis.Get();

                if (!Minion->HeavyRockClass) return;

                //敵の正面方向を取得
                FVector Direction = Minion->GetActorForwardVector();

                //1個目は300、2個目は520、3個目は740...
                float Distance = 300.0f + (i * 220.0f);

                //正面方向に一直線に配置
                FVector SpawnLocation = Minion->GetActorLocation() + Direction * Distance;

                //地面より下から出現させる
                SpawnLocation.Z -= Minion->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();

                FRotator SpawnRotation = Direction.Rotation();

                FActorSpawnParameters SpawnParams;
                SpawnParams.Owner = Minion;
                SpawnParams.Instigator = Minion;

                Minion->GetWorld()->SpawnActor<AHeavyRockActor>(Minion->HeavyRockClass, SpawnLocation, SpawnRotation, SpawnParams);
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