
#include "PlayerHPWidget.h"
#include "Components/ProgressBar.h"

void UPlayerHPWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (HPBar)
    {
        HPBar->SetPercent(DisplayHPPercent);
        UpdateHPBarColor();
    }
}

void UPlayerHPWidget::NativeTick(
    const FGeometry& MyGeometry,
    float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!HPBar)
    {
        return;
    }

    // 表示HPを目標HPに向かって徐々に近づける
    DisplayHPPercent = FMath::FInterpTo(
        DisplayHPPercent,
        TargetHPPercent,
        InDeltaTime,
        HPDecreaseSpeed
    );

    HPBar->SetPercent(DisplayHPPercent);

    // HP割合に応じて色を変更
    UpdateHPBarColor();
}

void UPlayerHPWidget::SetHPPercent(float Percent)
{
    TargetHPPercent = FMath::Clamp(Percent, 0.0f, 1.0f);
}

void UPlayerHPWidget::UpdateHPBarColor()
{
    if (!HPBar)
    {
        return;
    }

    FLinearColor HPColor;

    if (DisplayHPPercent <= 0.2f)
    {
        // 20%以下：赤
        HPColor = FLinearColor::Red;
    }
    else if (DisplayHPPercent <= 0.5f)
    {
        // 50%以下：黄色
        HPColor = FLinearColor::Yellow;
    }
    else
    {
        // 50%より上：緑
        HPColor = FLinearColor::Green;
    }

    HPBar->SetFillColorAndOpacity(HPColor);
}
