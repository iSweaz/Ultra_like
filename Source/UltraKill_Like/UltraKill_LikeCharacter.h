// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Components/TimelineComponent.h"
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
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	bool CanJumping=true;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;


public:
	AUltraKill_LikeCharacter();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay();

public:
		
	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

	/** Bool for AnimBP to switch to another animation set */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Weapon)
	bool bHasRifle;

	/** Setter to set the bool */
	UFUNCTION(BlueprintCallable, Category = Weapon)
	void SetHasRifle(bool bNewHasRifle);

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
	

protected:

	
#pragma region Dash
	UPROPERTY(EditAnywhere,Category=Dash)
	float Dash_ForwardSpeed=1500.0f;
	UPROPERTY(VisibleAnywhere,Category=Dash)
	float Dash_UpSpeed=0.3f;
	bool bCanDash=true;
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
	float Slide_ForwardSpeed=2000.0f;
	UPROPERTY(VisibleAnywhere,Category=Slide)
	float Slide_UpSpeed=0.3f;
	UPROPERTY(EditAnywhere,Category=Slide)
	float SlideCooldown=0.0f;
	FTimeline CrounchingTimeline;
	UFUNCTION()
	void CrounchUpdate(float Alpha);
	
	UFUNCTION()
	void CrounchFinished();
	
	float DefaultCapsuleHeight=96.0f;
	UPROPERTY(EditAnywhere, Category=Slide)
	float SlideHeightCapsule=20.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Slide)
	bool bIsSliding;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Slide)
	bool bCanSlide =true;
	
	FTimerHandle SlideTimerHandle;
	FTimerHandle SlideResetTimerHandle;
	void SlideTimer();
	void SlideReset();
	
	/** Called for dashing input */
	void Slide(const FInputActionValue& Value);
	void SlideEnd();
#pragma endregion slide
	
	
	void Landed(const FHitResult& Hit) override;
	
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// End of APawn interface

public:
	/** Returns Mesh1P subobject **/
	USkeletalMeshComponent* GetMesh1P() const { return Mesh1P; }
	/** Returns FirstPersonCameraComponent subobject **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};

