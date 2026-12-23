
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHPWidget.generated.h"

class UProgressBar;

UCLASS()
class OTOGIACTION_API UPlayerHPWidget : public UUserWidget
{
    GENERATED_BODY()

public:

    virtual void NativeConstruct() override;

    virtual void NativeTick(
        const FGeometry& MyGeometry,
        float InDeltaTime
    ) override;

    UFUNCTION(BlueprintCallable)
    void SetHPPercent(float Percent);

protected:

    // 通常のHPバー
    UPROPERTY(meta = (BindWidget))
    UProgressBar* HPBar;

    // ダメージ表示用の赤いバー
    UPROPERTY(meta = (BindWidget))
    UProgressBar* DamageHPBar;

    // 現在のHP
    float TargetHPPercent = 1.0f;

    // 赤いバーの表示HP
    float DamageHPPercent = 1.0f;

    // 赤いバーの減少速度
    UPROPERTY(EditAnywhere, Category = "HP")
    float HPDecreaseSpeed = 0.3f;
};
