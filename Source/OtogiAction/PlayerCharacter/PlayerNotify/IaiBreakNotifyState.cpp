#include "IaiBreakNotifyState.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTagContainer.h"
#include "Components/SkeletalMeshComponent.h"

void UIaiBreakNotifyState::NotifyBegin(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    float TotalDuration)
{
    Super::NotifyBegin(MeshComp, Animation, TotalDuration);

    if (!MeshComp)
    {
        UE_LOG(LogTemp, Warning, TEXT("IaiBreak: MeshComp is NULL"));
        return;
    }

    AActor* Owner = MeshComp->GetOwner();

    UAbilitySystemComponent* ASC =
        UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Owner);

    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("IaiBreak: ASC is NULL"));
        return;
    }

    const FGameplayTag Tag =
        FGameplayTag::RequestGameplayTag(FName("Iai.break"));

    ASC->AddLooseGameplayTag(Tag);

    UE_LOG(LogTemp, Warning,
        TEXT("IaiBreak NotifyBegin: Owner=%s / Tag=%s"),
        *Owner->GetName(),
        ASC->HasMatchingGameplayTag(Tag) ? TEXT("ON") : TEXT("OFF"));
}

void UIaiBreakNotifyState::NotifyEnd(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation)
{
    Super::NotifyEnd(MeshComp, Animation);

    if (!MeshComp)
    {
        return;
    }

    AActor* Owner = MeshComp->GetOwner();

    UAbilitySystemComponent* ASC =
        UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Owner);

    if (!ASC)
    {
        return;
    }

    const FGameplayTag Tag =
        FGameplayTag::RequestGameplayTag(FName("Iai.break"));

    ASC->RemoveLooseGameplayTag(Tag);

    UE_LOG(LogTemp, Warning, TEXT("IaiBreak NotifyEnd"));
}