//担当：飯島
//カメラ操作

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CameraSystemComponent.generated.h"

//前方宣言
class UMoveCameraComponent;
class UPlayerTargetComponent;
class AActor;
class USpringArmComponent;
class UCameraComponent;

// カメラの動作状態
UENUM(BlueprintType)
enum class ECameraMode : uint8
{
	Normal,
	TargetLock
};

// 通常カメラの設定種類
UENUM(BlueprintType)
enum class ENormalCameraType : uint8
{
	Default,
	BossBattle
};

//カメラ設定構造体
USTRUCT(BlueprintType)
struct FCameraSetting
{
	GENERATED_BODY()

	//=====================================
	// 基本カメラ設定
	//=====================================

	// SpringArmの長さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float ArmLength = 400.0f;

	// 視野角
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float FOV = 90.0f;

	// カメラのオフセット
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FVector SocketOffset = FVector::ZeroVector;

	// カメラ設定の補間速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float InterpSpeed = 8.0f;

	//=====================================
	// ターゲットカメラ設定
	//=====================================

	// プレイヤーの注視点の高さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float PlayerTargetPointHeight = 80.0f;

	// 敵の注視点の高さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float EnemyTargetPointHeight = 80.0f;

	// カメラの高さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float CameraHeight = 100.0f;

	// ターゲットカメラの補間速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float TargetCameraInterpSpeed = 8.0f;

	// カメラの最小距離
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float MinTargetCameraDistance = 400.0f;

	// カメラの最大距離
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float MaxTargetCameraDistance = 1000.0f;

	// カメラの最大Pitch
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float MaxTargetCameraPitch = 60.0f;

	// カメラの最小Pitch
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float MinTargetCameraPitch = -60.0f;

	// ロックオン解除距離
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float TargetReleaseDistance = 1000.0f;

	// 敵との距離に対するカメラ距離の倍率
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetLock")
	float DistanceMultiplier = 1.2f;

	//=====================================
	// 通常カメラへの復帰設定
	//=====================================

	// 通常カメラへの復帰速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition")
	float NormalCameraReturnInterpSpeed = 8.0f;

	// 通常カメラへの復帰角度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition")
	float NormalCameraReturnPitch = -20.0f;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API UCameraSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	//コンストラクタ
	UCameraSystemComponent();

protected:
	//生成されたときに処理される
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	// Camera
	//カメラ操作Componentを設定
	void SetMoveCameraComponent(UMoveCameraComponent* CameraComponent);

	//カメラ設定を適応
	void ApplyCameraSetting(float DeltaTime);

	//カメラ操作をおこなう関数
	void CameraMove(const FVector2D& InputValue);

	//ターゲット中にtarget変更する関数
	void TargetChange(const FVector2D& InputValue);

	//ターゲット中のカメラ更新
	void UpdateTargetLockCamera(float DeltaTime);

	//ターゲット
	void ToggleTargetLock();

	//ノーマルカメラにリセット
	void ResetNormalCamera();

	//現在のカメラモードを変更
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetCameraMode(ECameraMode NewMode);

	//現在のカメラモードを取得
	UFUNCTION(BlueprintPure, Category = "Camera")
	ECameraMode GetCameraMode() const { return CurrentCameraMode; }

	// Target
	//ターゲットComponentを設定
	void SetTargetComponent(UPlayerTargetComponent* TargetComponent);

	// 通常カメラへ戻す処理
	void UpdateReturnToNormalCamera(float DeltaTime);

	//キャラクターの正面へカメラを戻す
	UFUNCTION(BlueprintCallable, Category = "Camera|Recenter")
	void RequestCameraRecenter();

	// 通常カメラの設定種類を変更
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetNormalCameraType(ENormalCameraType NewType);

	//カメラ補正を一時停止する
	UFUNCTION(BlueprintCallable, Category = "Camera|Recenter")
	void SetCameraRecenterSuspended(bool bSuspended);

