// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraSystemComponent.h"
#include "MoveCameraComponent.h"
#include "../PlayerTargetComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Controller.h"

//コンストラクタ
UCameraSystemComponent::UCameraSystemComponent()
{
	//Tickは無効化
	PrimaryComponentTick.bCanEverTick = true;

	MoveCameraComp = nullptr;
	TargetComp = nullptr;

	SpringArmComp = nullptr;
	CameraComp = nullptr;

	// 初期状態は通常カメラ
	CurrentCameraMode = ECameraMode::Normal;

	//==================================================
	// ノーマルカメラ設定
	//==================================================

	NormalCameraSetting.ArmLength = 400.0f;
	NormalCameraSetting.FOV = 90.0f;
	NormalCameraSetting.SocketOffset = FVector::ZeroVector;
	NormalCameraSetting.InterpSpeed = 8.0f;


	//==================================================
	// ターゲットカメラ設定
	//==================================================

	TargetLockCameraSetting.ArmLength = 400.0f;
	TargetLockCameraSetting.FOV = 90.0f;
	TargetLockCameraSetting.SocketOffset = FVector::ZeroVector;
	TargetLockCameraSetting.InterpSpeed = 8.0f;

	// 通常カメラ設定
	FCameraSetting DefaultSetting;

	DefaultSetting.ArmLength = 400.0f;
	DefaultSetting.FOV = 90.0f;
	DefaultSetting.InterpSpeed = 8.0f;

	NormalCameraSettings.Add(ENormalCameraType::Default,DefaultSetting);

	// ボス戦用通常カメラ設定
	FCameraSetting BossSetting;

	BossSetting.ArmLength = 600.0f;
	BossSetting.FOV = 90.0f;
	BossSetting.InterpSpeed = 3.0f;

	NormalCameraSettings.Add(ENormalCameraType::BossBattle,BossSetting);

	//=====================================
// ターゲットカメラ設定
//=====================================

// 雑魚敵用カメラ設定
	FCameraSetting EnemySetting = TargetLockCameraSetting;

	EnemySetting.PlayerTargetPointHeight = 80.0f;
	EnemySetting.EnemyTargetPointHeight = 80.0f;
	EnemySetting.MinTargetCameraDistance = 400.0f;
	EnemySetting.MaxTargetCameraDistance = 1000.0f;
	EnemySetting.TargetCameraInterpSpeed = 8.0f;

	TargetCameraSettings.Add(
		FName(TEXT("Enemy")),
		EnemySetting
	);

	// ボス用カメラ設定
	FCameraSetting BossTargetSetting = EnemySetting;

	BossTargetSetting.EnemyTargetPointHeight = 200.0f;
	BossTargetSetting.MinTargetCameraDistance = 600.0f;
	BossTargetSetting.MaxTargetCameraDistance = 1200.0f;
	BossTargetSetting.TargetReleaseDistance = 2000.0f;
	BossTargetSetting.TargetCameraInterpSpeed = 4.0f;

	TargetCameraSettings.Add(FName(TEXT("Boss")),BossTargetSetting);

	// タグの判定優先順位
	TargetCameraTagPriority =
	{
		FName(TEXT("Boss")),
		FName(TEXT("Enemy"))
	};
}


// 生成されたとき処理される
void UCameraSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter)return;

	SpringArmComp = OwnerCharacter->FindComponentByClass<USpringArmComponent>();

	CameraComp = OwnerCharacter->FindComponentByClass<UCameraComponent>();
	
}

void UCameraSystemComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime,TickType,ThisTickFunction);

	// カメラ設定適用
	ApplyCameraSetting(DeltaTime);

	switch (CurrentCameraMode)
	{
	case ECameraMode::Normal:

		// ターゲットロック解除後の復帰処理
		if (bReturningToNormalCamera)
		{
			UpdateReturnToNormalCamera(DeltaTime);
		}
		else
		{
			// 手動カメラリセンター
			UpdateCameraRecenter(DeltaTime);
		}

		break;

	case ECameraMode::TargetLock:

		UpdateTargetLockCamera(DeltaTime);

		break;
	}
}


void UCameraSystemComponent::SetMoveCameraComponent(UMoveCameraComponent* CameraComponent)
{
	MoveCameraComp = CameraComponent;
}

