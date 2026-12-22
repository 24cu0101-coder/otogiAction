//-----------------------------
//プレイヤーの処理
//-----------------------------

#include "PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerComponent/Move/MoveComponent.h"
#include "PlayerComponent/Camera/MoveCameraComponent.h"
#include "PlayerComponent/Camera/CameraSystemComponent.h"
#include "PlayerComponent/PlayerDodgeComponent.h"
#include "PlayerComponent/SkillComponent.h"
#include "PlayerComponent/NormalAttack/NormalComboAttackComponent.h"
#include "PlayerComponent/StrongAttack/StrongAttackComponent.h"
#include "PlayerComponent/StrongAttack/IaiAttackComponent.h"
#include "../PlayerCharacter/PlayerComponent/PlayerTargetComponent.h"
#include "../Component/Collision/SphereCollisionComponent.h"
#include "PlayerStatusComponent.h"
#include "../Orb/OrbActor.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerComponent/SkillGaugeComponent.h"
#include "PlayerComponent/WeaponComponent.h"
#include "../HitStopComponent.h"
#include "HitReactionComponent.h"
#include "../Component/UHitReactionBaseComponent.h"
#include "OtogiAction/UI/PlayerHPWidget.h"
#include "OtogiAction/UI/SkillGaugeWidget.h"
#include "OtogiAction/UI/SkillCircle.h"
#include "OtogiAction/GameFlow/Actor/tutorialActor.h"
#include"PlayerDeathComponent.h"
#include "../Component/Audio/BGMManager.h"
#include "Components/SceneComponent.h"
#include "../UI/TargetLockWidget.h"
#include "../OtogiActionGameModeBase.h"
#include "../GameFlow/Checkpoint/CheckpointManager.h"
#include "GameFramework/CharacterMovementComponent.h"

//コンストラクタ
APlayerCharacter::APlayerCharacter()
{
 	//毎フレーム、このクラスのTick()を呼ぶかどうかを決めるフラグ
	//オフにする
	PrimaryActorTick.bCanEverTick = true;

	TargetLockWidget = nullptr;

	// デフォルトプレイヤーとして設定
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	m_SpringArmComp =CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));

	m_SpringArmComp->SetupAttachment(RootComponent);

	m_CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));

	m_CameraComp->SetupAttachment(m_SpringArmComp);

	m_CameraComp->bUsePawnControlRotation = false;

	m_CameraComp->SetRelativeLocation(FVector::ZeroVector);
	m_CameraComp->SetRelativeRotation(FRotator::ZeroRotator);

	if (m_SpringArmComp)
	{
		// Playerの回転から完全に独立
		m_SpringArmComp->SetUsingAbsoluteRotation(true);

		m_SpringArmComp->TargetArmLength = 400.0f;

		m_SpringArmComp->bDoCollisionTest = false;

		// Camera Lag
		m_SpringArmComp->bEnableCameraLag = true;
		m_SpringArmComp->CameraLagSpeed = 1000.0f;

		// Rotation Lag
		m_SpringArmComp->bEnableCameraRotationLag = true;
		m_SpringArmComp->CameraRotationLagSpeed = 10.0f;

		// Controllerから回転をもらわない
		m_SpringArmComp->bUsePawnControlRotation = false;

		// 親の回転を継承しない
		m_SpringArmComp->bInheritPitch = false;
		m_SpringArmComp->bInheritYaw = false;
		m_SpringArmComp->bInheritRoll = false;
	}

	//AbilitySystem
	AbilitySystemComp = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));

	//キャラクター移動コンポーネント生成
	MovementCharaComp = CreateDefaultSubobject<UMoveComponent>(TEXT("MoveComp"));

	//カメラ操作コンポーネント生成
	MovementCameraComp = CreateDefaultSubobject<UMoveCameraComponent>(TEXT("CameraComp"));

	//カメラシステムコンポーネントを作成
	CameraSystemComp = CreateDefaultSubobject<UCameraSystemComponent>(TEXT("CameraSystemComp"));

	//回避コンポーネント生成
	PlayerDodgeComp = CreateDefaultSubobject<UPlayerDodgeComponent>(TEXT("DodgeComp"));


	//通常攻撃コンポーネント生成
	NormalCombo = CreateDefaultSubobject<UNormalComboAttackComponent>(TEXT("NormalAtComp"));

	//強攻撃コンポーネント生成
	StrongAttackComp = CreateDefaultSubobject<UStrongAttackComponent>(TEXT("SAttackComp"));

	IaiAttackComp = CreateDefaultSubobject<UIaiAttackComponent>(TEXT("IAttackComp"));

	//ターゲットコンポーネント
	TargetComp = CreateDefaultSubobject<UPlayerTargetComponent>(TEXT("TargetComp"));

	//スキルコンポーネントの生成
	SkillComp = CreateDefaultSubobject<USkillComponent>(TEXT("SkillComp"));

	//AttackCollisionComponentの生成
	CollisionComp = CreateDefaultSubobject<USphereCollisionComponent>(TEXT("CollisionComp"));

	//Statusコンポーネント生成
	StatusComp = CreateDefaultSubobject<UPlayerStatusComponent>(TEXT("StatusComp"));

	//スキルゲージコンポーネント
	GaugeComp = CreateDefaultSubobject<USkillGaugeComponent>(TEXT("GaugeComp"));

	//武器コンポーネント
	WeaponComp = CreateDefaultSubobject<UWeaponComponent>(TEXT("WeaponComp"));

	//ヒットストップコンポーネント
	HitStopComp = CreateDefaultSubobject<UHitStopComponent>(TEXT("HitStopComp"));

	//ヒットリアクションコンポーネント
	HitReactionComp = CreateDefaultSubobject<UHitReactionComponent>(TEXT("HitReactionComp"));
	//Audioコンポーネント
	CharacterAudioComponent =CreateDefaultSubobject<UCharacterAudioComponent>(TEXT("CharacterAudioComponent"));
	
	//デッドコンポーネント
	DeathComp = CreateDefaultSubobject<UPlayerDeathComponent>(TEXT("DeathComp"));

	//サウンドコンポーネント
	SoundMngComp = CreateDefaultSubobject<USoundManagerComponent>(TEXT("SoundComp"));
}

