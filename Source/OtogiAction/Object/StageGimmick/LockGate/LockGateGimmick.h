//担当：飯島
//閉じ込めの門ギミック

#pragma once

#include "CoreMinimal.h"
#include "../Gate/Base/StageGateBase.h"
#include "LockGateGimmick.generated.h"

// 前方宣言
class UStaticMeshComponent;

UCLASS()
class OTOGIACTION_API ALockGateGimmick : public AStageGateBase
{
	GENERATED_BODY()

public:

    // コンストラクタ
    ALockGateGimmick();

    // 毎フレーム処理
    virtual void Tick(float DeltaTime) override;

protected:

    // 開放開始
    virtual void OnOpeningStart() override;

    // 閉鎖開始
    virtual void OnClosingStart() override;

    // 門の初期化
    virtual void OnGateReset(bool bClosed) override;

    // 門の移動開始
    void StartGateMove(bool bOpen);

    // 門の移動更新
    void UpdateGateMove(float DeltaTime);

    // 門の移動終了
    void FinishGateMove();

protected:

    // 門の枠
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UStaticMeshComponent> GateFrameMesh;

    // 開閉する門
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UStaticMeshComponent> GateMesh;

    // 開放時の相対座標
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Gate|Setting")
    FVector OpenLocation = FVector(0, 0, 400);

    // 閉鎖時の相対座標
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Gate|Setting")
    FVector CloseLocation = FVector::ZeroVector;

    // 開くのにかかる時間
    UPROPERTY(EditAnywhere, Category = "Gate|Setting",
        meta = (ClampMin = "0.01"))
    float OpenDuration = 2.0f;

    // 閉じるのにかかる時間
    UPROPERTY(EditAnywhere, Category = "Gate|Setting",
        meta = (ClampMin = "0.01"))
    float CloseDuration = 0.8f;

private:

    // 移動開始座標
    FVector MoveStartLocation = FVector::ZeroVector;

    // 移動終了座標
    FVector MoveTargetLocation = FVector::ZeroVector;

    // 移動経過時間
    float ElapsedTime = 0.0f;

    // 今回の移動にかかる時間
    float CurrentDuration = 0.0f;
};
