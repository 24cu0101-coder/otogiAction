//担当：飯島
//ステージゲート共通基底クラス

#pragma once

#include "CoreMinimal.h"
#include "../../Base/StageGimmickBase.h"
#include "StageGateBase.generated.h"

// 前方宣言
class USceneComponent;
class UBoxComponent;

// ゲートの状態
UENUM(BlueprintType)
enum class EStageGateState : uint8
{
    Opened,     // 開放済み
    Opening,    // 開放中
    Closing,    // 閉鎖中
    Closed      // 閉鎖済み
};

// ゲート閉鎖完了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStageGateClosed);

// ゲート開放完了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStageGateOpened);

UCLASS(Abstract)
class OTOGIACTION_API AStageGateBase : public AStageGimmickBase
{
	GENERATED_BODY()

public:

    // コンストラクタ
    AStageGateBase();

    // ゲートを開ける
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void OpenGate();

    // ゲートを閉める
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void CloseGate();

    // 完全に閉まっているか
    UFUNCTION(BlueprintPure, Category = "Gate")
    bool IsGateClosed() const
    {
        return CurrentState == EStageGateState::Closed;
    }

    // 完全に開いているか
    UFUNCTION(BlueprintPure, Category = "Gate")
    bool IsGateOpened() const
    {
        return CurrentState == EStageGateState::Opened;
    }

    // 現在の状態を取得
    UFUNCTION(BlueprintPure, Category = "Gate")
    EStageGateState GetGateState() const
    {
        return CurrentState;
    }

    // 閉鎖完了通知
    UPROPERTY(BlueprintAssignable, Category = "Gate|Event")
    FOnStageGateClosed OnGateClosed;

    // 開放完了通知
    UPROPERTY(BlueprintAssignable, Category = "Gate|Event")
    FOnStageGateOpened OnGateOpened;

protected:

    virtual void BeginPlay() override;

    // エディター上での設定反映
    virtual void OnConstruction(const FTransform& Transform) override;

    // ギミック基底クラスとの連携
    virtual void OnActivate() override;
    virtual void OnDeactivate() override;
    virtual void OnReset() override;

    // 開放開始処理（継承先で実装）
    virtual void OnOpeningStart();

    // 閉鎖開始処理（継承先で実装）
    virtual void OnClosingStart();

    // ゲート固有の初期状態設定
    virtual void OnGateReset(bool bClosed);

    // 開放完了
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void FinishOpening();

    // 閉鎖完了
    UFUNCTION(BlueprintCallable, Category = "Gate")
    void FinishClosing();

    // 通行制限の切り替え
    void SetGateBlocking(bool bBlocked);

    // 初期状態の適用
    void ApplyInitialState();

protected:

    // ルートコンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Component")
    TObjectPtr<USceneComponent> SceneRoot;

    // 通行制限用コリジョン
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Component")
    TObjectPtr<UBoxComponent> BlockingBox;

    // 初期状態で閉鎖するか
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gate|Setting")
    bool bStartClosed = false;

    // 共通の通行制限Boxを使用するか
    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Gate|Setting")
    bool bUseBlockingBox = true;

private:

    // 現在のゲート状態
    UPROPERTY(VisibleInstanceOnly, Category = "Gate|State")
    EStageGateState CurrentState = EStageGateState::Opened;
	
};