//ゲームが始まったときに生成
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	//カメラコンポーネントにターゲットを渡す
	if (MovementCameraComp && TargetComp)
	{
		MovementCameraComp->SetTargetComponent(TargetComp);
	}

	

	if (CameraSystemComp)
	{
		CameraSystemComp->SetMoveCameraComponent(MovementCameraComp);

		CameraSystemComp->SetTargetComponent(TargetComp);

	}

	// Enhanced Input のマッピングコンテキストを追加
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	//SkillComponentに自分のASCを渡す
	if (SkillComp && GetAbilitySystemComponent())
	{
		SkillComp->RegisterAbilities(GetAbilitySystemComponent());
	}

	//ステータスコンポーネントからの通知によってハンドル関数につなげる
	if (StatusComp)
	{
		StatusComp->OnDamaged.AddDynamic(this, &APlayerCharacter::HandleDamaged);
	}

	//statusコンポーネントから死亡通知を受け取る
	if (StatusComp)
	{
		StatusComp->OnDead.AddDynamic(this, &APlayerCharacter::OnDeath);
	}

	// 現在のレベル名取得
	//FString LevelName = GetWorld()->GetMapName();

	// OtogiKantrikyokuではUIを出さない
	//bool bShowUI = !LevelName.Contains(TEXT("OtogiKantrikyoku"));


	//PlayerのHP表示
	if (PlayerHPWidgetClass)
	{
		PlayerHPWidget = CreateWidget<UPlayerHPWidget>(
			GetWorld(),
			PlayerHPWidgetClass);

		if (PlayerHPWidget)
		{
			PlayerHPWidget->AddToViewport();

			PlayerHPWidget->SetHPPercent(
				StatusComp->GetCurrentHP() /
				StatusComp->GetMaxHP());
		}
	}


	//SkillGauge表示
	if (SkillGaugeWidgetClass)
	{
		SkillGaugeWidget = CreateWidget<USkillGaugeWidget>(
			GetWorld(),
			SkillGaugeWidgetClass);

		if (SkillGaugeWidget)
		{
			SkillGaugeWidget->AddToViewport();

			SkillGaugeWidget->SetGaugePercent(
				GaugeComp->GetGaugeRatio());
		}
		// ゲージ変更時にUIを更新
		if (GaugeComp)
		{
			GaugeComp->OnSkillGaugeChanged.AddDynamic(
				this,
				&APlayerCharacter::UpdateSkillGaugeUI
			);
		}
	}


	//SkillCircle表示
	if (SkillCircleClass)
	{
		SkillCircle = CreateWidget<USkillCircle>(
			GetWorld(),
			SkillCircleClass);

		if (SkillCircle)
		{
			SkillCircle->AddToViewport();
			SkillCircle->SetMenuOpen(false);
		}
	}	
	if (StatusComp)
	{
		StatusComp->OnDamaged.AddDynamic(this, &APlayerCharacter::OnPlayerDamaged);
		PreviousHP = StatusComp->GetMaxHP();
	}

	//ターゲットウィジェット表示
	if (TargetLockWidgetClass)
	{
		TargetLockWidget = CreateWidget<UTargetLockWidget>(GetWorld(),TargetLockWidgetClass);

		if (TargetLockWidget)
		{
			TargetLockWidget->AddToViewport();

			TargetLockWidget->ClearTarget();

			UE_LOG(LogTemp,Warning,TEXT("TargetLockWidget : Create Success"));
		}
		else
		{
			UE_LOG(LogTemp,Error,TEXT("TargetLockWidget : Create Failed"));
		}
	}
	else
	{
		UE_LOG(	LogTemp,Error,TEXT("TargetLockWidgetClass : NULL"));
	}
	bWasTargeting = false;
	PreviousTargetActor = nullptr;
}

