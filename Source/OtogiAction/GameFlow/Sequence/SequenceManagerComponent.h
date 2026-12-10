// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SequenceManagerComponent.generated.h"

//前方宣言
class ALevelSequenceActor;
class ULevelSequencePlayer;
class APlayerController;
class APawn;

// シーケンスの設定情報
USTRUCT(BlueprintType)
struct FLevelSequenceData
{
    GENERATED_BODY()

    // シーケンスの識別名
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName SequenceID = NAME_None;

    // 再生するシーケンス
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<ALevelSequenceActor> SequenceActor = nullptr;

    // スキップ可能か
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bCanSkip = true;

    // 一度だけ再生するか
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bPlayOnce = true;

    // シーケンス再生中にプレイヤー操作を禁止するか
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bDisablePlayerInput = true;

    // 終了時にプレイヤーカメラへ戻すか
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bRestorePlayerCamera = true;

    // プレイヤーカメラへの遷移時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite,meta = (ClampMin = "0.0"))
    float CameraBlendTime = 0.0f;
};

// シーケンス終了通知
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLevelSequenceFinished,FName, SequenceID,bool, bSkipped);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API USequenceManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USequenceManagerComponent();

    // 指定されたシーケンスを再生する
    UFUNCTION(BlueprintCallable, Category = "Sequence")
    bool PlaySequence(FName SequenceID);

    // シーケンスが再生中か
    UFUNCTION(BlueprintPure, Category = "Sequence")
    bool IsSequencePlaying() const;

    // 指定されたシーケンスが再生済みか
    UFUNCTION(BlueprintPure, Category = "Sequence")
    bool HasPlayedSequence(FName SequenceID) const;

    // 現在のシーケンスをスキップする
    UFUNCTION(BlueprintCallable, Category = "Sequence")
    void SkipSequence();

    // シーケンス終了通知
    UPROPERTY(BlueprintAssignable, Category = "Sequence")
    FOnLevelSequenceFinished OnSequenceFinished;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

    // 登録されているシーケンス一覧
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sequence")
    TArray<FLevelSequenceData> SequenceList;

    // 現在使用しているシーケンスプレイヤー
    UPROPERTY()
    TObjectPtr<ULevelSequencePlayer> CurrentSequencePlayer = nullptr;

    // 現在再生しているシーケンスのID
    FName CurrentSequenceID = NAME_None;

    // 再生済みシーケンスのID一覧
    UPROPERTY()
    TSet<FName> PlayedSequences;

    // IDからシーケンス情報を検索する
    const FLevelSequenceData* FindSequenceData(FName SequenceID) const;

    // シーケンスが自然終了したときに呼ばれる
    UFUNCTION()
    void HandleSequenceFinished();

    // 共通終了処理
    void FinishSequence(bool bSkipped);

    // スキップ処理中か
    bool bIsSkipping = false;

    // プレイヤー操作の禁止
    void DisablePlayerControl();

    // プレイヤー操作の復帰
    void EnablePlayerControl();

    // プレイヤーカメラへの復帰
    void RestorePlayerCamera(float BlendTime);

    // 操作を禁止したプレイヤー
    UPROPERTY()
    TObjectPtr<APawn> LockedPlayerPawn = nullptr;

    // 操作を禁止したコントローラー
    UPROPERTY()
    TObjectPtr<APlayerController> LockedPlayerController = nullptr;
		
};
