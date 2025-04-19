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
{

	// Character doesnt have a rifle at start
	bHasRifle = false;
	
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

}

void AUltraKill_LikeCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	FOnTimelineFloat ProgressUpdate;
	ProgressUpdate.BindUFunction(this,FName("CrounchUpdate"));

	FOnTimelineEvent FinishedEvent;
	FinishedEvent.BindUFunction(this,FName("CrounchFinished"));

	CrounchingTimeline.AddInterpFloat(SlidingCurve, ProgressUpdate);
	CrounchingTimeline.SetTimelineFinishedFunc(FinishedEvent);
	
	
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			
		}
	}

}


void AUltraKill_LikeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CrounchingTimeline.TickTimeline(DeltaTime);
}


//////////////////////////////////////////////////////////////////////////// Input

void AUltraKill_LikeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUltraKill_LikeCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUltraKill_LikeCharacter::Look);

		//Dashing
		EnhancedInputComponent->BindAction(DashAction,ETriggerEvent::Started, this, &AUltraKill_LikeCharacter::Dash);

		//Sliding
		EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Started, this, &AUltraKill_LikeCharacter::Slide);
		//EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Completed, this, &AUltraKill_LikeCharacter::CrounchFinished);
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

void AUltraKill_LikeCharacter::SetHasRifle(bool bNewHasRifle)
{
	bHasRifle = bNewHasRifle;
}

bool AUltraKill_LikeCharacter::GetHasRifle()
{
	return bHasRifle;
}

void AUltraKill_LikeCharacter::Landed(const FHitResult& Hit)
{
	bCanSlide=true;
	
}


#pragma region Dash
void AUltraKill_LikeCharacter::Dash(const FInputActionValue& Value)
{
	/*GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("Rotation du personage en y : %f"), CheckAngleY()));*/

	if (bCanDash == true) // vérification de si le joueur peut dash
	{
		bCanDash = false; // empêcher le joueur de spam la touche
	
	const FVector ForwardDir = FirstPersonCameraComponent->GetForwardVector(); //récupération de la direction 
	const FVector AddForce = ForwardDir * Dash_ForwardSpeed  + FVector(0,0,1) * Dash_UpSpeed ; //Déclaration de la force de propulsion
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
	float NewHeigt = FMath::Lerp(DefaultCapsuleHeight,SlideHeightCapsule,Alpha); // défini la transition de debout à accroupie
	GetCapsuleComponent()->SetCapsuleHalfHeight(NewHeigt); // passe la position à accroupie
}

void AUltraKill_LikeCharacter::CrounchFinished()
{
}


void AUltraKill_LikeCharacter::Slide(const FInputActionValue& Value)
{
	if(!GetMovementComponent()->IsFalling())
	{
		
		CrounchingTimeline.Play();
		const FVector ForwardDir = FirstPersonCameraComponent->GetForwardVector(); //récupération de la direction 
		const FVector AddForce = ForwardDir * Slide_ForwardSpeed  + FVector(0,0,1) * Slide_UpSpeed ; //Déclaration de la force de propulsion
		GetCharacterMovement()->GroundFriction = 0; //désactivation de frotement
		GetCharacterMovement()->BrakingDecelerationWalking = 1450; //réduction de la décélaration à cause du sol 
		bIsSliding = true ;
		LaunchCharacter(AddForce,true,false);
		GetWorldTimerManager().SetTimer(SlideResetTimerHandle, this, &AUltraKill_LikeCharacter::SlideTimer,SlideCooldown,false);
		GetWorldTimerManager().SetTimer(DecelTimerHandle, this, &AUltraKill_LikeCharacter::DecelReset,1.0f,false); //activation du cooldown pour les frottement
	}
}
	
void AUltraKill_LikeCharacter::SlideEnd()
{
	GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Yellow,FString::Printf(TEXT("Bool Status: %d"), bCanSlide));
	GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Red, bCanSlide ? "true" : "false");
		
	bIsSliding = false ;
	CrounchingTimeline.Reverse();
	CanJumping=true;
	SlideReset();
	
}

void AUltraKill_LikeCharacter::SlideTimer()
{
	bCanSlide =false;
	CanJumping=false;
	SlideEnd();
}

void AUltraKill_LikeCharacter::SlideReset()
{
	bCanSlide =true;
	GetWorldTimerManager().ClearTimer(SlideResetTimerHandle);
}
#pragma endregion Slide






/*
 *	comprendre pourquoi le sneak ne marche pas avant d'avoir land une première fois /// solution temporaire trouvé
 */