//毎フレーム処理
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CameraSystemComp)
	{
		const bool bIsTargeting = CameraSystemComp->IsTargeting();
		AActor* CurrentTargetActor = CameraSystemComp->GetCurrentTarget();

		// ターゲット中
		if (bIsTargeting)
		{
			// ターゲット開始
			if (!bWasTargeting)
			{
				if (TargetLockWidget && IsValid(CurrentTargetActor))
				{
					TargetLockWidget->ClearTarget();
					TargetLockWidget->SetTarget(CurrentTargetActor);
				}
			}
			// ターゲット変更
			else if (CurrentTargetActor != PreviousTargetActor)
			{
				if (TargetLockWidget)
				{
					TargetLockWidget->ClearTarget();

					if (IsValid(CurrentTargetActor))
					{
						TargetLockWidget->SetTarget(CurrentTargetActor);
					}
				}
			}
		}
		else
		{
			// ターゲット解除
			if (bWasTargeting)
			{
				if (TargetLockWidget)
				{
					TargetLockWidget->ClearTarget();
				}
			}

			//リセット
			PreviousTargetActor = nullptr;
		}

		// 次フレーム用
		if (bIsTargeting)
		{
			PreviousTargetActor = CurrentTargetActor;
		}

		bWasTargeting = bIsTargeting;
	}
}

