// レベル全体の進行を管理するクラス
//担当：飯島


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelManager.generated.h"

//前方宣言
class USequenceManagerComponent;

UCLASS()
class OTOGIACTION_API ALevelManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALevelManager();

	//SequenceManagerの取得
	UFUNCTION(BlueprintPure, Category = "LevelManager")
	USequenceManagerComponent* GetSequenceManager() const
	{
		return SequenceManagerComp.Get();
	}

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//シーケンス管理コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	TObjectPtr<USequenceManagerComponent> SequenceManagerComp;

};
