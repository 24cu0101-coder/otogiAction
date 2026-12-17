//担当：飯島
//戦闘エリアの侵入検知・門の管理

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BattleAreaTrigger.generated.h"

//前方宣言
class UBoxComponent;
class ALockGateGimmick;

// 戦闘エリアの状態
UENUM(BlueprintType)
enum class EBattleAreaState : uint8
{
	Waiting,        // 侵入待ち
	ClosingGates,   // 門の閉鎖待ち
	InBattle,       // 戦闘中
	Cleared         // 戦闘終了
};

// プレイヤー侵入通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBattleAreaEntered);

// 戦闘開始通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBattleAreaStarted);

// 戦闘終了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBattleAreaCleared);

UCLASS()
class OTOGIACTION_API ABattleAreaTrigger : public AActor
{
	GENERATED_BODY()
	
public:

    // コンストラクタ
    ABattleAreaTrigger();

    // 戦闘開始
    UFUNCTION(BlueprintCallable, Category = "BattleArea")
    void StartBattle();

    // 戦闘終了
    UFUNCTION(BlueprintCallable, Category = "BattleArea")
    void FinishBattle();

    // 戦闘エリアのリセット
    UFUNCTION(BlueprintCallable, Category = "BattleArea")
    void ResetBattleArea();

    // プレイヤー侵入通知
    UPROPERTY(BlueprintAssignable, Category = "BattleArea|Event")
    FOnBattleAreaEntered OnBattleAreaEntered;

    // 戦闘開始通知
    UPROPERTY(BlueprintAssignable, Category = "BattleArea|Event")
    FOnBattleAreaStarted OnBattleAreaStarted;

    // 戦闘終了通知
    UPROPERTY(BlueprintAssignable, Category = "BattleArea|Event")
    FOnBattleAreaCleared OnBattleAreaCleared;

protected:

    virtual void BeginPlay() override;

    // プレイヤー侵入検知
    UFUNCTION()
    void OnTriggerBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    // 門の閉鎖完了通知を受け取る
    UFUNCTION()
    void OnGateClosed();

    // 全ての門が閉まっているか
    bool AreAllGatesClosed() const;

    // 戦闘開始可能か確認
    void CheckBattleStart();

    // 門のデリゲート登録
    void BindGateDelegates();

protected:

    // 侵入検知範囲
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Component")
    TObjectPtr<UBoxComponent> TriggerBox;

    // 入口側の門
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly,Category = "BattleArea|Gate")
    TArray<TObjectPtr<ALockGateGimmick>> EntranceGates;

    // 出口側の門
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly,Category = "BattleArea|Gate")
    TArray<TObjectPtr<ALockGateGimmick>> ExitGates;

    // 戦闘終了後に入口も開けるか
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "BattleArea|Setting")
    bool bOpenEntranceOnClear = false;

    // 現在の戦闘エリアの状態
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly,Category = "BattleArea|State")
    EBattleAreaState CurrentState = EBattleAreaState::Waiting;

};
