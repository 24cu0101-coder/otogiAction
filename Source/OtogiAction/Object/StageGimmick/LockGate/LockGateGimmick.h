//担当：飯島
//閉じ込めの門ギミック

#pragma once

#include "CoreMinimal.h"
#include "../Base/StageGimmickBase.h"
#include "LockGateGimmick.generated.h"

// 前方宣言
class USceneComponent;
class UStaticMeshComponent;


// 門の状態
UENUM(BlueprintType)
enum class ELockGateState : uint8
{
    Opened,     // 開放中
    Opening,    // 開いている途中
    Closing,    // 閉じている途中
    Closed      // 閉鎖中
};

// 門の開閉完了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGateClosed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGateOpened);

UCLASS()
class OTOGIACTION_API ALockGateGimmick : public AStageGimmickBase
{
	GENERATED_BODY()

public:

    // コンストラクタ
    ALockGateGimmick();

    // 毎フレーム処理
    virtual void Tick(float DeltaTime) override;

    // エディター上で設定を反映
    virtual void OnConstruction(const FTransform& Transform) override;

    // 門を開ける
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void OpenGate();

    // 門を閉める
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void CloseGate();

    // 門が完全に閉まっているか
    UFUNCTION(BlueprintPure, Category = "Gate")
    bool IsGateClosed() const
    {
        return CurrentState == ELockGateState::Closed;
    }

    // 門の閉鎖完了通知
    UPROPERTY(BlueprintAssignable, Category = "Gate|Event")
    FOnGateClosed OnGateClosed;

    // 門の開放完了通知
    UPROPERTY(BlueprintAssignable, Category = "Gate|Event")
    FOnGateOpened OnGateOpened;

protected:

    virtual void OnActivate() override;

    virtual void OnDeactivate() override;

    virtual void OnReset() override;

    // 門の移動開始
    void StartGateMove(bool bOpen);

    // 門の移動更新
    void UpdateGateMove(float DeltaTime);

    // 開閉完了処理
    void FinishGateMove();

protected:

    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USceneComponent> SceneRoot;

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

    // 初期状態で閉じておくか
    UPROPERTY(EditAnywhere, Category = "Gate|Setting")
    bool bStartClosed = false;

    // 現在の門の状態
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly,
        Category = "Gate|State")
    ELockGateState CurrentState = ELockGateState::Opened;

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
