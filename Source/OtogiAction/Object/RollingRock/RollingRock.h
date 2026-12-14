//担当：飯島
//転がる岩処理

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RollingRock.generated.h"

//前方宣言
class USplineComponent;
class UStaticMeshComponent;
class USceneComponent;
class ARockDestruction;
class UGimmickDamageComponent;

UENUM(BlueprintType)
enum class ERollingRockState : uint8
{
    Inactive,   // 待機状態
    Falling,    // 落下中
    Landing,    // 着地・停止中
    Rolling,    // 転がり中
    Breaking    // 破壊中
};

UCLASS()
class OTOGIACTION_API ARollingRock : public AActor
{
	GENERATED_BODY()
	
public:	
	//コンストラクタ
	ARollingRock();

	//毎フレーム処理
	virtual void Tick(float DeltaTime) override;

    //岩の移動開始
    void StartRolling(USplineComponent* InSpline,float InSpeed);

    //岩の移動停止
    void StopRolling();

    // 岩が使用中か取得
    bool IsRockActive() const
    {
        return CurrentState != ERollingRockState::Inactive;
    }

    // 岩を非アクティブにする
    void DeactivateRock();

protected:

    //移動処理
    void UpdateRolling(float DeltaTime);

    //メッシュの回転処理
    void UpdateRockRotation(float MoveDistance,const FVector& MoveDirection,const FVector& UpDirection);

    //終点到達時の処理
    void OnReachedEnd();

protected:
    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Component")
    TObjectPtr<UStaticMeshComponent> RockMesh;

    // 岩の破壊演出用クラス
    UPROPERTY(EditAnywhere, Category = "Rock|Destruction")
    TSubclassOf<ARockDestruction> DestructionClass;

    // ステート変更
    void ChangeState(ERollingRockState NewState);

    // 落下処理
    void UpdateFalling(float DeltaTime);

    // 着地中の処理
    void UpdateLanding(float DeltaTime);

    // 落下開始時
    void OnFallingStart();

    // 着地開始時
    void OnLandingStart();

    // 転がり開始時
    void OnRollingStart();

    // 岩の攻撃判定
    void CheckDamageCollision(const FVector& StartLocation,const FVector& EndLocation);

    // 着地演出用イベント
    UFUNCTION(BlueprintImplementableEvent,Category = "Rock|Effect")
    void OnRockLanded();

    // ギミック共通ダメージコンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Component")
    TObjectPtr<UGimmickDamageComponent> DamageComponent;

    // ダメージ判定の半径
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Rock|Damage",meta = (ClampMin = "1.0"))
    float DamageRadius = 150.0f;

    // ダメージ判定のデバッグ表示
    UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Rock|Debug")
    bool bShowDamageCollision = false;

    // 岩の半径
    UPROPERTY(EditAnywhere, Category = "Rock|Setting",meta = (ClampMin = "1.0"))
    float RockRadius = 150.0f;

    // 落下開始地点の高さ
    UPROPERTY(EditAnywhere, Category = "Rock|Falling",meta = (ClampMin = "0.0"))
    float DropHeight = 1000.0f;

    // 落下時の重力加速度
    UPROPERTY(EditAnywhere, Category = "Rock|Falling",meta = (ClampMin = "1.0"))
    float FallGravity = 980.0f;

    // 着地後に停止する時間
    UPROPERTY(EditAnywhere, Category = "Rock|Landing",meta = (ClampMin = "0.0"))
    float LandingWaitTime = 0.5f;

    // 回転速度倍率
    UPROPERTY(EditAnywhere, Category = "Rock|Setting",meta = (ClampMin = "0.0"))
    float RotationSpeedMultiplier = 1.0f;

    // サイズによる回転速度の補正
    UPROPERTY(EditAnywhere, Category = "Rock|Setting",meta = (ClampMin = "0.0"))
    float ScaleRotationPower = 1.5f;

    // 現在のステート
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly,Category = "Rock|State")
    ERollingRockState CurrentState =ERollingRockState::Inactive;

private:

    // 移動に使用するスプライン
    UPROPERTY()
    TObjectPtr<USplineComponent> TargetSpline;

    // 現在の移動距離
    float CurrentDistance = 0.0f;

    // 移動速度
    float RollingSpeed = 0.0f;

    // スプラインの始点（着地点）
    FVector LandingLocation = FVector::ZeroVector;

    // 現在の落下速度
    float FallSpeed = 0.0f;

    // 着地してからの経過時間
    float LandingElapsedTime = 0.0f;

    // スプライン終点に到達したか
    bool bReachedEnd = false;
};
