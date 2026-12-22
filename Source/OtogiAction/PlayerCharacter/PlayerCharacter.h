// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "AbilitySystemInterface.h"
#include "OtogiAction/Component/Audio/CharacterAudioComponent.h"
#include "Blueprint/UserWidget.h"
#include "PlayerCharacter.generated.h"

//前方宣言
//GAS
class UAbilitySystemComponent;

//camera
class USpringArmComponent;
class UCameraComponent;
class UCameraSystemComponent;

//move
class UMoveComponent;
class UMoveCameraComponent;

//Input
class UInputMappingContext;
class UInputAction;

//action
class UPlayerDodgeComponent;		//回避を実行するクラス(髙山)
class UNormalComboAttackComponent;		//通常攻撃を実行するクラス(髙山)
class UPlayerTargetComponent;
class UStrongAttackComponent;		//強攻撃を実行するクラス(髙山)
class UIaiAttackComponent;			//居合攻撃を実行するクラス(髙山)
class UWeaponComponent;

//skill
class USkillComponent;
class USkillGaugeComponent;

//colliison
class UAttackCollisionComponent;
class USphereCollisionComponent;

//Status
class UUHitReactionBaseComponent;
class UPlayerStatusComponent;
class UHitStopComponent;
class UPlayerDeathComponent;

//UI
class UPlayerHPWidget;
class USkillGaugeWidget;
class USkillCircle;
class UTargetLockWidget;

//Sound
class USoundManagerComponent;
class USoundBase;

UCLASS()
class OTOGIACTION_API APlayerCharacter : public ACharacter , public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	//コンストラクタ
	APlayerCharacter();

protected:
	//ゲームが始まったときに呼ばれる
	virtual void BeginPlay() override;

public:	
	//毎フレームよばれる
	virtual void Tick(float DeltaTime) override;

	//インプットバインド設定
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//外部からコンポーネントを触るため野ゲッター
	FORCEINLINE UMoveComponent* GetCustomMovementComponent() const { return MovementCharaComp; }
	FORCEINLINE UMoveCameraComponent* GetCustomCameraComponent() const { return MovementCameraComp; }
	FORCEINLINE UCameraSystemComponent* GetCameraSystemComponent() const { return CameraSystemComp; }

	//AbilitySystemInterfaceのゲッター関数
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	//武器のクラスを外部に渡すゲッター関数
	UFUNCTION(BlueprintCallable, Category = "Components")
	UWeaponComponent* GetWeaponComponent() const { return WeaponComp; }

	//ヒットストップを外部から取得できるようにするゲッター関数
	UHitStopComponent* GetHitStopComponent() const { return HitStopComp; }
	//スキルゲージをUIに表示
	UFUNCTION()
	void UpdateSkillGaugeUI();
	
	UFUNCTION()
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	//死亡処理
	UFUNCTION()
	virtual void OnDeath();

	//デバッグ用チェックポイント戻りマッスル
	UFUNCTION(BlueprintCallable, Category = "Debug|Checkpoint")
	void DebugReturnToCheckpoint();

public:
	//Soundのセット
	//スキル変更サウンド
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	TObjectPtr<USoundBase> m_SkillChangeSound;