void UCameraSystemComponent::ApplyCameraSetting(float DeltaTime)
{
	if (!SpringArmComp || !CameraComp)
		return;

	// 現在のカメラ設定を取得
	const FCameraSetting& Setting = GetCurrentCameraSetting();

	// FOVは常に補間する
	CameraComp->FieldOfView = FMath::FInterpTo(CameraComp->FieldOfView,Setting.FOV,DeltaTime,Setting.InterpSpeed);

	// ターゲットロック中はSpringArmを更新しない
	if (CurrentCameraMode == ECameraMode::TargetLock)
		return;

	// 復帰中は復帰処理側でSpringArmを更新する
	if (bReturningToNormalCamera)
		return;

	// SpringArmの長さを補間
	SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength,Setting.ArmLength,DeltaTime,Setting.InterpSpeed);

	// SocketOffsetを補間
	SpringArmComp->SocketOffset = FMath::VInterpTo(SpringArmComp->SocketOffset,Setting.SocketOffset,DeltaTime,Setting.InterpSpeed);
}

void UCameraSystemComponent::CameraMove(const FVector2D& InputValue)
{
	if (!MoveCameraComp) return;

	// カメラ操作禁止中
	if (bRecenterSuspended) return;

	// 通常カメラへの復帰中
	if (bReturningToNormalCamera) return;

	// ターゲットロック中
	if (CurrentCameraMode == ECameraMode::TargetLock)
		return;

	// 微小な入力を無視
	if (InputValue.SizeSquared() <= FMath::Square(CameraInputDeadZone))
		return;

	// カメラ操作が行われたらリセンターを中断
	ResetRecenterState();

	// 通常のカメラ操作
	MoveCameraComp->CameraMove(InputValue);
}

void UCameraSystemComponent::TargetChange(const FVector2D& InputValue)
{
	if (!TargetComp)return;

	// ターゲット中でなければ変更しない
	if (!TargetComp->IsTargeting())return;

	// 入力がなければ返す
	if (InputValue.IsNearlyZero())return;

	TargetComp->ChangeTarget(InputValue);

	UE_LOG(LogTemp,Warning,TEXT("TargetChangeInput : X=%f Y=%f"),InputValue.X,InputValue.Y);
}

void UCameraSystemComponent::ToggleTargetLock()
{
	if (!TargetComp || !CameraComp)return;

	TargetComp->ToggleTargetLock();

	if (TargetComp->IsTargeting())
	{
		// 通常カメラへの復帰を中断
		bReturningToNormalCamera = false;

		// TargetLock開始
		CameraComp->DetachFromComponent(
			FDetachmentTransformRules::KeepWorldTransform
		);

		SetCameraMode(ECameraMode::TargetLock);

		UE_LOG(LogTemp, Warning, TEXT("Camera Target Start"));
	}
	else
	{
		// 元々ロックオンしていなければ復帰処理をしない
		if (CurrentCameraMode != ECameraMode::TargetLock)
			return;

		// TargetLock終了
		SetCameraMode(ECameraMode::Normal);

		// 現在の通常カメラ設定を取得
		const FCameraSetting& Setting =
			GetNormalCameraSetting();

		const FRotator CurrentCameraRotation =
			CameraComp->GetComponentRotation();

		// 通常カメラへの復帰角度
		NormalCameraReturnTargetRotation = FRotator(
			Setting.NormalCameraReturnPitch,
			CurrentCameraRotation.Yaw,
			0.0f
		);

		bReturningToNormalCamera = true;

		UE_LOG(LogTemp, Warning, TEXT("Camera Return Start"));
	}
}

//ノーマルカメラにリセット
void UCameraSystemComponent::ResetNormalCamera()
{
	if (!SpringArmComp || !CameraComp)return;

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter)return;

	// ロックオンを解除
	if (TargetComp && TargetComp->IsTargeting())
	{
		TargetComp->ToggleTargetLock();
	}

	SetCameraMode(ECameraMode::Normal);

	bReturningToNormalCamera = false;

	ResetRecenterState();

	// 現在の通常カメラ設定を取得
	const FCameraSetting& Setting =
		GetNormalCameraSetting();

	// CameraをSpringArmへ戻す
	CameraComp->AttachToComponent(
		SpringArmComp,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		USpringArmComponent::SocketName
	);

	// Camera自身のTransformを完全リセット
	CameraComp->SetRelativeLocation(FVector::ZeroVector);
	CameraComp->SetRelativeRotation(FRotator::ZeroRotator);

	// プレイヤーの向きを取得
	const float PlayerYaw =
		OwnerCharacter->GetActorRotation().Yaw;

	FRotator NormalCameraRotation(
		Setting.NormalCameraReturnPitch,
		PlayerYaw,
		0.0f
	);

	SpringArmComp->SetWorldRotation(NormalCameraRotation);

	// 通常カメラ設定を適用
	SpringArmComp->TargetArmLength = Setting.ArmLength;

	SpringArmComp->SocketOffset = Setting.SocketOffset;

	CameraComp->FieldOfView = Setting.FOV;
}