//入力インプット
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 入力アクションをバインドする
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//キャラとカメラの移動
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::OnCharacterMovement);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::OnCameraMovement);;
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &APlayerCharacter::OnPlayerDodge);
		// カメラリセンター
		if (CameraRecenterAction)
		{
			EnhancedInputComponent->BindAction(CameraRecenterAction,ETriggerEvent::Started,this,&APlayerCharacter::OnCameraRecenter);
		}

		//通常攻撃
		EnhancedInputComponent->BindAction(NormalAttackAction, ETriggerEvent::Started, this, &APlayerCharacter::OnNormalCombo);
		//強攻撃
		EnhancedInputComponent->BindAction(SAttackAction, ETriggerEvent::Started, this, &APlayerCharacter::OnStrongAttack);
		//居合攻撃	
		EnhancedInputComponent->BindAction(IaiAttackAction, ETriggerEvent::Started, this, &APlayerCharacter::OnIaiAttack);

		EnhancedInputComponent->BindAction(IaiAttackAction, ETriggerEvent::Completed, this, &APlayerCharacter::OnIaiAttack);

		//スキルの切り替え
		//EnhancedInputComponent->BindAction(SwitchSkillGroup, ETriggerEvent::Started, this, &APlayerCharacter::OnSwitchSkillGroup);
		//スキルの発動四つ
		EnhancedInputComponent->BindAction(ExcuteSkill1, ETriggerEvent::Started, this, &APlayerCharacter::OnSkill1Pressed);

		// スキルメニューを開く・閉じる
		EnhancedInputComponent->BindAction(OpenSkillMenuAction,ETriggerEvent::Started,this,&APlayerCharacter::OnSkillMenuStarted);
		EnhancedInputComponent->BindAction(OpenSkillMenuAction,ETriggerEvent::Completed,this,&APlayerCharacter::OnSkillMenuCompleted);
		EnhancedInputComponent->BindAction(OpenSkillMenuAction,ETriggerEvent::Canceled,this,&APlayerCharacter::OnSkillMenuCompleted);
		// 右スティックでスキルを選択
		EnhancedInputComponent->BindAction(SkillSelectAction,ETriggerEvent::Triggered,this,&APlayerCharacter::OnSkillMenuAxis);


		//オーブ吸う
		EnhancedInputComponent->BindAction(AbsorbAction, ETriggerEvent::Started, this, &APlayerCharacter::OnAbsorb);

		//ターゲット
		EnhancedInputComponent->BindAction(TargetInput, ETriggerEvent::Started, this, &APlayerCharacter::OnTarget);

		//ターゲットチェンジ
		EnhancedInputComponent->BindAction(TargetChangeAction,ETriggerEvent::Started,this,&APlayerCharacter::TargetChangeInput);
		
		//デバッグ用ターゲットコンプリート関数
		EnhancedInputComponent->BindAction(
			TargetChangeAction,
			ETriggerEvent::Completed,
			this,
			&APlayerCharacter::TargetChangeCompleted
		);
	}

}

UAbilitySystemComponent* APlayerCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComp;
}

//キャラクター移動
void APlayerCharacter::OnCharacterMovement(const FInputActionValue& Value)
{
	// ダウン中なら移動入力を完全に無視する
	if (HitReactionComp &&(HitReactionComp->IsStunned() ||(Cast<UHitReactionComponent>(HitReactionComp) &&Cast<UHitReactionComponent>(HitReactionComp)->IsGuardStunned())))
	{
		return;
	}

	// スティックの傾きの軸を取得
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (MovementCharaComp)
	{
		// 傾きの角度を取得
		float CalculatedRatio = MovementVector.Size();

		// 入力量に応じた移動速度に変更
		MovementCharaComp->UpdateMovementSpeed(CalculatedRatio);

		// 移動処理を呼び出す
		MovementCharaComp->MoveForword(MovementVector.Y);
		MovementCharaComp->MoveRight(MovementVector.X);
	}
}

//カメラ操作
void APlayerCharacter::OnCameraMovement(const FInputActionValue& Value)
{
	//スキルメニュー表示中はカメラを動かさない
	if (bIsSkillMenuOpen)
	{
		return;
	}

	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (CameraSystemComp)
	{
		CameraSystemComp->CameraMove(LookAxisVector);
	}
}
void APlayerCharacter::OnCameraRecenter()
{
	//スキルメニュー表示中・死亡中は無効
	if (bIsSkillMenuOpen || bIsDead) return;

	if (CameraSystemComp)
	{
		CameraSystemComp->RequestCameraRecenter();
	}
}

//回避(髙山)
void APlayerCharacter::OnPlayerDodge(const FInputActionValue& Value)
{
	//盾スタン中は回避・起き上がりを禁止
	UHitReactionComponent* PlayerHitReaction =Cast<UHitReactionComponent>(HitReactionComp);

	if (PlayerHitReaction && PlayerHitReaction->IsGuardStunned())
	{
		return;
	}

	//ダウン中にボタンで起き上がる
	if (HitReactionComp && (HitReactionComp->IsStunned() ||(Cast<UHitReactionComponent>(HitReactionComp) &&Cast<UHitReactionComponent>(HitReactionComp)->IsGuardStunned())))
	{
		if (UHitReactionComponent* PlayerHitComp = Cast<UHitReactionComponent>(HitReactionComp))
		{
			PlayerHitComp->RequestGetUp();
		}
		return;
	}

	
	//回避コンポーネントがあったら
	if (PlayerDodgeComp)
	{
		//コンポーネントの処理実行
		PlayerDodgeComp->ExecuteAbility();
	}

}       