private:
	//スプリングアームコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* m_SpringArmComp;
	//カメラコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* m_CameraComp;

	//AbilitySystemコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
	UAbilitySystemComponent* AbilitySystemComp;

	//キャラ移動コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	UMoveComponent* MovementCharaComp;

	//カメラ操作コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UMoveCameraComponent* MovementCameraComp;

	//カメラシステムコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraSystemComponent* CameraSystemComp;

	//キャラ回避コンポーネント(髙山)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dodge", meta = (AllowPrivateAccess = "true"))
	UPlayerDodgeComponent* PlayerDodgeComp;

	//通常攻撃コンポーネント(髙山)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NormalAttack", meta = (AllowPrivateAccess = "true"))
	UNormalComboAttackComponent* NormalCombo;

	//強攻撃コンポーネント(髙山)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "StrongAttack", meta = (AllowPrivateAccess = "true"))
	UStrongAttackComponent* StrongAttackComp;

	//居合攻撃component(髙山)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IaiAttack", meta = (AllowPrivateAccess = "true"))
	UIaiAttackComponent* IaiAttackComp;



	//スキルコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill", meta = (AllowPrivateAccess = "true"))
	USkillComponent* SkillComp;

	//ターゲットコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Target", meta = (AllowPrivateAccess = "true"))
	UPlayerTargetComponent* TargetComp;

	//ターゲットコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill", meta = (AllowPrivateAccess = "true"))
	USphereCollisionComponent* CollisionComp;

	//ステータスコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status", meta = (AllowPrivateAccess = "true"))
	UPlayerStatusComponent* StatusComp;

	//スキルゲージコンポネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill", meta = (AllowPrivateAccess = "true"))
	USkillGaugeComponent* GaugeComp;

	//武器こんぽーねんと
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	UWeaponComponent* WeaponComp;

	//ヒットストップコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HitStop", meta = (AllowPrivateAccess = "true"))
	UHitStopComponent* HitStopComp;

	//被ダメージコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HitReaction", meta = (AllowPrivateAccess = "true"))
	UUHitReactionBaseComponent* HitReactionComp;

	//Audioコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio", meta = (AllowPrivateAccess = "true"))
	UCharacterAudioComponent* CharacterAudioComponent;

	//死亡コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dead",meta = (AllowPrivateAccess = "true"))
	UPlayerDeathComponent* DeathComp;

	//サウンドコンポーネント
	//死亡コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USoundManagerComponent> SoundMngComp;

	//HPWidget
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UUserWidget> PlayerHPWidgetClass;

	////ターゲット
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Target", meta = (AllowPrivateAccess = "true"))
	//UPlayerTargetComponent* TargetComp;

	UPROPERTY()
	UPlayerHPWidget* PlayerHPWidget;

	UFUNCTION()
	void OnPlayerDamaged(float CurrentHP);

	//Skillげーぃ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UUserWidget> SkillGaugeWidgetClass;

	UPROPERTY()
	USkillGaugeWidget* SkillGaugeWidget;

	//SKillCircle
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf < USkillCircle > SkillCircleClass;

	UPROPERTY()
	USkillCircle* SkillCircle;

	//スキル選択ボタン
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* OpenSkillMenuAction;

	//ターゲットロックUI
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Target|UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UTargetLockWidget> TargetLockWidgetClass;

	//生成されたターゲットロックUI
	UPROPERTY()
	UTargetLockWidget* TargetLockWidget;

	//前フレームのターゲット状態
	bool bWasTargeting = false;

	//ターゲットしている敵を取得
	UPROPERTY()
	AActor* PreviousTargetActor = nullptr;


	//-------------------------
	//Enhanced Input 設定
	//-------------------------

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Input",meta = (AllowPrivateAccess = "true"))
	UInputAction* CameraRecenterAction;

	//回避のインプットアクション(髙山)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* DodgeAction;

	//通常攻撃のインプットアクション(髙山)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* NormalAttackAction;

	//強攻撃のインプットアクション(髙山)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* SAttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* IaiAttackAction;


		
	//スキル選択
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* SwitchSkillGroup;

	//スキル発動
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* ExcuteSkill1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input",meta = (AllowPrivateAccess = "true"))
	UInputAction* SkillSelectAction;

	//オーブ吸う
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* AbsorbAction;

	//ターゲット
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* TargetInput;

	//ターゲット変更
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* TargetChangeAction;


	//げんざいのHP 
	float PreviousHP;

	//死亡しているか否か
	bool bIsDead = false;

	// スキルメニューを開いているか
	bool bIsSkillMenuOpen = false;

	// スキルメニューの入力
	void OnSkillMenuStarted(const FInputActionValue& Value);
	void OnSkillMenuCompleted(const FInputActionValue& Value);

	// 現在選択しているスキル番号
	int32 SelectedSkillIndex = -1;

	// 右スティックでスキルを選択
	void OnSkillMenuAxis(const FInputActionValue& Value);

protected:
	//入力イベント発生時に実行される内部関数
	void OnCharacterMovement(const FInputActionValue& Value);
	void OnCameraMovement(const FInputActionValue& Value);
	// カメラリセンターボタン
	void OnCameraRecenter();

	void OnPlayerDodge(const FInputActionValue& Value);		//(髙山)
	void OnNormalCombo(const FInputActionValue& Value);	//(髙山)
	void OnStrongAttack();									//(髙山)
	void OnIaiAttack();										//(髙山)

	TObjectPtr<UPlayerDodgeComponent>DodgeComponent;
	//void OnSwitchSkillGroup(const FInputActionValue& Value);
	void OnSkill1Pressed();
	void OnSkill2Pressed();
	void OnSkill3Pressed();
	void OnSkill4Pressed();

	void OnAbsorb();

	//ターゲット
	void OnTarget();

	//ターゲット中の変更
	void TargetChangeInput(const FInputActionValue& Value);

	//デバッグ用関数
	void TargetChangeCompleted(const FInputActionValue& Value);

	//ハンドル関数
	UFUNCTION()
	void HandleDamaged(float NewHP);


};
