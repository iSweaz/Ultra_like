// Fill out your copyright notice in the Description page of Project Settings.


#include "Wall_Jump.h"
#include "UltraKill_LikeCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"
#include "Camera/CameraComponent.h"
#include "Math/Vector.h"
#include "GameFramework/GameSession.h"
DEFINE_LOG_CATEGORY(MyLog)

// Sets default values
AWall_Jump::AWall_Jump()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MeshComponent=CreateDefaultSubobject<UBoxComponent>(TEXT("Cube"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->OnComponentHit.AddDynamic(this,&AWall_Jump::OnHit);
}

// Called when the game starts or when spawned
void AWall_Jump::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWall_Jump::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWall_Jump::Repulse(FVector directionVector)
{
	if(Player && Player->bWantWallJump)
	{
		FVector Playerdirection = Player->GetActorForwardVector();
		float Dot = FVector::DotProduct(directionVector.GetSafeNormal(), Playerdirection.GetSafeNormal());

		if (FMath::IsNearlyEqual(Dot, 1.0f,.2))
		{
			UE_LOG(LogTemp, Warning, TEXT("Même direction"));
			directionVector += Playerdirection;
			directionVector *= -1;
		}
		else if (FMath::IsNearlyZero(Dot,.8))
		{
			UE_LOG(LogTemp, Warning, TEXT("Perpendiculaires"));
			directionVector *= -1;
			directionVector += Playerdirection;
		}
		else if (FMath::IsNearlyEqual(Dot, -1.0f,.2))
		{
			UE_LOG(LogTemp, Warning, TEXT("Directions opposées"));
			directionVector *= -1;
			directionVector += Playerdirection;
		}
		// if (directionVector >)
		FVector dirVector = FVector(directionVector.X * _repulseForce ,directionVector.Y * _repulseForce, _repulseUp);;
		GEngine->AddOnScreenDebugMessage(-1,5,FColor::Yellow,FString::Printf(TEXT("Direction du vecteur : %s"), *directionVector.ToString()));
		GEngine->AddOnScreenDebugMessage(-1,5,FColor::Yellow,FString::Printf(TEXT("Direction finale du vecteur : %s"), *dirVector.ToString()));

		#pragma region ForceRotatePlayer
		if (bforceRotate)
		{
			GEngine->AddOnScreenDebugMessage(-1,3,FColor::Red,"ForceRotatePlayer");
			/*to do if activate :
			 - make a transition for the rotate with a FTimeline & UCurveFloat
			 -Take account of the Actual Player Rotation  
			 */
			actualRotator = Player->GetActorRotation();
			newRotator = FRotator(actualRotator.Pitch,actualRotator.Yaw*-1,actualRotator.Roll);
			CameraPlayer->bUsePawnControlRotation = false;
			CameraPlayer->SetWorldRotation(newRotator);
			Player->Controller->SetControlRotation(newRotator); // nécessaire pour dire au controller qu'on a tourner 
		}
		#pragma endregion
		
		Player->GetCharacterMovement()->GravityScale = 0.1f;
		Player->LaunchCharacter(dirVector,true,true);

		GetWorldTimerManager().SetTimer(WallJumpHandle, this, &AWall_Jump::ResetValues,0.2,false);
	}
}

void AWall_Jump::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{	
	GEngine->AddOnScreenDebugMessage(-1,4,FColor::Green,OtherActor->GetName() + TEXT(" hit the wall"));
	if (OtherActor->IsA(AUltraKill_LikeCharacter::StaticClass()))
	{
		if (!Player)
		{
			Player = Cast<AUltraKill_LikeCharacter>(OtherActor);
			CameraPlayer= Player->GetFirstPersonCameraComponent();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("OtherActor is not a AUltraKill_LikeCharacter! It's: %s"), *OtherActor->GetClass()->GetName());
		return;
	}
	if(Player)
	{ 
		start = Player->GetActorLocation();
		end = start + Player->GetActorForwardVector() * 200.0f;
		Player->ActorLineTraceSingle(OutHit,start,end,ECC_Visibility,TraceParams);
		ActorLineTraceSingle(OutHit,Hit.ImpactPoint,Hit.Normal,ECC_Visibility,TraceParams);
		DrawDebugLine(GetWorld(),Hit.ImpactPoint, Hit.ImpactPoint + Hit.Normal * 200.0f,FColor::Blue,false,3.0f,0,1);
		DrawDebugLine(GetWorld(),start,end,FColor::Orange,false,3.0f,0,1);
		Repulse(Hit.Normal);
	}
}

void AWall_Jump::ResetValues()
{
	if (Player)
	{
		Player->GetCharacterMovement()->GravityScale =  3.0f;
		GEngine->AddOnScreenDebugMessage(1,1.0f,FColor::Purple,"Gravité du joueur est de : " + FString::SanitizeFloat(Player->GetCharacterMovement()->GravityScale));
		if (bforceRotate)Player->GetFirstPersonCameraComponent()->bUsePawnControlRotation = true;
		GetWorldTimerManager().ClearTimer(WallJumpHandle);
	}
}


