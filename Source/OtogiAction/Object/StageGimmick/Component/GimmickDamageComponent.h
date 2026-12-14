//担当：飯島
//ステージギミック共通ダメージ処理


#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GimmickDamageComponent.generated.h"

// 吹き飛ばしの種類
UENUM(BlueprintType)
enum class EGimmickKnockbackType : uint8
{
    None,           // 吹き飛ばしなし
    Radial,         // 放射状
    Directional     // 方向指定
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API UGimmickDamageComponent : public UActorComponent
{
	GENERATED_BODY()

public:

    // コンストラクタ
    UGimmickDamageComponent();

    // ダメージを与える
    UFUNCTION(BlueprintCallable, Category = "Gimmick|Damage")
    bool ApplyGimmickDamage(AActor* TargetActor,FVector HitDirection = FVector::ZeroVector);

    // ヒット履歴の初期化
    UFUNCTION(BlueprintCallable, Category = "Gimmick|Damage")
    void ResetHitHistory();

protected:

    // ダメージ対象か確認
    bool IsValidTarget(AActor* TargetActor) const;

    // ダメージを与えられるか確認
    bool CanHitTarget(AActor* TargetActor) const;

    // ヒット履歴を登録
    void RegisterHit(AActor* TargetActor);

    // 吹き飛ばし処理
    void ApplyKnockback( AActor* TargetActor, const FVector& HitDirection);

    // 対象の現在HPを取得
    float GetTargetHP(AActor* TargetActor) const;

protected:

    // ダメージ量
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gimmick|Damage",meta = (ClampMin = "0.0"))
    float Damage = 30.0f;

    // プレイヤーへのダメージ
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gimmick|Target")
    bool bDamagePlayer = true;

    // 敵へのダメージ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gimmick|Target")
    bool bDamageEnemy = true;

    // ボスへのダメージ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gimmick|Target")
    bool bDamageBoss = false;

    // 一度だけダメージを与える
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gimmick|Hit")
    bool bHitOnce = true;

    // 同じ対象へのダメージ間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gimmick|Hit", meta = (ClampMin = "0.01",EditCondition = "!bHitOnce"))
    float HitInterval = 1.0f;

    // 吹き飛ばしの種類
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gimmick|Knockback")
    EGimmickKnockbackType KnockbackType =EGimmickKnockbackType::Radial;

    // 水平方向の吹き飛ばし速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gimmick|Knockback",meta = (ClampMin = "0.0"))
    float KnockbackPower = 1500.0f;

    // 上方向の吹き飛ばし速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Gimmick|Knockback",meta = (ClampMin = "0.0"))
    float KnockbackUpPower = 400.0f;

private:

    // 対象ごとの最終ヒット時間
    TMap<TWeakObjectPtr<AActor>, double> HitHistory;
};
