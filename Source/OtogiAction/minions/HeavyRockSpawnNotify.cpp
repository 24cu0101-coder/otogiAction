#include "HeavyRockSpawnNotify.h"

#include "OtogiAction/minions/HeavyMinion.h"

void UHeavyRockSpawnNotify::Notify(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    const FAnimNotifyEventReference& EventReference
)
{
    Super::Notify(MeshComp, Animation, EventReference);

    if (!MeshComp)
    {
        return;
    }

    // Notifyが呼ばれたキャラクターを取得
    AHeavyMinion* HeavyMinion =
        Cast<AHeavyMinion>(MeshComp->GetOwner());

    if (!HeavyMinion)
    {
        return;
    }

    // 岩を生成
    HeavyMinion->SpawnHeavyRocks();

    UE_LOG(LogTemp, Warning, TEXT("Heavy Rock Spawn Notify!"));
}