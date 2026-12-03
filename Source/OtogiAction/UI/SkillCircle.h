
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "SkillCircle.generated.h"

class UCanvasPanel;
class UImage;

UCLASS()
class OTOGIACTION_API USkillCircle : public UUserWidget
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintCallable)
    void UpdateSkillCircle(int32 CurrentIndex);

protected:

    virtual void NativeConstruct() override;

    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Urasima;

    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Kaguya;

    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Kintaro;

    // 金太郎の強調アイコン
    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Kintaro_Selected;

    // かぐやの強調アイコン
    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Kaguya_Selected;

    // 浦島の強調アイコン
    UPROPERTY(meta = (BindWidget))
    UImage* Skill_Urasima_Selected;

    // 小さい状態のスカウター画像
    UPROPERTY(meta = (BindWidget))
    UImage* SmallScannerImage;

    // 拡大状態のスカウター画像
    UPROPERTY(meta = (BindWidget))
    UImage* LargeScannerImage;

    // スキルアイコン3つをまとめる親
    UPROPERTY(meta = (BindWidget))
    UCanvasPanel* SkillIconsRoot;

    // スカウター全体をまとめる親
    UPROPERTY(meta = (BindWidget))
    UCanvasPanel* ScannerRoot;

public:
    // スカウターを開閉する
    UFUNCTION(BlueprintCallable)
    void SetMenuOpen(bool bOpen);

    virtual void NativeTick(const FGeometry& MyGeometry,float DeltaTime) override;

private:
    bool bMenuOpen = false;

    float CurrentScale = 0.35f;
    float TargetScale = 0.35f;

    float CurrentIconOpacity = 0.0f;
    float TargetIconOpacity = 0.0f;

    // 強調画像のアニメーション用
    TArray<float> HighlightOpacities;
    TArray<float> HighlightScales;

    int32 HighlightTargetIndex = -1;
};
