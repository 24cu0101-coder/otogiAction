//担当：飯島

//----------------------------------------
//カメラ操作を担うコンポーネント
//----------------------------------------

#include "MoveCameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "../PlayerTargetComponent.h"
#include "Camera/PlayerCameraManager.h"

//コンストラクタ
UMoveCameraComponent::UMoveCameraComponent()
{
	//Tick有効
	PrimaryComponentTick.bCanEverTick = true;

	//ポインターの初期化
	PlayerTargetComp = nullptr;
	OwnerCharacter = nullptr;
	SpringArmComp = nullptr;
	CameraComp = nullptr;
}


//ゲームが始まったときに呼ばれる関数
void UMoveCameraComponent::BeginPlay()
{
	Super::BeginPlay();

	//カメラを所持しているキャラクターをキャストして取得
	OwnerCharacter = Cast<ACharacter>(GetOwner());

	//キャラクターがいなかったら終了
	if (!OwnerCharacter) return;

	//SpringArmのポインター取得
	SpringArmComp = OwnerCharacter->FindComponentByClass < USpringArmComponent>();

	//カメラのポインター取得
	CameraComp = OwnerCharacter->FindComponentByClass<UCameraComponent>();

	if (SpringArmComp)
	{
		// 位置のラグ
		SpringArmComp->bEnableCameraLag = bEnableCameraLag;
		SpringArmComp->CameraLagSpeed = CameraLagSpeed;

		// 回転のラグ
		SpringArmComp->bEnableCameraRotationLag = bEnableCameraRotationLag;
		SpringArmComp->CameraRotationLagSpeed = CameraRotationLagSpeed;

		// フレームレートによる挙動の差を抑える
		SpringArmComp->bUseCameraLagSubstepping = true;
	}

}


//毎フレーム処理する
void UMoveCameraComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UMoveCameraComponent::CameraMove(FVector2D InputValue)
{
	if (!SpringArmComp)return;

	FRotator CurrentRot = SpringArmComp->GetComponentRotation();

	// 横回転
	CurrentRot.Yaw += InputValue.X;

	// 縦回転
	CurrentRot.Pitch = FMath::Clamp(CurrentRot.Pitch + InputValue.Y, -60.0f, 10.0f);

	// Rollは絶対に使わない
	CurrentRot.Roll = 0.0f;

	SpringArmComp->SetWorldRotation(CurrentRot);
}

void UMoveCameraComponent::SetCameraRotationLock(bool bLock)
{
}


//カメラシェイク開始関数
//引き数で名前指定すればそのカメラシェイク出せるのと、ヌルにしといてもデフォルト設定してる物が出るよ
void UMoveCameraComponent::PlayerCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, float scale)
{
	if (!OwnerCharacter)return;

	if (APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController()))
	{
		if (PC->PlayerCameraManager)
		{
			//カメラシェイクをBPで設定してればそのまま実行
			TSubclassOf<UCameraShakeBase> ActiveShakeClass = ShakeClass ? ShakeClass : DefaultCameraShakeClass;

			if (ActiveShakeClass)
			{
				// カメラマネージャーにシェイクの開始を命令！
				PC->PlayerCameraManager->StartCameraShake(ActiveShakeClass, scale);
			}
		}
	}
}

bool UMoveCameraComponent::RotateSpringArmYaw(float TargetYaw, float DeltaTime, float InterpSpeed)
{
	if (!SpringArmComp) return false;

	// 現在のSpringArmの回転を取得
	FRotator CurrentRotation = SpringArmComp->GetComponentRotation();

	// 回転の終了地点
	FRotator TargetRotation = CurrentRotation;

	TargetRotation.Yaw = TargetYaw;
	TargetRotation.Roll = 0.0f;

	// 回転を補間
	FRotator NewRotation = FMath::RInterpTo(CurrentRotation,TargetRotation,DeltaTime,InterpSpeed);

	// 目標角度との差分
	const float AngleDifference = FMath::Abs(FMath::FindDeltaAngleDegrees(NewRotation.Yaw,TargetYaw));

	// 回転完了判定
	const bool bFinished = AngleDifference <= 0.5f;

	if (bFinished)
	{
		NewRotation.Yaw = TargetYaw;
	}

	// SpringArmに回転を適用
	SpringArmComp->SetWorldRotation(NewRotation);

	return bFinished;
}

