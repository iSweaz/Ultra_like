// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UltraKill_LikeCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "Wall_Jump.generated.h"

class AUltraKill_LikeCharacter;

UCLASS()
class ULTRAKILL_LIKE_API AWall_Jump : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWall_Jump();

protected:

	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly,Category="Mur")
	UBoxComponent* MeshComponent ;
	UPROPERTY(EditAnywhere,Category="Mur")
	float RepulseForce;
	float CheckRotation();
	void Repulse();
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	void GravityReset();
	UPROPERTY()
	AUltraKill_LikeCharacter* Player;
	UPROPERTY(EditAnywhere,Category="Mur")
	float RepulseUp=10.0f;

	FHitResult OutHit;
	FVector start ;
	FVector end ;
	FCollisionQueryParams TraceParams ;
	

	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	

};
