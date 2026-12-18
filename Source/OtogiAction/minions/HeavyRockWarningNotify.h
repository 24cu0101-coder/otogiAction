#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "HeavyRockWarningNotify.generated.h"

UCLASS()
class OTOGIACTION_API UHeavyRockWarningNotify : public UAnimNotify
{
    GENERATED_BODY()

public:

    virtual void Notify(
        USkeletalMeshComponent* MeshComp,
        UAnimSequenceBase* Animation,
        const FAnimNotifyEventReference& EventReference
    ) override;
};