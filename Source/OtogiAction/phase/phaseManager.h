//担当：飯島
//戦闘エリア・フェーズ進行管理

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "Sound/SoundBase.h"
#include "phaseManager.generated.h"

class UBoxComponent;
class AMinionsCharacter;
class AStageGateBase;


// =====================================
// 敵スポーン設定
// =====================================

USTRUCT(BlueprintType)
struct FPhaseMinionSpawnData
{
	GENERATED_BODY()

	// 敵の種類
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Minion")
	TSubclassOf<ACharacter> MinionClass;

	// スポーン数
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Minion")
	int32 SpawnCount = 1;

	// スポーン位置
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Minion")
	TArray<FTransform> SpawnTransforms;
};

// =====================================
// フェーズ
// =====================================
UENUM(BlueprintType)
enum class EBossPhase : uint8
{
	Phase1,
	Phase2,
	Phase3,
	BossPhase1,
	BossPhase2,
	Clear
};

// =====================================
// 戦闘エリアの状態
// =====================================
UENUM(BlueprintType)
enum class EPhaseBattleState : uint8
{
	Waiting,        // 侵入待ち
	ClosingGates,   // ゲート閉鎖中
	InBattle,       // 戦闘中
	Cleared,        // 戦闘終了
	Resetting       // リセット中
};

// 戦闘開始通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPhaseBattleStarted);

// 戦闘終了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPhaseBattleCleared);

UCLASS()
class OTOGIACTION_API AphaseManager : public AActor
{
	GENERATED_BODY()

public:

    // コンストラクタ
    AphaseManager();

    // 毎フレーム処理
    virtual void Tick(float DeltaTime) override;

protected:

    virtual void BeginPlay() override;

public:

    // =====================================
    // 戦闘エリア管理
    // =====================================

    // 戦闘開始
    UFUNCTION(BlueprintCallable, Category = "Phase")
    void StartBattle();

    // 戦闘終了
    UFUNCTION(BlueprintCallable, Category = "Phase")
    void FinishBattle();

    // 戦闘中か確認
    UFUNCTION(BlueprintPure, Category = "Phase")
    bool IsInBattle() const
    {
        return CurrentBattleState ==
            EPhaseBattleState::InBattle;
    }

    // 現在の戦闘状態取得
    UFUNCTION(BlueprintPure, Category = "Phase")
    EPhaseBattleState GetBattleState() const
    {
        return CurrentBattleState;
    }

    // 戦闘開始通知
    UPROPERTY(BlueprintAssignable, Category = "Phase|Event")
    FOnPhaseBattleStarted OnPhaseBattleStarted;

    // 戦闘終了通知
    UPROPERTY(BlueprintAssignable, Category = "Phase|Event")
    FOnPhaseBattleCleared OnPhaseBattleCleared;

    // =====================================
    // 戦闘エリア設定
    // =====================================

    // 敵を管理する範囲
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Battle Area")
    TObjectPtr<UBoxComponent> AreaBox;

protected:

    // プレイヤー侵入検知
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Battle Area")
    TObjectPtr<UBoxComponent> EntranceTrigger;

    // 入口ゲート
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly,
        Category = "Phase|Gate")
    TArray<TObjectPtr<AStageGateBase>> EntranceGates;

    // 出口ゲート
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly,
        Category = "Phase|Gate")
    TArray<TObjectPtr<AStageGateBase>> ExitGates;

    // 戦闘終了後に入口も開くか
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Phase|Gate")
    bool bOpenEntranceOnClear = false;

    // 侵入検知を使用するか
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Phase|Setting")
    bool bUseEntranceTrigger = false;

    // 最終フェーズ
    UPROPERTY(EditAnywhere, BlueprintReadWrite,
        Category = "Phase|Setting")
    EBossPhase FinalBattlePhase = EBossPhase::Phase1;

    // 現在の戦闘状態
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly,
        Category = "Phase|State")
    EPhaseBattleState CurrentBattleState =
        EPhaseBattleState::Waiting;

    // プレイヤー侵入検知
    UFUNCTION()
    void OnEntranceOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    // ゲート閉鎖完了通知
    UFUNCTION()
    void OnGateClosed();

    // ゲート登録内容の確認
    bool ValidateGates() const;

    // ゲートのデリゲート登録
    void BindGateDelegates();

    // 全ゲート閉鎖確認
    bool AreAllGatesClosed() const;

    // 戦闘開始条件の確認
    void CheckBattleStart();

    // 実際の戦闘開始処理
    void BeginPhaseBattle();

    // 最終フェーズ判定
    bool TryFinishBattle(EBossPhase ClearedPhase);

