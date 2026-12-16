//担当：飯島
//振り子の丸太ギミック

#pragma once

#include "CoreMinimal.h"
#include "../Base/StageGimmickBase.h"
#include "PendulumLogGimmick.generated.h"

// 前方宣言
class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UGimmickDamageComponent;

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

    // 縄の長さ・位置を更新
    void UpdateRopeTransform();

    // 丸太の攻撃判定
    void CheckDamageCollision(
        const FTransform& PreviousTransform,
        const FTransform& CurrentTransform);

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

    // 縄のメッシュの元の長さ
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Rope",
        meta = (ClampMin = "1.0"))
    float RopeMeshLength = 100.0f;

    // 縄の太さ
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Rope",
        meta = (ClampMin = "0.01"))
    float RopeThickness = 1.0f;

    // 丸太の攻撃判定範囲
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Component")
    TObjectPtr<UBoxComponent> DamageCollision;

    // ギミック共通ダメージコンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Component")
    TObjectPtr<UGimmickDamageComponent> DamageComponent;

    // 攻撃判定のデバッグ表示
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Pendulum|Debug")
    bool bShowDamageCollision = false;

    // 回転判定を分割する角度
    UPROPERTY(EditAnywhere, Category = "Pendulum|Damage",
        meta = (ClampMin = "1.0"))
    float MaxSweepAngle = 5.0f;

private:

    // 経過時間
    float ElapsedTime = 0.0f;
};
