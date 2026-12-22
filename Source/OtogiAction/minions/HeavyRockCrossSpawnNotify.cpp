#include "HeavyRockCrossSpawnNotify.h"

#include "OtogiAction/minions/HeavyMinion.h"

void UHeavyRockCrossSpawnNotify::Notify(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    const FAnimNotifyEventReference& EventReference)
{
    Super::Notify(MeshComp, Animation, EventReference);

    if (!MeshComp)
    {
        return;
    }

    AHeavyMinion* Minion =
        Cast<AHeavyMinion>(MeshComp->GetOwner());

    if (!Minion)
    {
        return;
    }

    // 十字状に岩を生成
    Minion->SpawnCrossHeavyRocks();
}