public:

    // =====================================
    // フェーズ
    // =====================================

    UPROPERTY(EditAnywhere, BlueprintReadOnly,
        Category = "Boss Phase")
    EBossPhase CurrentPhase = EBossPhase::Phase1;

    // 現在のフェーズ取得
    EBossPhase GetCurrentPhase() const
    {
        return CurrentPhase;
    }

    // =====================================
    // リスポーン
    // =====================================

    FTransform GetRespawnTransform() const;

    UFUNCTION(BlueprintCallable)
    void SetRespawning(bool bRespawning);

    void RespawnCurrentPhaseMinions();

    // =====================================
    // Phase1
    // =====================================

    UPROPERTY()
    TArray<ACharacter*> Phase1Minions;

    void FindPhase1Minions();

    void CheckPhase1Clear();

    // =====================================
    // Phase2
    // =====================================

    UPROPERTY(EditAnywhere, BlueprintReadOnly,
        Category = "Boss Phase|Phase2")
    TArray<FPhaseMinionSpawnData> Phase2MinionGroups;

    UPROPERTY()
    TArray<ACharacter*> Phase2Minions;

    void CheckPhase2Clear();

    void SpawnPhase2Minions();

    // =====================================
    // Phase3
    // =====================================

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Phase3")
    TArray<FPhaseMinionSpawnData> Phase3MinionGroups;

    UPROPERTY()
    TArray<ACharacter*> Phase3Minions;

    void CheckPhase3Clear();

    void SpawnPhase3Minions();

    // =====================================
    // Boss Phase1
    // =====================================

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Boss")
    TSubclassOf<AActor> BossClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Boss")
    FTransform BossSpawnTransform;

    UPROPERTY()
    AActor* BossActor = nullptr;

    void SpawnBossPhase1();

    void CheckBossPhase1Clear();

    // =====================================
    // フェーズ移行
    // =====================================

    void StartPhase2();

    void StartPhase3();

    void StartBossPhase1();

    // =====================================
    // リスポーン位置
    // =====================================

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Respawn")
    FTransform Phase1RespawnTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Respawn")
    FTransform Phase2RespawnTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Respawn")
    FTransform Phase3RespawnTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Boss Phase|Respawn")
    FTransform BossPhase1RespawnTransform;

    // =====================================
    // フェーズBGM・SE
    // =====================================

    UPROPERTY(EditAnywhere, Category = "Phase Sound")
    TObjectPtr<USoundBase> NormalPhaseBGM;

    UPROPERTY(EditAnywhere, Category = "Phase Sound")
    TObjectPtr<USoundBase> BossPhase1BGM;

    UPROPERTY(EditAnywhere, Category = "Phase Sound")
    TObjectPtr<USoundBase> BossDefeatSE;

    void PlayPhaseBGM(USoundBase* Sound);

private:

    // リスポーン中フラグ
    bool bIsRespawning = false;

    // Phase1の敵が存在するか
    bool bHasPhase1Minions = false;

    // Phase2の敵が存在するか
    bool bHasPhase2Minions = false;

    // Phase3の敵が存在するか
    bool bHasPhase3Minions = false;

    // ボスのスポーン成功フラグ
    bool bBossSpawnSucceeded = false;

    // 金太郎スキル有効状態
    bool bKintaroSkillActive = false;

    // 雑魚敵の共通スポーン処理
    void SpawnMinionGroups(const TArray<FPhaseMinionSpawnData>& Groups,
        TArray<ACharacter*>& OutMinions);

    // 敵の全滅確認
    bool AreAllMinionsDead(const TArray<ACharacter*>& Minions) const;

public:

    // 金太郎スキル状態設定
    void SetKintaroSkillActive(bool bActive);

    // 敵に金太郎スキル状態を反映
    void ApplyKintaroSkillToMinion(ACharacter* Minion);

protected:

    FTimerHandle KintaroSkillTimerHandle;

    // 金太郎スキル終了
    void EndKintaroSkill();

};