void UCameraSystemComponent::UpdateTargetLockCamera(float DeltaTime)
{
	if (!TargetComp || !CameraComp)return;

	AActor* TargetActor = TargetComp->GetCurrentTargetActor();

	if (!IsValid(TargetActor))
	{
		// ターゲットが死亡・破棄された
		//TargetComp->ToggleTargetLock();

		SetCameraMode(ECameraMode::Normal);

		const FRotator CurrentCameraRotation =CameraComp->GetComponentRotation();

		NormalCameraReturnTargetRotation =FRotator(-20.0f,CurrentCameraRotation.Yaw,0.0f);

		bReturningToNormalCamera = true;

		UE_LOG(LogTemp,Warning,TEXT("===== TARGET INVALID : TARGET LOCK END ====="));

		return;
	}

	const FCameraSetting& Setting = GetTargetCameraSetting(TargetActor);

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter) return;

	// Player位置
	FVector PlayerLocation = OwnerCharacter->GetActorLocation();

	PlayerLocation.Z += Setting.PlayerTargetPointHeight;


	// Enemy位置
	FVector TargetLocation = GetEnemyTargetPoint();

	// 2人の中心
	FVector CenterLocation = (PlayerLocation + TargetLocation) * 0.5f;


	// PlayerとEnemyの距離

	float Distance =FVector::Distance(PlayerLocation,TargetLocation);

	// 最大距離を超えたらTargetLock終了
	if (Distance >= Setting.TargetReleaseDistance)
	{
		TargetComp->ToggleTargetLock();

		SetCameraMode(ECameraMode::Normal);

		//復帰後の
		if (CameraComp)
		{
			const FRotator CurrentCameraRotation =CameraComp->GetComponentRotation();

			NormalCameraReturnTargetRotation =FRotator(-20.0f,CurrentCameraRotation.Yaw,0.0f);
		}

		bReturningToNormalCamera = true;

		UE_LOG(LogTemp,Warning,TEXT("Target Lock End : Distance = %f / MaxDistance = %f"),Distance, Setting.TargetReleaseDistance);

		return;
	}


	// カメラ距離
	float CameraDistance =FMath::Clamp(Distance * Setting.DistanceMultiplier, Setting.MinTargetCameraDistance, Setting.MaxTargetCameraDistance);


	// Player → Enemy

	FVector Direction = (TargetLocation - PlayerLocation).GetSafeNormal();

	if (Direction.IsNearlyZero())return;


	// カメラを2人の後ろに配置
	FVector CameraDirection = -Direction;

	CameraDirection.Z = 0.0f;
	CameraDirection.Normalize();

	// カメラ位置
	FVector DesiredCameraLocation = CenterLocation + CameraDirection * CameraDistance;

	// カメラ高さ
	DesiredCameraLocation.Z += Setting.CameraHeight;


	// 中心を見る
	FVector LookDirection = CenterLocation - DesiredCameraLocation;

	FRotator DesiredRotation = LookDirection.Rotation();


	// カメラ移動
	const float InterpSpeed = Setting.TargetCameraInterpSpeed;

	FVector NewLocation =FMath::VInterpTo(CameraComp->GetComponentLocation(),DesiredCameraLocation,DeltaTime,InterpSpeed);


	FRotator NewRotation =FMath::RInterpTo(CameraComp->GetComponentRotation(),DesiredRotation,DeltaTime,InterpSpeed);


	CameraComp->SetWorldLocation(NewLocation);
	CameraComp->SetWorldRotation(NewRotation);
}

void UCameraSystemComponent::SetCameraMode(ECameraMode NewMode)
{
	if (CurrentCameraMode == NewMode)
	{
		return;
	}

	//中央復帰状態を初期化
	ResetRecenterState();

	CurrentCameraMode = NewMode;

	UE_LOG(
		LogTemp,
		Log,
		TEXT("Camera Mode Changed : %d"),
		static_cast<int32>(CurrentCameraMode)
	);
}

