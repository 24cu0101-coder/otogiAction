// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TitleManager.generated.h"

//前方宣言
class ABookActor;
class AChainActor;
class USoundManagerComponent;
class ALevelSequenceActor;

UCLASS()
class OTOGIACTION_API ATitleManager : public AActor
{
    GENERATED_BODY()

public:
    ATitleManager();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USoundManagerComponent* SoundManager;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Title Management")
    ABookActor* TargetBookActor;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Title Management")
    AChainActor* TargetChainActor;

    // カメラが本に入っていくレベルシーケンスアクター
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Title Management")
    ALevelSequenceActor* BookZoomSequenceActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Title Settings")
    USoundBase* TitleBGM;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Title Settings")
    FName NextLevelName;

    // TitleManagerが呼ばれてからホワイトアウトが始まるまでの時間（1秒）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Title Settings")
    float WhiteoutStartDelay = 1.0f;

    // ホワイトアウトにかける時間（4秒かけて白くする）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Title Settings")
    float FadeOutDuration = 4.0f;

    // ホワイトアウト開始からレベル移動するまでの時間（FadeOutDuration以上に設定する）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Title Settings")
    float FadeOutKeepDuration = 4.5f;

    UFUNCTION(BlueprintCallable, Category = "Title Sequences")
    void OnButtonPressed();

private:
    UFUNCTION()
    void StartWhiteout();

    void FinishSequenceAndOpenLevel();

    FTimerHandle WhiteoutDelayTimerHandle;
    FTimerHandle LevelOpenTimerHandle;
};