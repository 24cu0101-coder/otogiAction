// 担当：飯島

#include "TitleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "TimerManager.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "../Actor/BookActor.h"
#include "../Actor/ChainActor.h"
#include "../../PlayerCharacter/PlayerCharacter.h"
#include "../../Component/Audio/BGMManager.h"

ATitleManager::ATitleManager()
{
    PrimaryActorTick.bCanEverTick = false;

    SoundManager = CreateDefaultSubobject<USoundManagerComponent>(TEXT("SoundManager"));
}

void ATitleManager::BeginPlay()
{
    Super::BeginPlay();

    if (SoundManager && TitleBGM)
    {
        SoundManager->PlayBGM(TitleBGM);
    }
}

void ATitleManager::OnButtonPressed()
{
    // 鎖アクターの破壊処理を即座に実行
    if (TargetChainActor)
    {
        TargetChainActor->BreakChain();
    }

    // 本を開く
    if (TargetBookActor)
    {
        TargetBookActor->OpenBook();
    }

    // カメラが本に入っていくレベルシーケンスを再生
    if (BookZoomSequenceActor && BookZoomSequenceActor->GetSequencePlayer())
    {
        BookZoomSequenceActor->GetSequencePlayer()->Play();
    }

    // WhiteoutStartDelay（1秒）後にホワイトアウトを開始
    if (WhiteoutStartDelay > 0.0f)
    {
        GetWorldTimerManager().SetTimer(
            WhiteoutDelayTimerHandle,
            this,
            &ATitleManager::StartWhiteout,
            WhiteoutStartDelay,
            false
        );
    }
    else
    {
        StartWhiteout();
    }
}

void ATitleManager::StartWhiteout()
{
    APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(this, 0);
    if (CameraManager)
    {
        // 白へフェードアウト (From: 0.0 -> To: 1.0)
        // bHoldWhenFinished を true にすることで白くなったまま画面を維持します
        FLinearColor WhiteColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
        CameraManager->StartCameraFade(0.0f, 1.0f, FadeOutDuration, WhiteColor, false, true);
    }

    // ホワイトアウト完了後にレベル移動
    GetWorldTimerManager().SetTimer(
        LevelOpenTimerHandle,
        this,
        &ATitleManager::FinishSequenceAndOpenLevel,
        FadeOutKeepDuration,
        false
    );
}

void ATitleManager::FinishSequenceAndOpenLevel()
{
    if (!NextLevelName.IsNone())
    {
        UGameplayStatics::OpenLevel(this, NextLevelName);
    }
}