//ターゲットをセット
void UCameraSystemComponent::SetTargetComponent(UPlayerTargetComponent* TargetComponent)
{
	TargetComp = TargetComponent;
}

//カメラを通常状態に戻す処理
void UCameraSystemComponent::UpdateReturnToNormalCamera(float DeltaTime)
{
	if (!SpringArmComp || !CameraComp)return;

	// 現在の通常カメラ設定を取得
	const FCameraSetting& Setting = GetNormalCameraSetting();

	const float InterpSpeed = Setting.NormalCameraReturnInterpSpeed;

	// 復帰先のPitch
	NormalCameraReturnTargetRotation.Pitch =
		Setting.NormalCameraReturnPitch;

	// SpringArm回転
	const FRotator CurrentSpringRotation =
		SpringArmComp->GetComponentRotation();

	const FRotator DesiredSpringRotation =
		NormalCameraReturnTargetRotation;

	const FRotator NewSpringRotation = FMath::RInterpTo(
		CurrentSpringRotation,
		DesiredSpringRotation,
		DeltaTime,
		InterpSpeed
	);

	SpringArmComp->SetWorldRotation(NewSpringRotation);

	// SpringArm設定
	SpringArmComp->TargetArmLength = FMath::FInterpTo(
		SpringArmComp->TargetArmLength,
		Setting.ArmLength,
		DeltaTime,
		InterpSpeed
	);

	SpringArmComp->SocketOffset = FMath::VInterpTo(
		SpringArmComp->SocketOffset,
		Setting.SocketOffset,
		DeltaTime,
		InterpSpeed
	);

	// CameraをSpringArmへ追従
	const FVector DesiredCameraLocation =
		SpringArmComp->GetSocketLocation(
			USpringArmComponent::SocketName
		);

	const FRotator DesiredCameraRotation =
		SpringArmComp->GetSocketRotation(
			USpringArmComponent::SocketName
		);

	const FVector NewCameraLocation = FMath::VInterpTo(
		CameraComp->GetComponentLocation(),
		DesiredCameraLocation,
		DeltaTime,
		InterpSpeed
	);

	const FRotator NewCameraRotation = FMath::RInterpTo(
		CameraComp->GetComponentRotation(),
		DesiredCameraRotation,
		DeltaTime,
		InterpSpeed
	);

	CameraComp->SetWorldLocation(NewCameraLocation);
	CameraComp->SetWorldRotation(NewCameraRotation);

	// 復帰完了判定
	const float RotationDistance = FMath::Abs(
		FMath::FindDeltaAngleDegrees(
			SpringArmComp->GetComponentRotation().Yaw,
			NormalCameraReturnTargetRotation.Yaw
		)
	);

	const float PitchDistance = FMath::Abs(
		SpringArmComp->GetComponentRotation().Pitch -
		NormalCameraReturnTargetRotation.Pitch
	);

	const float ArmLengthDistance = FMath::Abs(
		SpringArmComp->TargetArmLength - Setting.ArmLength
	);

	// カメラ自身の復帰完了判定
	const float CameraLocationDistance = FVector::Distance(
		NewCameraLocation,
		DesiredCameraLocation
	);

	const bool bCameraRotationFinished =
		NewCameraRotation.Equals(DesiredCameraRotation, 1.0f);

	if (RotationDistance < 1.0f &&
		PitchDistance < 1.0f &&
		ArmLengthDistance < 1.0f &&
		CameraLocationDistance < 2.0f &&
		bCameraRotationFinished)
	{
		// 復帰完了
		CameraComp->AttachToComponent(
			SpringArmComp,
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			USpringArmComponent::SocketName
		);

		CameraComp->SetRelativeLocation(FVector::ZeroVector);

		CameraComp->SetRelativeRotation(FRotator::ZeroRotator);

		bReturningToNormalCamera = false;

		ResetRecenterState();

		UE_LOG(LogTemp, Warning,
			TEXT("===== CAMERA RETURN COMPLETE ====="));
	}
}

void UCameraSystemComponent::RequestCameraRecenter()
{
	if (!CanRecenterCamera()) return;

	// キャラクターの正面方向を取得
	RecenterTargetYaw =
		GetOwner()->GetActorRotation().Yaw;

	// リセンター開始
	bIsRecentering = true;
}

void UCameraSystemComponent::SetNormalCameraType(ENormalCameraType NewType)
{
	// 同じ設定なら変更しない
	if (CurrentNormalCameraType == NewType)
		return;

	// 設定が存在しなければ変更しない
	if (!NormalCameraSettings.Contains(NewType))
		return;

	// 通常カメラの設定種類を変更
	CurrentNormalCameraType = NewType;
}