//
void APlayerCharacter::OnNormalCombo(const FInputActionValue& Value)
{
	//ダウン中なら移動入力を完全に無視する
	if (HitReactionComp && (HitReactionComp->IsStunned() ||(Cast<UHitReactionComponent>(HitReactionComp) &&Cast<UHitReactionComponent>(HitReactionComp)->IsGuardStunned())))
	{
		return;
	}

	//通常攻撃コンポーネントがあったら
	if (NormalCombo)
	{
		//コンポーネントの処理実行
		NormalCombo->ExecuteNormalAttackAbility();

	}
}

void APlayerCharacter::OnStrongAttack()
{
	//ダウン中にボタンで起き上がる
	if (HitReactionComp && (HitReactionComp->IsStunned() ||(Cast<UHitReactionComponent>(HitReactionComp) &&Cast<UHitReactionComponent>(HitReactionComp)->IsGuardStunned())))
	{
		return;
	}

	//強攻撃コンポーネントがあったら
	if (StrongAttackComp)
	{
		StrongAttackComp->ExecuteStrongAttackAbility();
	}
}

void APlayerCharacter::OnIaiAttack()
{
	//ダウン中にボタンで起き上がる
	if (HitReactionComp && (HitReactionComp->IsStunned() ||(Cast<UHitReactionComponent>(HitReactionComp) &&Cast<UHitReactionComponent>(HitReactionComp)->IsGuardStunned())))
	{
		return;
	}

	//居合攻撃コンポーネントがあったら
	if (IaiAttackComp)
	{
		IaiAttackComp->ExecuteIaiAttackAbility();
	}
}

//スキル群の切り替え
/*void APlayerCharacter::OnSwitchSkillGroup(const FInputActionValue& Value)
{
	if (SkillComp)
	{
		float AxsisValue = Value.Get<float>();

		int32 Direction = AxsisValue > 0.f ? 1 : -1;

		//スキル選択を変更
		SkillComp->SwitchSkillGroup(Direction);

		if (m_SkillChangeSound)
		{
			SoundMngComp->PlaySound(m_SkillChangeSound);
		}

		//CIrcleを回す
		if (SkillCircle)
		{
			SkillCircle->UpdateSkillCircle(
				SkillComp->GetCurrentGroupPointer()
			);
		}

		//チュートリアルを次へ進める
		ATutorialActor* TutorialManager =
			Cast<ATutorialActor>(
				UGameplayStatics::GetActorOfClass(
					GetWorld(),
					ATutorialActor::StaticClass()));

		if (TutorialManager)
		{
			TutorialManager->CompleteStep(4);
		}
	}
}*/
//スキルの発動
void APlayerCharacter::OnSkill1Pressed()
{
	UE_LOG(LogTemp, Warning, TEXT("★ PlayerCharacter: OnSkill1Pressed 実行!"));

	if (SkillComp)
	{
		SkillComp->RequestSkillTrigger(0);
	}
}

// スキルメニューを開く
void APlayerCharacter::OnSkillMenuStarted(const FInputActionValue& Value)
{
	bIsSkillMenuOpen = true;

	if (CameraSystemComp)
	{
		CameraSystemComp->SetCameraRecenterSuspended(true);
	}

	if (SkillComp)
	{
		SelectedSkillIndex = SkillComp->GetCurrentGroupPointer();
	}

	if (SkillCircle)
	{
		SkillCircle->SetMenuOpen(true);
		SkillCircle->UpdateSkillCircle(SelectedSkillIndex);
	}
}

