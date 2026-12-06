// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UltraKill_LikeCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "Wall_Jump.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(MyLog, Log, All);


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

	UPROPERTY(EditDefaultsOnly,Category="Wall Parameter")
	UBoxComponent* MeshComponent ;
	UPROPERTY(EditAnywhere,Category="Wall Parameter")
	float _repulseForce;
	UPROPERTY()
	AUltraKill_LikeCharacter* Player;
	UPROPERTY(EditAnywhere,Category="Wall Parameter")
	float _repulseUp;
	UPROPERTY(EditAnywhere,Category="Wall Parameter")
	bool bforceRotate=false;

	FTimerHandle WallJumpHandle;
	FHitResult OutHit;
	FVector start ;
	FVector end ;
	FCollisionQueryParams TraceParams;
	FRotator actualRotator;
	FRotator newRotator;
	UCameraComponent* CameraPlayer; 
	

	void Repulse(FVector directionVector);
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit);
	void ResetValues();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	

};