void UCameraSystemComponent::SetCameraRecenterSuspended(bool bSuspended)
{
	if (bRecenterSuspended == bSuspended)
		return;

	bRecenterSuspended = bSuspended;

	ResetRecenterState();
}

//ターゲットを取得
AActor* UCameraSystemComponent::GetCurrentTarget() const
{
	if (!TargetComp)
	{
		return nullptr;
	}

	return TargetComp->GetCurrentTargetActor();
}

FVector UCameraSystemComponent::GetEnemyTargetPoint() const
{
	if (!TargetComp)
	{
		return FVector::ZeroVector;
	}

	AActor* TargetActor = TargetComp->GetCurrentTargetActor();

	if (!TargetActor)
	{
		return FVector::ZeroVector;
	}

	FVector TargetLocation = TargetActor->GetActorLocation();

	const FCameraSetting& Setting = GetTargetCameraSetting(TargetActor);

	TargetLocation.Z += Setting.EnemyTargetPointHeight;

	return TargetLocation;
}

//ターゲットしているか
bool UCameraSystemComponent::IsTargeting() const
{
	if (!TargetComp)
	{
		return false;
	}

	return TargetComp->IsTargeting();
}

FCameraSetting UCameraSystemComponent::GetCurrentCameraSetting() const
{
	switch (CurrentCameraMode)
	{
	case ECameraMode::Normal:

		return GetNormalCameraSetting();

	case ECameraMode::TargetLock:

		return GetTargetCameraSetting(GetCurrentTarget());

	default:

		return GetNormalCameraSetting();
	}
}

const FCameraSetting& UCameraSystemComponent::GetNormalCameraSetting() const
{
	// 現在の設定種類からカメラ設定を検索
	const FCameraSetting* Setting = NormalCameraSettings.Find(CurrentNormalCameraType);

	// 設定が存在する場合
	if (Setting)
	{
		return *Setting;
	}

	// 存在しなかった場合は既存の通常カメラ設定を返す
	return NormalCameraSetting;
}

const FCameraSetting& UCameraSystemComponent::GetTargetCameraSetting(const AActor* TargetActor) const
{
	// ターゲットが存在しない場合
	if (!IsValid(TargetActor))
		return TargetLockCameraSetting;

	// 優先順位の高いタグから判定
	for (const FName& Tag : TargetCameraTagPriority)
	{
		// ターゲットがタグを持っているか
		if (!TargetActor->ActorHasTag(Tag))
			continue;

		// タグに対応する設定を検索
		const FCameraSetting* Setting = TargetCameraSettings.Find(Tag);

		// 設定が存在する場合
		if (Setting)
		{
			return *Setting;
		}
	}

	// 対応する設定が存在しない場合
	return TargetLockCameraSetting;
}

void UCameraSystemComponent::UpdateCameraRecenter(float DeltaTime)
{
	// リセンター中でなければ処理しない
	if (!bIsRecentering) return;

	// リセンター可能か判定
	if (!CanRecenterCamera())
	{
		ResetRecenterState();
		return;
	}

	// SpringArmを目標方向に補間回転
	const bool bFinished =
		MoveCameraComp->RotateSpringArmYaw(RecenterTargetYaw,DeltaTime,ManualRecenterInterpSpeed);

	// 回転が完了したら終了
	if (bFinished)
	{
		ResetRecenterState();
	}
}

bool UCameraSystemComponent::CanRecenterCamera() const
{
	if (!SpringArmComp || !CameraComp || !MoveCameraComp)
		return false;

	// 通常カメラ以外では実行しない
	if (CurrentCameraMode != ECameraMode::Normal)
		return false;

	// 通常カメラ復帰中
	if (bReturningToNormalCamera)
		return false;

	// 一時停止中
	if (bRecenterSuspended)
		return false;

	// カメラがSpringArmにアタッチされているか
	if (CameraComp->GetAttachParent() != SpringArmComp.Get())
		return false;

	const ACharacter* Character =Cast<ACharacter>(GetOwner());

	if (!Character || !Character->IsLocallyControlled())
		return false;

	const AController* Controller =Character->GetController();

	if (!Controller || Controller->IsLookInputIgnored())
		return false;

	return true;
}

void UCameraSystemComponent::ResetRecenterState()
{
	bIsRecentering = false;

	RecenterTargetYaw = 0.0f;
}
