// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Components/TimelineComponent.h"
#include "Weapons.h"
#include "UltraKill_LikeCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;
class UCurveFloat;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AUltraKill_LikeCharacter : public ACharacter
{
	GENERATED_BODY()
	AUltraKill_LikeCharacter();
	virtual void Tick(float DeltaSeconds) override;
	/** Pawn mesh: 1st person view (arms; seen only by self) */
	UPROPERTY(VisibleDefaultsOnly, Category=Mesh)
	USkeletalMeshComponent* Mesh1P;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* JumpAction;
	

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY()
	AWeapons* Weapon;

public:
	
	/** Returns Mesh1P subobject **/
	USkeletalMeshComponent* GetMesh1P() const { return Mesh1P; }
	/** Returns FirstPersonCameraComponent subobject **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	
	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	/** Bool for AnimBP to switch to another animation set */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	UChildActorComponent* ChildActorWeapon;

	/** Getter for the bool */
	UFUNCTION(BlueprintCallable, Category = Weapon)
	bool GetHasRifle();

	/** Dash Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* DashAction;

	/** Slide Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* SlideAction;

	UPROPERTY(BlueprintReadWrite,EditAnywhere,Category=Slide)
	UCurveFloat* SlidingCurve = nullptr;
	bool bWantWallJump;

	/** Fire Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* _FireAction;

protected:
	virtual void BeginPlay();
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	FVector MuzzleOffset;
 
#pragma region Dash
	UPROPERTY(EditAnywhere,Category=Dash)
	float _dash_ForwardForce;
	UPROPERTY(VisibleAnywhere,Category=Dash)
	float _dash_UpForce;
	bool bCanDash;
	FTimerHandle DashTimerHandle;
	FTimerHandle DecelTimerHandle;

	void DashReset();
	void DecelReset();
	float CheckAngleY();
	/** Called for dashing input */
	void Dash(const FInputActionValue& Value);
#pragma endregion Dash

#pragma region slide
	UPROPERTY(EditAnywhere,Category=Slide)
	float _slide_ForwardForce;
	UPROPERTY(VisibleAnywhere,Category=Slide)
	float _slide_UpForce;
	UPROPERTY(EditAnywhere,Category=Slide)
	float _slideCooldown;
	UPROPERTY(EditAnywhere,Category=Slide)
	float _slideDuration;
	float DefaultCapsuleHeight;
	float DefaultCapsuleRadius;
	UPROPERTY(EditAnywhere, Category=Slide)
	float SlideHeightCapsule;
	UPROPERTY(EditAnywhere, Category=Slide)
	float SlideRadiusCapsule;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Slide)
	bool bIsSliding;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Slide)
	bool bCanSlide;
	FTimerHandle SlideTimerHandle;
	FTimerHandle SlideResetTimerHandle;
	FTimeline _crounchingTimeline;
	
	UFUNCTION()
	void CrounchUpdate(float Alpha);
	
	UFUNCTION()
	void CrounchFinished();
	void SlideTimer();
	void SlideReset();
	
	/** Called for dashing input */
	void Slide(const FInputActionValue& Value);
	void SlideEnd();
	void ResetSlideCooldown();
#pragma endregion slide

	
	FTimerHandle _actionWindow;

	void WallJumpWindow();
	void SartJump();
	
	void Landed(const FHitResult& Hit) override;
	
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	void Fire(const FInputActionValue& Value);
	
	// APawn interface
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// End of APawn interface

};