//ボタンを離したらスキルを決定
void APlayerCharacter::OnSkillMenuCompleted(const FInputActionValue& Value)
{
	bIsSkillMenuOpen = false;

	if (CameraSystemComp && !bIsDead)
	{
		CameraSystemComp->SetCameraRecenterSuspended(false);
	}

	if (SkillComp && SelectedSkillIndex >= 0)
	{
		SkillComp->SelectSkillGroup(SelectedSkillIndex);
	}

	if (SkillCircle)
	{
		SkillCircle->SetMenuOpen(false);
	}
}
//右スティックでスキルを選択
void APlayerCharacter::OnSkillMenuAxis(const FInputActionValue& Value)
{
	if (!bIsSkillMenuOpen)
	{
		return;
	}

	//右スティックの入力値を取得
	FVector2D StickValue = Value.Get<FVector2D>();

	UE_LOG(LogTemp, Warning,TEXT("RightStick X=%f / Y=%f"),StickValue.X,StickValue.Y);

	//スティックを十分に倒していない場合
	if (StickValue.Size() < 0.5f)
	{
		return;
	}

	int32 NewIndex = -1;

	//左右判定
	if (FMath::Abs(StickValue.X) > FMath::Abs(StickValue.Y))
	{
		if (StickValue.X < 0.0f)
		{
			//左：かぐや
			NewIndex = 1; 
		}
		else
		{
			//右：浦島
			NewIndex = 2; 
		}
	}
	//上下判定
	else
	{
		if (StickValue.Y < 0.0f)
		{
			//上：金太郎
			NewIndex = 0; 
		}
		else
		{
			return; 
		}
	}

	if (SelectedSkillIndex == NewIndex)
	{
		return;
	}

	SelectedSkillIndex = NewIndex;

	if (SkillCircle)
	{
		SkillCircle->UpdateSkillCircle(SelectedSkillIndex);
	}
}

void APlayerCharacter::OnAbsorb()
{
	UE_LOG(LogTemp, Warning, TEXT("Absorb Button Pressed"));

	// レベル内にあるOrbを格納する配列
	TArray<AActor*> Orbs;

	// レベル内に存在する全てのOrbActorを取得
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		AOrbActor::StaticClass(),
		Orbs);

	// 取得したOrbを1つずつ処理する
	for (AActor* Actor : Orbs)
	{
		// AActorをAOrbActorへ変換
		AOrbActor* Orb = Cast<AOrbActor>(Actor);

		// Orbでなければ次へ
		if (!Orb)
		{
			continue;
		}

		// PlayerとOrbとの距離を計算
		float Distance = FVector::Dist(
			GetActorLocation(),
			Orb->GetActorLocation());

		// 吸い込み範囲(1000)以内なら
		if (Distance <= 1000.f)
		{
			// OrbにPlayerを目標として設定し、吸い込み状態にする
			Orb->StartAbsorb(this);

			// Orb吸収のチュートリアルをクリア
			TArray<AActor*> TutorialActors;
			UGameplayStatics::GetAllActorsOfClass(
				GetWorld(),
				ATutorialActor::StaticClass(),
				TutorialActors);

			if (TutorialActors.Num() > 0)
			{
				ATutorialActor* TutorialManager =
					Cast<ATutorialActor>(TutorialActors[0]);

				if (TutorialManager)
				{
					TutorialManager->CompleteStep(2);
				}
			}

		}
	}
}

void APlayerCharacter::OnTarget()
{
	if (!CameraSystemComp)
	{
		return;
	}

	CameraSystemComp->ToggleTargetLock();
}

void APlayerCharacter::TargetChangeInput(const FInputActionValue& Value)
{
	FVector2D InputValue = Value.Get<FVector2D>();

	if (InputValue.SizeSquared() < 0.01f)return;

	if (CameraSystemComp)
	{
		CameraSystemComp->TargetChange(InputValue);
	}
}

void APlayerCharacter::TargetChangeCompleted(const FInputActionValue& Value)
{
	const FVector2D InputValue = Value.Get<FVector2D>();

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("TargetChange Completed : X=%f Y=%f"),
		InputValue.X,
		InputValue.Y
	);
}

