//担当：飯島
//岩ステージギミック処理

#pragma once

#include "CoreMinimal.h"
#include "../StageGimmick/Base/StageGimmickBase.h"
#include "RollingRockGimmick.generated.h"

//前方宣言
class USplineComponent;
class USceneComponent;
class ARollingRock;

UCLASS()
class OTOGIACTION_API ARollingRockGimmick : public AStageGimmickBase
{
	GENERATED_BODY()
	
public:

    //コンストラクタ
    ARollingRockGimmick();

    // 岩を生成する
    UFUNCTION(BlueprintCallable, Category = "RollingRock")
    void SpawnRock();

protected:

    virtual void OnActivate() override;

    virtual void OnDeactivate() override;

    // ゲーム開始時
    virtual void BeginPlay() override;

    // Actor終了時
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // ギミックのリセット
    virtual void OnReset() override;

    // プールの初期化
    void InitializePool();

    // 使用可能な岩を取得
    ARollingRock* AcquireRock();

    // 全ての岩を非アクティブにする
    void ReleaseAllRocks();

protected:

    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USceneComponent> SceneRoot;

    // 岩の移動経路
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USplineComponent> RockSpline;

    // 生成する岩のクラス
    UPROPERTY(EditAnywhere, Category = "Rock|Setting")
    TSubclassOf<ARollingRock> RockClass;

    // 岩の移動速度
    UPROPERTY(EditAnywhere, Category = "Rock|Setting",meta = (ClampMin = "1.0"))
    float RollingSpeed = 1200.0f;

    // プールの生成数
    UPROPERTY(EditAnywhere, Category = "Rock|Pool",meta = (ClampMin = "1"))
    int32 PoolSize = 5;

    // 岩の発動間隔
    UPROPERTY(EditAnywhere, Category = "Rock|Spawn",meta = (ClampMin = "0.1"))
    float SpawnInterval = 3.0f;

    // 岩のサイズ倍率
    UPROPERTY(EditAnywhere, Category = "Rock|Setting",meta = (ClampMin = "0.1"))
    float RockScale = 1.0f;

private:
    // 岩のオブジェクトプール
    UPROPERTY()
    TArray<TObjectPtr<ARollingRock>> RockPool;

    // 岩の発動間隔を管理するタイマー
    FTimerHandle SpawnTimerHandle;
};
