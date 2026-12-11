// Copyright Epic Games, Inc. All Rights Reserved.

#include "UltraKill_LikeCharacter.h"
#include "UltraKill_LikeProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);
//////////////////////////////////////////////////////////////////////////
// AUltraKill_LikeCharacter

AUltraKill_LikeCharacter::AUltraKill_LikeCharacter()
	:
	_dash_ForwardForce(1500.0f),
	_dash_UpForce(0.3f),
	bCanDash(true),
	_slide_ForwardForce(2000.0f),
	_slide_UpForce(0.3f),
	_slideCooldown(3.0f),
	_slideDuration(0.8f),
	DefaultCapsuleHeight(96.0f),
	DefaultCapsuleRadius(55.0f),
	SlideHeightCapsule(20.0f),
	SlideRadiusCapsule(10.0f),
	bIsSliding(false),
	bWantWallJump(false),
	bCanSlide(true)	
{
	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	GetCharacterMovement()->JumpZVelocity=800.0f;
	
	
	
	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	//Mesh1P->SetRelativeRotation(FRotator(0.9f, -19.19f, 5.2f));
	Mesh1P->SetRelativeLocation(FVector(-30.f, 0.f, -150.f));


	ChildActorWeapon = CreateDefaultSubobject<UChildActorComponent>(TEXT("Weapon"));
	ChildActorWeapon->SetupAttachment(FirstPersonCameraComponent);
}


bool AUltraKill_LikeCharacter::GetHasRifle()
{
	return false;
}

void AUltraKill_LikeCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	FOnTimelineFloat ProgressUpdate;
	ProgressUpdate.BindUFunction(this,FName("CrounchUpdate"));

	FOnTimelineEvent FinishedEvent;
	FinishedEvent.BindUFunction(this,FName("CrounchFinished"));

	_crounchingTimeline.AddInterpFloat(SlidingCurve, ProgressUpdate);
	_crounchingTimeline.SetTimelineFinishedFunc(FinishedEvent);
	
	
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			
		}
	}

	Weapon = static_cast<AWeapons*>(ChildActorWeapon->GetChildActor());	

}


void AUltraKill_LikeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	_crounchingTimeline.TickTimeline(DeltaTime);
	UCapsuleComponent* Capsule = GetCapsuleComponent();
	DrawDebugCapsule(
		GetWorld(),
		Capsule->GetComponentLocation(),
		Capsule->GetScaledCapsuleHalfHeight(),
		Capsule->GetScaledCapsuleRadius(),
		Capsule->GetComponentQuat(),
		bIsSliding ? FColor::Red : FColor::Green,
		false, -1.f, 0, 2.f);
}


//////////////////////////////////////////////////////////////////////////// Input

void AUltraKill_LikeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this,&AUltraKill_LikeCharacter::SartJump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUltraKill_LikeCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUltraKill_LikeCharacter::Look);

		//Dashing
		EnhancedInputComponent->BindAction(DashAction,ETriggerEvent::Started, this, &AUltraKill_LikeCharacter::Dash);

		//Sliding
		EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Started, this, &AUltraKill_LikeCharacter::Slide);

		// if (bIsSliding)
		// EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Canceled, this, &AUltraKill_LikeCharacter::SlideEnd);
		//EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Completed, this, &AUltraKill_LikeCharacter::CrounchFinished);

		//Fire
		EnhancedInputComponent->BindAction(_FireAction,ETriggerEvent::Started, this, &AUltraKill_LikeCharacter::Fire);
		
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}



void AUltraKill_LikeCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		// add movement 
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void AUltraKill_LikeCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}

}

void AUltraKill_LikeCharacter::Fire(const FInputActionValue& Value)
{
	if (Weapon)
	{
		if (ChildActorWeapon->GetChildActorClass()==Weapon->GetClass())
		{
			
			// Get the camera transform.
			FVector CameraLocation;
			FRotator CameraRotation;
			GetActorEyesViewPoint(CameraLocation, CameraRotation);

			// Set MuzzleOffset to spawn projectiles slightly in front of the camera.
			MuzzleOffset.Set(100.0f, 0.0f, 0.0f);

			// Transform MuzzleOffset from camera space to world space.
			FVector MuzzleLocation = CameraLocation + FTransform(CameraRotation).TransformVector(MuzzleOffset);

			// Skew the aim to be slightly upwards.
			FRotator MuzzleRotation = CameraRotation;
			MuzzleRotation.Pitch += 10.0f;
			
			Weapon->Shoot(MuzzleRotation,MuzzleLocation);
			
		}
	}
	else UE_LOG(LogTemp,Log,TEXT("weapon is null"));
}



void AUltraKill_LikeCharacter::Landed(const FHitResult& Hit)
{

}


