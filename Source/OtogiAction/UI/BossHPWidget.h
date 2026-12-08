#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BossHPWidget.generated.h"

class UProgressBar;
class ABossCharacter;

UCLASS()
class OTOGIACTION_API UBossHPWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeTick(
        const FGeometry& MyGeometry,
        float InDeltaTime
    ) override;

    // HPバー
    UPROPERTY(meta = (BindWidget))
    UProgressBar* BossHPBar;

    // Boss参照
    UPROPERTY()
    TObjectPtr<ABossCharacter> Boss;

    // HP更新
    void UpdateHP();

public:

    // Bossを設定
    void SetBoss(ABossCharacter* InBoss);

    // 表示距離（cm）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss UI")
    float VisibleDistance = 5000.0f;
};