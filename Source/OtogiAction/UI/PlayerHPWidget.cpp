
#include "PlayerHPWidget.h"
#include "Components/ProgressBar.h"

void UPlayerHPWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (HPBar)
    {
        HPBar->SetPercent(TargetHPPercent);
        HPBar->SetFillColorAndOpacity(FLinearColor::Green);
    }

    if (DamageHPBar)
    {
        DamageHPBar->SetPercent(DamageHPPercent);
        DamageHPBar->SetFillColorAndOpacity(FLinearColor::Red);
    }
}

void UPlayerHPWidget::NativeTick(
    const FGeometry& MyGeometry,
    float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // 通常HPバーは一気に減らす
    if (HPBar)
    {
        HPBar->SetPercent(TargetHPPercent);

        // HP割合による色変更
        if (TargetHPPercent <= 0.2f)
        {
            HPBar->SetFillColorAndOpacity(FLinearColor::Red);
        }
        else if (TargetHPPercent <= 0.5f)
        {
            HPBar->SetFillColorAndOpacity(FLinearColor::Yellow);
        }
        else
        {
            HPBar->SetFillColorAndOpacity(FLinearColor::Green);
        }
    }

    // 赤いバーだけ徐々に減らす
    if (DamageHPBar)
    {
        DamageHPPercent = FMath::FInterpTo(
            DamageHPPercent,
            TargetHPPercent,
            InDeltaTime,
            HPDecreaseSpeed
        );

        DamageHPBar->SetPercent(DamageHPPercent);
    }
}

void UPlayerHPWidget::SetHPPercent(float Percent)
{
    Percent = FMath::Clamp(Percent, 0.0f, 1.0f);

    // HPが回復した場合
    if (Percent > TargetHPPercent)
    {
        DamageHPPercent = Percent;
    }

    // 現在HPを更新
    TargetHPPercent = Percent;
}