//ステータスコンポーネントからのヒット通知で呼ばれるリアクション関数
void APlayerCharacter::HandleDamaged(float NewHP)
{
	//// 死亡している場合はリアクションを処理しない
	//if (StatusComp && StatusComp->IsDead()) return;

	//if (HitReactionComp && StatusComp)
	//{
	//	//ダメージ量
	//	float DamageAmount = PreviousHP - NewHP;

	//	//最新HPを前回のHPとして保存
	//	PreviousHP = NewHP;

	//	if (DamageAmount > 0.f)
	//	{
	//		HitReactionComp->PlayHitReaction(DamageAmount);
	//	}
	//}
}
//げんざいHPをUIに表示
void APlayerCharacter::OnPlayerDamaged(float CurrentHP)
{
	if (PlayerHPWidget && StatusComp)
	{
		PlayerHPWidget->SetHPPercent(
			CurrentHP / StatusComp->GetMaxHP());
	}
}
//現在のSkillGaugeをUIに表示
void APlayerCharacter::UpdateSkillGaugeUI()
{
	if (SkillGaugeWidget && GaugeComp)
	{
		SkillGaugeWidget->SetGaugePercent(
			GaugeComp->GetGaugeRatio());
	}
}

float APlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	//ジャスト回避時のtag
	FGameplayTag InvincibleTag = FGameplayTag::RequestGameplayTag(FName("Invincible"));

	//死んでいたらリターン
	if (bIsDead)return 0.f;

	if (AbilitySystemComp->HasMatchingGameplayTag(InvincibleTag))
	{
		//UE_LOG(LogTemp, Warning, TEXT("ddyyy"));
		//return 0.f;
	}

	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (ActualDamage <= 0.f || !StatusComp) return 0.f;

	// StatusComp の TakeDamage 内で HP <= 0 になると、自動的に OnDead.Broadcast() ? OnDeath() が呼ばれる！
	const float AppliedDamage = StatusComp->TakeDamage(ActualDamage);

	//死亡していない（生きている）場合のみ、被弾リアクションを再生する
		// ※ StatusComp->TakeDamage() の中で死亡した場合、すでに OnDeath() が走って bIsDead = true になっているため、ここを回避できます！
	if (!bIsDead && AppliedDamage > 0.f)
	{
		if (HitReactionComp)
		{
			HitReactionComp->PlayHitReaction(AppliedDamage);
		}
	}

	//戻り値を忘れずに返す
	return AppliedDamage;
}

void APlayerCharacter::OnDeath()
{
	if (bIsDead) return;
	bIsDead = true;

	if (CameraSystemComp)
	{
		CameraSystemComp->SetCameraRecenterSuspended(true);
	}
	
	//UIのリセット
	if (SkillCircle)
	{
		SkillCircle->RemoveFromParent();
		SkillCircle = nullptr;
	}

	if (SkillGaugeWidget)
	{
		SkillGaugeWidget->RemoveFromParent();
		SkillGaugeWidget = nullptr;
	}

	if (PlayerHPWidget)
	{
		PlayerHPWidget->RemoveFromParent();
		PlayerHPWidget = nullptr;
	}

	if (TargetLockWidget)
	{
		TargetLockWidget->RemoveFromParent();
		TargetLockWidget = nullptr;
	}

	// 入力を止める
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DisableInput(PC);
	}

	//// 移動を止める
	//if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	//{
	//	MoveComp->StopMovementImmediately();
	//	MoveComp->DisableMovement();
	//}

	// 3. 死亡コンポーネントの処理を開始
	if (DeathComp)
	{
		DeathComp->Dead();
	}
}

void APlayerCharacter::DebugReturnToCheckpoint()
{
#if !UE_BUILD_SHIPPING

	// GameModeの取得
	AOtogiActionGameModeBase* GM =
		GetWorld()->GetAuthGameMode<AOtogiActionGameModeBase>();

	if (!GM) return;

	// CheckpointManagerの取得
	ACheckPointManager* Manager =
		GM->GetCheckPointManager();

	if (!IsValid(Manager)) return;

	// チェックポイントの存在確認
	if (!Manager->HasCheckPoint()) return;

	// リスポーン座標の取得
	const FTransform RespawnTransform =
		Manager->GetRespawnTransform();

	// チェックポイントへ移動
	if (TeleportTo(
		RespawnTransform.GetLocation(),
		RespawnTransform.Rotator()))
	{
		// 移動速度のリセット
		GetCharacterMovement()->StopMovementImmediately();

		}

#endif
}

