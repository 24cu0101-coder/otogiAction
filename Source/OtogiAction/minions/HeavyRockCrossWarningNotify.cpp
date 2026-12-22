#include "HeavyRockCrossWarningNotify.h"

#include "OtogiAction/minions/HeavyMinion.h"

void UHeavyRockCrossWarningNotify::Notify(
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

    Minion->ShowCrossHeavyRockWarnings();
}