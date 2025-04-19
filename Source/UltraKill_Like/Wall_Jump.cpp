// Fill out your copyright notice in the Description page of Project Settings.


#include "Wall_Jump.h"
#include "UltraKill_LikeCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"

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

void AWall_Jump::Repulse()
{
	
	if(Player && Player->GetActorForwardVector()!= MeshComponent->GetRightVector())
	{
		FVector oldvelocity = Player->GetVelocity();
		FVector OldGravity = Player->GetGravityDirection();
		FTimerHandle WallJumpHandle;
		FVector DirectionPLayer;
		const FVector ForwardDir = MeshComponent->GetRightVector();
		if(CheckRotation()>0)
		{
		GEngine->AddOnScreenDebugMessage(-1,15,FColor::Green,Player->GetName());
			DirectionPLayer = FVector(0,0,1) * RepulseUp +  ForwardDir * RepulseForce*-1 ;
			//Player->GetCharacterMovement()->AddImpulse()
		}
		else
		{
			DirectionPLayer = FVector(0,0,1) * RepulseUp +  ForwardDir * RepulseForce;
		}
		Player->GetCharacterMovement()->GravityScale = 0.1f;
		Player->GetCharacterMovement()->NewFallVelocity(oldvelocity,OldGravity,3.0f);
		Player->LaunchCharacter(DirectionPLayer,true,true);
		GetWorldTimerManager().SetTimer(WallJumpHandle, this, &AWall_Jump::GravityReset,0.5f,false);

		
	}
}

void AWall_Jump::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	Player = Cast<AUltraKill_LikeCharacter>(OtherActor);
	if(Player)
	{
		start = Player->GetActorLocation();
		end = start + Player->GetActorForwardVector() * 200.0f;
		Player->ActorLineTraceSingle(OutHit,start,end,ECC_Visibility,TraceParams);
		DrawDebugLine(GetWorld(),start,end,FColor::Orange,false,3.0f,0,1);
		//GEngine->AddOnScreenDebugMessage(-1,1,FColor::Red,OutHit.GetActor()->GetName());
		if(OutHit.GetActor()->GetName()==GetName())
		{
			Repulse();
		}
	}
}

void AWall_Jump::GravityReset()
{
	if (Player)
	{
		Player->GetCharacterMovement()->GravityScale =  3.0f;
		GEngine->AddOnScreenDebugMessage(1,1.0f,FColor::Purple,"Gravité du joueur est de : " + FString::SanitizeFloat(Player->GetCharacterMovement()->GravityScale));
	}
}


float AWall_Jump::CheckRotation()
{
	
	float Rot =	Player->GetActorRotation().Yaw ;
	return Rot;
}
