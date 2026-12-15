//担当：飯島
//振り子の丸太ギミック

#pragma once

#include "CoreMinimal.h"
#include "../Base/StageGimmickBase.h"
#include "PendulumLogGimmick.generated.h"

// 前方宣言
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class OTOGIACTION_API APendulumLogGimmick : public AStageGimmickBase
{
	GENERATED_BODY()

public:
    // コンストラクタ
    APendulumLogGimmick();

    // 毎フレーム処理
    virtual void Tick(float DeltaTime) override;

    // エディター上での設定反映
    virtual void OnConstruction(
        const FTransform& Transform) override;

protected:

    // ギミック発動
    virtual void OnActivate() override;

    // ギミック停止
    virtual void OnDeactivate() override;

    // ギミックリセット
    virtual void OnReset() override;

    // 振り子更新
    void UpdatePendulum(float DeltaTime);

    // 丸太の位置設定
    void UpdateLogPosition();

protected:

    // ルート
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USceneComponent> SceneRoot;

    // 振り子の中心点
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USceneComponent> PendulumPivot;

    // 縄のメッシュ
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UStaticMeshComponent> RopeMesh;

    // 丸太のメッシュ
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UStaticMeshComponent> LogMesh;

    // 中心点から丸太までの距離
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Setting",
        meta = (ClampMin = "1.0"))
    float ArmLength = 400.0f;

    // 振り子の最大角度
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Setting",
        meta = (ClampMin = "0.0", ClampMax = "180.0"))
    float MaxSwingAngle = 65.0f;

    // 1秒間の往復回数
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Setting",
        meta = (ClampMin = "0.0"))
    float SwingSpeed = 0.4f;

    // 開始時の位相（度数法）
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Setting",
        meta = (ClampMin = "0.0", ClampMax = "360.0"))
    float InitialPhase = 0.0f;

private:

    // 経過時間
    float ElapsedTime = 0.0f;
};
