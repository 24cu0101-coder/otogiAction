#include "yaguraActor.h"

#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AyaguraActor::AyaguraActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // ルート
    USceneComponent* Root =CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    SetRootComponent(Root);

    // 矢倉メッシュ
    TowerMesh =CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TowerMesh"));

    TowerMesh->SetupAttachment(Root);

    // ダメージ判定
    DamageCollision =CreateDefaultSubobject<UBoxComponent>(TEXT("DamageCollision"));

    DamageCollision->SetupAttachment(Root);

    // ダメージ判定の設定
    DamageCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    // オブジェクトタイプをWorldDynamicにする
    DamageCollision->SetCollisionObjectType(ECC_WorldDynamic);

    DamageCollision->SetCollisionResponseToAllChannels(ECR_Overlap);

    DamageCollision->SetGenerateOverlapEvents(true);
}

void AyaguraActor::BeginPlay()
{
    Super::BeginPlay();

    CurrentHP = MaxHP;
}

void AyaguraActor::TakeTowerDamage(float Damage)
{
    if (bIsDestroyed || Damage <= 0.0f)
    {
        return;
    }

    CurrentHP -= Damage;

    UE_LOG(LogTemp, Warning,
        TEXT("Tower HP: %f / %f"),
        CurrentHP, MaxHP);

    if (CurrentHP <= 0.0f)
    {
        CurrentHP = 0.0f;
        DestroyTower();
    }
}

void AyaguraActor::DestroyTower()
{
    if (bIsDestroyed)
    {
        return;
    }

    bIsDestroyed = true;

    UE_LOG(LogTemp, Warning, TEXT("Tower Destroyed!"));

    // 矢倉の当たり判定を消す
    TowerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    DamageCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // 矢倉を非表示にする
    TowerMesh->SetVisibility(false, true);

    // 5秒後にActorを削除
    SetLifeSpan(DestroyDelay);
}