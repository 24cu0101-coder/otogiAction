
#include "SkillCircle.h"
#include "Components/CanvasPanel.h"
#include "Components/Image.h"

void USkillCircle::NativeConstruct()
{
    Super::NativeConstruct();

    // 初期状態は全アイコンを暗くする
    UpdateSkillCircle(-1);
}

void USkillCircle::UpdateSkillCircle(int32 CurrentIndex)
{
    // 選択中と非選択中の表示設定
    const FVector2D SelectedScale(1.0f, 1.0f);
    const FVector2D NormalScale(0.7f, 0.7f);

    const float SelectedOpacity = 1.0f;
    const float NormalOpacity = 0.35f;

    if (Skill_Kintaro)
    {
        Skill_Kintaro->SetRenderScale(CurrentIndex == 0 ? SelectedScale : NormalScale);

        Skill_Kintaro->SetRenderOpacity(CurrentIndex == 0 ? SelectedOpacity : NormalOpacity);
    }

    if (Skill_Kaguya)
    {
        Skill_Kaguya->SetRenderScale(CurrentIndex == 1 ? SelectedScale : NormalScale );

        Skill_Kaguya->SetRenderOpacity(CurrentIndex == 1 ? SelectedOpacity : NormalOpacity );
    }

    if (Skill_Urasima)
    {
        Skill_Urasima->SetRenderScale(CurrentIndex == 2 ? SelectedScale : NormalScale);

        Skill_Urasima->SetRenderOpacity(CurrentIndex == 2 ? SelectedOpacity : NormalOpacity );
    }
}
