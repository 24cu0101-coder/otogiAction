
#include "SkillCircle.h"
#include "Components/CanvasPanel.h"
#include "Components/Image.h"

void USkillCircle::NativeConstruct()
{
    Super::NativeConstruct();

    CurrentScale = 0.3f;
    TargetScale = 0.3f;

    CurrentIconOpacity = 0.0f;
    TargetIconOpacity = 0.0f;

    UpdateSkillCircle(-1);

    SetMenuOpen(false);

    HighlightOpacities.Init(0.0f, 3);
    HighlightScales.Init(0.85f, 3);

    HighlightTargetIndex = -1;
}


void USkillCircle::UpdateSkillCircle(int32 CurrentIndex)
{
    // 選択中のスキル番号を更新
    HighlightTargetIndex = CurrentIndex;

    // 通常アイコンのOpacity
    const float NormalOpacity = 0.3f;
    const float SelectedOpacity = 1.0f;

    // 金太郎
    if (Skill_Kintaro)
    {
        Skill_Kintaro->SetVisibility(ESlateVisibility::Visible);
        Skill_Kintaro->SetRenderOpacity(CurrentIndex == 0 ? SelectedOpacity : NormalOpacity);
    }

    // かぐや
    if (Skill_Kaguya)
    {
        Skill_Kaguya->SetVisibility(ESlateVisibility::Visible);
        Skill_Kaguya->SetRenderOpacity(CurrentIndex == 1 ? SelectedOpacity : NormalOpacity);
    }

    // 浦島
    if (Skill_Urasima)
    {
        Skill_Urasima->SetVisibility(ESlateVisibility::Visible);
        Skill_Urasima->SetRenderOpacity(CurrentIndex == 2 ? SelectedOpacity : NormalOpacity );
    }

    // 強調画像
    TArray<UImage*> HighlightImages =
    {
        Skill_Kintaro_Selected,
        Skill_Kaguya_Selected,
        Skill_Urasima_Selected
    };

    for (int32 i = 0; i < HighlightImages.Num(); i++)
    {
        if (!HighlightImages[i])
        {
            continue;
        }

        if (i == HighlightTargetIndex ||(HighlightOpacities.IsValidIndex(i) && HighlightOpacities[i] > 0.01f))
        {
            HighlightImages[i]->SetVisibility(ESlateVisibility::Visible);
        }
    }
}
void USkillCircle::SetMenuOpen(bool bIsOpen)
{
    TargetScale = bIsOpen ? 1.0f : 0.3f;
    TargetIconOpacity = bIsOpen ? 1.0f : 0.0f;

    if (LargeScannerImage)
    {
        LargeScannerImage->SetVisibility(bIsOpen ? ESlateVisibility::Visible : ESlateVisibility::Hidden );
    }

    if (SmallScannerImage)
    {
        SmallScannerImage->SetVisibility( bIsOpen ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
    }
}
void USkillCircle::NativeTick(const FGeometry& MyGeometry,float DeltaTime)
{
    Super::NativeTick(MyGeometry, DeltaTime);

    // スカウターの拡大・縮小
    CurrentScale = FMath::FInterpTo(CurrentScale,TargetScale,DeltaTime,8.0f);

    // スキルアイコン全体のOpacity
    CurrentIconOpacity = FMath::FInterpTo(CurrentIconOpacity,TargetIconOpacity, DeltaTime,10.0f);

    if (SkillIconsRoot)
    {
        SkillIconsRoot->SetRenderOpacity(CurrentIconOpacity);
    }

    if (LargeScannerImage)
    {
        LargeScannerImage->SetRenderScale(FVector2D(CurrentScale, CurrentScale));
    }

    // 強調画像のアニメーション
    TArray<UImage*> HighlightImages =
    {
        Skill_Kintaro_Selected,
        Skill_Kaguya_Selected,
        Skill_Urasima_Selected
    };

    for (int32 i = 0; i < HighlightImages.Num(); i++)
    {
        if (!HighlightImages[i])
        {
            continue;
        }

        // 選択中の画像だけ表示する
        float TargetOpacity =
            (i == HighlightTargetIndex) ? 1.0f : 0.0f;

        float TargetHighlightScale =
            (i == HighlightTargetIndex) ? 1.0f : 0.85f;

        // フェードイン・フェードアウト
        HighlightOpacities[i] = FMath::FInterpTo(HighlightOpacities[i], TargetOpacity, DeltaTime, 15.0f);

        // 少し小さい状態から拡大
        HighlightScales[i] = FMath::FInterpTo(HighlightScales[i], TargetHighlightScale, DeltaTime, 15.0f);

        HighlightImages[i]->SetRenderOpacity(HighlightOpacities[i]);

        HighlightImages[i]->SetRenderScale(FVector2D(HighlightScales[i], HighlightScales[i]));

        // 完全に消えたら非表示
        if (HighlightOpacities[i] < 0.01f &&i != HighlightTargetIndex)
        {
            HighlightImages[i]->SetVisibility( ESlateVisibility::Hidden);
        }
    }
}