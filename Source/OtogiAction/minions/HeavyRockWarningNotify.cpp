#include "HeavyRockWarningNotify.h"

#include "OtogiAction/minions/HeavyMinion.h"

void UHeavyRockWarningNotify::Notify(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    const FAnimNotifyEventReference& EventReference)
{
    Super::Notify(MeshComp, Animation, EventReference);

    if (!MeshComp)
    {
        return;
    }

    AHeavyMinion* HeavyMinion =Cast<AHeavyMinion>(MeshComp->GetOwner());

    if (!HeavyMinion)
    {
        return;
    }

    //5個の岩の出現位置に予兆を表示
    HeavyMinion->ShowHeavyRockWarnings();
}