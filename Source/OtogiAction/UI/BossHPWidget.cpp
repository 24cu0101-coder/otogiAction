#include "BossHPWidget.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "OtogiAction/Boss/Main/BossCharacter.h"

// Boss設定
void UBossHPWidget::SetBoss(ABossCharacter* InBoss)
{
    Boss = InBoss;
    UpdateHP();

    // 最初は非表示
    SetVisibility(ESlateVisibility::Collapsed);
}

// 毎フレーム更新
void UBossHPWidget::NativeTick(
    const FGeometry& MyGeometry,
    float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    UpdateHP();
}

// HP更新
void UBossHPWidget::UpdateHP()
{
    if (!Boss || !BossHPBar)
    {
        return;
    }

    const float MaxHP = Boss->GetMaxHP();

    if (MaxHP <= 0.0f)
    {
        return;
    }

    const float Percent = Boss->GetCurrentHP() / MaxHP;

    BossHPBar->SetPercent(
        FMath::Clamp(Percent, 0.0f, 1.0f)
    );
}
// 表示範囲判定
/*void UBossHPWidget::UpdateVisibility()
{
    if (!Boss)
    {
        SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    if (Boss->IsActorBeingDestroyed())
    {
        SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    APawn* PlayerPawn =
        UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    if (!PlayerPawn)
    {
        SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    // BossとPlayerの距離
    const float DistanceSquared = FVector::DistSquared(
        Boss->GetActorLocation(),
        PlayerPawn->GetActorLocation()
    );

    const float VisibleDistanceSquared =
        FMath::Square(VisibleDistance);

    // 距離によって表示・非表示を切り替える
    const bool bShouldShow =
        DistanceSquared <= VisibleDistanceSquared;

    SetVisibility(
        bShouldShow
        ? ESlateVisibility::Visible
        : ESlateVisibility::Collapsed
    );
}*/