#pragma region Dash
void AUltraKill_LikeCharacter::Dash(const FInputActionValue& Value)
{
	/*GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("Rotation du personage en y : %f"), CheckAngleY()));*/

	if (bCanDash == true) // vérification de si le joueur peut dash
	{
		bCanDash = false; // empêcher le joueur de spam la touche
	
	const FVector ForwardDir = FirstPersonCameraComponent->GetForwardVector(); //récupération de la direction 
	const FVector AddForce = ForwardDir * _dash_ForwardForce  + FVector(0,0,1) * _dash_UpForce ; //Déclaration de la force de propulsion
	GetCharacterMovement()->GroundFriction = 0; //désactivation de frotement
	GetCharacterMovement()->BrakingDecelerationWalking = 1450; //réduction de la décélaration à cause du sol 
	CheckAngleY(); // vérification de l'angle  de propulsion en y pour pas envoyé le joueur dans l'espace 
	
	if (CheckAngleY() >= 60.0f) // si l'angle est supérieur ou égale à 60 degrès 
	{
		LaunchCharacter(AddForce/2,false,false); //lacement du joueur 
		
	}
	else if(CheckAngleY() >= 80.0f) // si l'angle est supérieur ou égale à 80 degrès 
	{
		LaunchCharacter(AddForce/4,false,false); //lacement du joueur 
	}
	else
	{
		LaunchCharacter(AddForce,false,false);		 //lacement du joueur 
	}	
	GetWorldTimerManager().SetTimer(DashTimerHandle, this, &AUltraKill_LikeCharacter::DashReset,3.0f,false); //activation du cooldown du dash 
	GetWorldTimerManager().SetTimer(DecelTimerHandle, this, &AUltraKill_LikeCharacter::DecelReset,1.0f,false); //activation du cooldown pour les frottement
	
	}
}


void AUltraKill_LikeCharacter::DashReset()
{
	bCanDash=true;
	GetWorldTimerManager().ClearTimer(DashTimerHandle);
}
void AUltraKill_LikeCharacter::DecelReset()
{
	GetCharacterMovement()->GroundFriction = 8;
	GetCharacterMovement()->BrakingDecelerationWalking = 2048;
}
float AUltraKill_LikeCharacter::CheckAngleY()
{
	float ActorRotation = GetFirstPersonCameraComponent()->GetComponentRotation().Pitch;
	return ActorRotation;	
}
#pragma endregion Dash

#pragma region Slide
void AUltraKill_LikeCharacter::CrounchUpdate(float Alpha)
{
	float NewHeight = FMath::Lerp(DefaultCapsuleHeight,SlideHeightCapsule,Alpha); // défini la transition de debout à accroupie
	float NewRadius = FMath::Lerp(DefaultCapsuleRadius,SlideRadiusCapsule,Alpha); // défini la transition de debout à accroupie
	GetCapsuleComponent()->SetCapsuleRadius(NewRadius); // passe la position à accroupie
	GetCapsuleComponent()->SetCapsuleHalfHeight(NewHeight); // passe la position à accroupie
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Emerald, FString::Printf(TEXT("%f"), GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("%f"), GetCapsuleComponent()->GetUnscaledCapsuleRadius()));
}

void AUltraKill_LikeCharacter::CrounchFinished()
{
}


void AUltraKill_LikeCharacter::Slide(const FInputActionValue& Value)
{
	if(!GetMovementComponent()->IsFalling() && bCanSlide)
	{
		bCanSlide =false;
		_crounchingTimeline.Play();
		const FVector ForwardDir = FirstPersonCameraComponent->GetForwardVector(); //récupération de la direction 
		const FVector AddForce = ForwardDir * _slide_ForwardForce  + FVector(0,0,1) * _slide_UpForce ; //Déclaration de la force de propulsion
		GetCharacterMovement()->GroundFriction = 0; //désactivation de frotement
		GetCharacterMovement()->BrakingDecelerationWalking = 1450; //réduction de la décélaration à cause du sol 
		bIsSliding = true ;
		LaunchCharacter(AddForce,true,false);		
		GetWorldTimerManager().SetTimer(SlideTimerHandle, this, &AUltraKill_LikeCharacter::SlideEnd,_slideDuration,false);
		GetWorldTimerManager().SetTimer(DecelTimerHandle, this, &AUltraKill_LikeCharacter::DecelReset,1.0f,false); //activation du cooldown pour les frottement
	}
}
	
void AUltraKill_LikeCharacter::SlideEnd()
{
	GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Yellow,FString::Printf(TEXT("Bool Status: %x"), bCanSlide));
	GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Red, bCanSlide ? "true" : "false");
	
	bIsSliding = false ;
	_crounchingTimeline.Reverse();
	SlideReset();
}



void AUltraKill_LikeCharacter::SlideReset()
{
	GetWorldTimerManager().SetTimer(SlideResetTimerHandle, this, &AUltraKill_LikeCharacter::ResetSlideCooldown,_slideCooldown,false);
	GetWorldTimerManager().ClearTimer(SlideTimerHandle);
}

void AUltraKill_LikeCharacter::ResetSlideCooldown()
{
	bCanSlide =true;
	GetWorldTimerManager().ClearTimer(SlideResetTimerHandle);
}
#pragma endregion Slide



void AUltraKill_LikeCharacter::SartJump()
{
	if (JumpCurrentCount != JumpMaxCount)
	{
		ACharacter::Jump();
		return;
	}
	if (!bWantWallJump)
	{
		bWantWallJump=true;
		GetWorldTimerManager().SetTimer(_actionWindow, this, &AUltraKill_LikeCharacter::WallJumpWindow,0.6f,false); 
	}
}

void AUltraKill_LikeCharacter::WallJumpWindow()
{
	bWantWallJump=false;
}


