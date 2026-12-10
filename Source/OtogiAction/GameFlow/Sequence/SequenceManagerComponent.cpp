// Fill out your copyright notice in the Description page of Project Settings.


#include "SequenceManagerComponent.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
USequenceManagerComponent::USequenceManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool USequenceManagerComponent::PlaySequence(FName SequenceID)
{
    // 無効なIDの場合
    if (SequenceID.IsNone())
    {
        return false;
    }

    // 既にシーケンスを再生している場合
    if (IsSequencePlaying())
    {
        return false;
    }

    // シーケンス情報を検索
    const FLevelSequenceData* Data = FindSequenceData(SequenceID);

    // 登録されていない場合
    if (!Data)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Sequence Not Found : %s"),
            *SequenceID.ToString());

        return false;
    }

    // 一度だけ再生するシーケンスの場合
    if (Data->bPlayOnce &&
        HasPlayedSequence(SequenceID))
    {
        return false;
    }

    // シーケンスアクターの確認
    if (!IsValid(Data->SequenceActor))
    {
        return false;
    }

    // シーケンスプレイヤーの取得
    ULevelSequencePlayer* SequencePlayer =
        Data->SequenceActor->GetSequencePlayer();

    if (!IsValid(SequencePlayer))
    {
        return false;
    }

    // 現在の再生情報を保存
    CurrentSequencePlayer = SequencePlayer;
    CurrentSequenceID = SequenceID;

    if (Data->bDisablePlayerInput)
    {
        DisablePlayerControl();
    }

    // シーケンスの再生位置を先頭に戻す
    CurrentSequencePlayer->SetPlaybackPosition(FMovieSceneSequencePlaybackParams(CurrentSequencePlayer->GetStartTime().Time,EUpdatePositionMethod::Jump));

    //シーケンス終了通知を登録
    CurrentSequencePlayer->OnFinished.AddUniqueDynamic(this,&USequenceManagerComponent::HandleSequenceFinished);

    // シーケンスを再生
    CurrentSequencePlayer->Play();

    UE_LOG(LogTemp, Log,TEXT("Sequence Play : %s"), *SequenceID.ToString());

    return true;
}

bool USequenceManagerComponent::IsSequencePlaying() const
{
    return !CurrentSequenceID.IsNone();
}

bool USequenceManagerComponent::HasPlayedSequence(FName SequenceID) const
{
	return PlayedSequences.Contains(SequenceID);
}

void USequenceManagerComponent::SkipSequence()
{
    // 再生情報が存在しない場合
    if (!IsValid(CurrentSequencePlayer))
    {
        return;
    }

    // スキップ処理中の場合
    if (bIsSkipping)
    {
        return;
    }

    // 現在のシーケンス情報を取得
    const FLevelSequenceData* Data =
        FindSequenceData(CurrentSequenceID);

    // スキップが許可されていない場合
    if (!Data || !Data->bCanSkip)
    {
        return;
    }

    // スキップ処理開始
    bIsSkipping = true;

    // シーケンスの最後まで移動して停止
    CurrentSequencePlayer->GoToEndAndStop();

    // スキップ処理終了
    bIsSkipping = false;

    // 共通終了処理
    FinishSequence(true);
}


// Called when the game starts
void USequenceManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("SequenceManager Start"));
}

const FLevelSequenceData* USequenceManagerComponent::FindSequenceData(FName SequenceID) const
{
	for (const FLevelSequenceData& Data : SequenceList)
	{
		if (Data.SequenceID == SequenceID)
		{
			return &Data;
		}
	}
	return nullptr;
}

void USequenceManagerComponent::HandleSequenceFinished()
{
    // スキップ処理中は実行しない
    if (bIsSkipping)
    {
        return;
    }

    FinishSequence(false);
}

void USequenceManagerComponent::FinishSequence(bool bSkipped)
{
    // 終了処理済みの場合
    if (CurrentSequenceID.IsNone())
    {
        return;
    }

    // 終了したシーケンスIDを保存
    const FName FinishedID = CurrentSequenceID;

    // シーケンス情報を取得
    const FLevelSequenceData* Data = FindSequenceData(FinishedID);

    // 再生済みとして登録
    PlayedSequences.Add(FinishedID);

    // 終了通知の登録解除
    if (IsValid(CurrentSequencePlayer))
    {
        CurrentSequencePlayer->OnFinished.RemoveDynamic(this, &USequenceManagerComponent::HandleSequenceFinished);
    }

    // 追加：プレイヤーカメラへの復帰
    if (Data && Data->bRestorePlayerCamera)
    {
        RestorePlayerCamera(Data->CameraBlendTime);
    }

    // 追加：プレイヤー操作の復帰
    EnablePlayerControl();

    // 現在の再生情報をリセット
    CurrentSequencePlayer = nullptr;
    CurrentSequenceID = NAME_None;

    UE_LOG(LogTemp, Log,TEXT("Sequence Finished : %s / Skipped : %s"),*FinishedID.ToString(),bSkipped ? TEXT("True") : TEXT("False"));

    // 外部クラスに終了を通知
    OnSequenceFinished.Broadcast(FinishedID, bSkipped);
}

void USequenceManagerComponent::DisablePlayerControl()
{
    // 二重に操作を禁止しない
    if (IsValid(LockedPlayerPawn))
    {
        return;
    }

    APlayerController* PC =
        UGameplayStatics::GetPlayerController(this, 0);

    if (!IsValid(PC))
    {
        return;
    }

    APawn* PlayerPawn = PC->GetPawn();

    if (!IsValid(PlayerPawn))
    {
        return;
    }

    // 操作を禁止した対象を保存
    LockedPlayerPawn = PlayerPawn;
    LockedPlayerController = PC;

    // プレイヤーの入力を無効化
    PlayerPawn->DisableInput(PC);
}

void USequenceManagerComponent::EnablePlayerControl()
{
    if (IsValid(LockedPlayerPawn) &&
        IsValid(LockedPlayerController))
    {
        LockedPlayerPawn->EnableInput(
            LockedPlayerController);
    }

    // 保存していた情報をリセット
    LockedPlayerPawn = nullptr;
    LockedPlayerController = nullptr;
}

void USequenceManagerComponent::RestorePlayerCamera(float BlendTime)
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);

    if (!IsValid(PC))
    {
        return;
    }

    APawn* PlayerPawn = PC->GetPawn();

    if (!IsValid(PlayerPawn))
    {
        return;
    }

    // プレイヤーに視点を戻す
    PC->SetViewTargetWithBlend(PlayerPawn,BlendTime,VTBlend_Cubic);
}


