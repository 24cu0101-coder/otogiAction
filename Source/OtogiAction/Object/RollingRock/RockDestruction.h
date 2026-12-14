//担当：飯島
//岩の破壊演出処理

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RockDestruction.generated.h"

// 前方宣言
class UGeometryCollectionComponent;
class UFieldSystemComponent;

UCLASS()
class OTOGIACTION_API ARockDestruction : public AActor
{
	GENERATED_BODY()
	
public:

    // コンストラクタ
    ARockDestruction();

protected:

    virtual void BeginPlay() override;

    // 岩の破壊処理
    void BreakRock();

    // 破壊演出用BPイベント
    UFUNCTION(BlueprintImplementableEvent, Category = "Rock|Effect")
    void OnRockDestroyed();

protected:

    // 破壊用メッシュ
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UGeometryCollectionComponent>GeometryCollection;

    // 破壊用Field
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UFieldSystemComponent> FieldSystem;

    // 破壊する範囲
    UPROPERTY(EditAnywhere, Category = "Rock|Destruction")
    float BreakRadius = 300.0f;

    // 破壊する強さ
    UPROPERTY(EditAnywhere, Category = "Rock|Destruction")
    float BreakStrength = 500000.0f;

    // 破片を飛ばす強さ
    UPROPERTY(EditAnywhere, Category = "Rock|Destruction")
    float ExplosionPower = 500.0f;

    // 破片が消えるまでの時間
    UPROPERTY(EditAnywhere, Category = "Rock|Destruction")
    float DestroyDelay = 5.0f;

private:

    FTimerHandle BreakTimerHandle;
};