	//現在のターゲットを取得
	UFUNCTION(BlueprintPure, Category = "Camera|Target")
	AActor* GetCurrentTarget() const;

	//敵のターゲット注視点を取得
	UFUNCTION(BlueprintPure, Category = "Camera|Target")
	FVector GetEnemyTargetPoint() const;

	//ターゲット中か
	UFUNCTION(BlueprintPure, Category = "Camera|Target")
	bool IsTargeting() const;


private:
	// Camera
	//実際にカメラを操作するComponent
	UPROPERTY()
	TObjectPtr<UMoveCameraComponent> MoveCameraComp;

	// 現在のカメラモード
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	ECameraMode CurrentCameraMode;

	// 現在の通常カメラの設定種類
	UPROPERTY(VisibleAnywhere, Category = "Camera|State")
	ENormalCameraType CurrentNormalCameraType = ENormalCameraType::Default;

	// 通常カメラの設定一覧
	UPROPERTY(EditAnywhere, Category = "Camera|Settings")
	TMap<ENormalCameraType, FCameraSetting> NormalCameraSettings;

	// 通常カメラへ戻っている途中か
	bool bReturningToNormalCamera = false;

	// 復帰先のSpringArm回転
	FRotator NormalCameraReturnTargetRotation;

	// 通常カメラへ戻る速度
	UPROPERTY(EditAnywhere, Category = "Camera|Transition")
	float NormalCameraReturnInterpSpeed = 8.0f;

	// Target
	//ターゲットを管理するComponent
	UPROPERTY()
	TObjectPtr<UPlayerTargetComponent> TargetComp;

	UPROPERTY()
	TObjectPtr<USpringArmComponent> SpringArmComp;

	UPROPERTY()
	TObjectPtr<UCameraComponent> CameraComp;


	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float PlayerTargetPointHeight = 80.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float EnemyTargetPointHeight = 80.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float TargetCameraInterpSpeed = 8.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float MinTargetCameraDistance = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float MaxTargetCameraDistance = 1000.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float MaxTargetCameraPitch = 60.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|TargetLock")
	float MinTargetCameraPitch = -60.0f;
		

	// Camera Settings
	FCameraSetting GetCurrentCameraSetting() const;

	// 現在の通常カメラ設定を取得
	const FCameraSetting& GetNormalCameraSetting() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Camera|Settings",meta = (AllowPrivateAccess = "true"))
	FCameraSetting NormalCameraSetting;


	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Camera|Settings",meta = (AllowPrivateAccess = "true"))
	FCameraSetting TargetLockCameraSetting;


	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "Camera|Settings",meta = (AllowPrivateAccess = "true"))
	FCameraSetting BossBattleCameraSetting;

	// タグごとのターゲットカメラ設定
	UPROPERTY(EditAnywhere, Category = "Camera|Settings")
	TMap<FName, FCameraSetting> TargetCameraSettings;

	// ターゲットカメラのタグ判定優先順位
	UPROPERTY(EditAnywhere, Category = "Camera|Settings")
	TArray<FName> TargetCameraTagPriority;

	// ターゲットのタグに対応したカメラ設定を取得
	const FCameraSetting& GetTargetCameraSetting(const AActor* TargetActor) const;

	// カメラリセンターの更新処理
	void UpdateCameraRecenter(float DeltaTime);

	// リセンター可能か判定
	bool CanRecenterCamera() const;

	// リセンター状態を初期化
	void ResetRecenterState();

	// リセンター時の補間速度
	UPROPERTY(EditAnywhere, Category = "Camera|Recenter",meta = (ClampMin = "0.1"))
	float ManualRecenterInterpSpeed = 10.0f;

	// カメラ入力のデッドゾーン
	UPROPERTY(EditAnywhere, Category = "Camera|Recenter",meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float CameraInputDeadZone = 0.05f;

	// リセンター中か
	bool bIsRecentering = false;

	// リセンターの一時停止
	bool bRecenterSuspended = false;

	// リセンターの目標角度
	float RecenterTargetYaw = 0.0f;
};
