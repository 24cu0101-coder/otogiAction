// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Abilities/GameplayAbility.h"
#include "SkillComponent.generated.h"

//前方宣言
class UAbilitySystemComponent;

//スキル群の内容をセットする構造体
USTRUCT(BlueprintType)
struct FSkillSet
{
	GENERATED_BODY()

	//グループスキル
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TSubclassOf<UGameplayAbility> SkillAbility;

	//ゲージの消費量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float Cost = 100.f;

	//スキルの最大使用回数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Limit")
	int32 MaxUseCount = 0;

	//現在のスキルの残り使用回数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Limit")
	int32 CurrentUseCount = 0;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API USkillComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USkillComponent();

	//スキル群の配列
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	TArray<FSkillSet> SkillGroups;

private:
	//このコンポーネントを取り付け先のAbilitySystem
	UPROPERTY()
	UAbilitySystemComponent* OwnerASC;

	//現在選択中のスキル群を指すインデックス
	int32 CurrentGroupPointer = 0;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	

	//ゲームが始まったときに呼ばれるキャラクターとGASの紐づけ
	void RegisterAbilities(UAbilitySystemComponent* ASC);

	//スキル群の選択
	void SwitchSkillGroup(int32 Direction);

	//指定したスキルを選択
	void SelectSkillGroup(int32 Index);

	//押したボタンによってスキルを発動する
	void RequestSkillTrigger(int32 ButtonIndex);

	int32 GetCurrentGroupPointer() const { return CurrentGroupPointer; }

	//現在の選択中のスキルの使用回数をリセット
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void ResetAllSkillUseCount();

	//特定のスキルの使用回数を取得する関数
	UFUNCTION(BlueprintCallable, Category = "Skill")
	int32  GetSkillUseCount(int32 GroupIndex) const;

};
