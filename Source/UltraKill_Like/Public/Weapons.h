// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UltraKill_Like//UltraKill_LikeProjectile.h"
#include "Components/BoxComponent.h"
#include "Weapons.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class ULTRAKILL_LIKE_API AWeapons : public AActor
{

	GENERATED_BODY()
	
public:
	AWeapons();
	~AWeapons();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float fireRate;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	uint8 WeaponMagazineSize;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ammo")
	AUltraKill_LikeProjectile* ammo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float reloadTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	int speedBullet;

	UPROPERTY(EditDefaultsOnly, Category = Ammo)
	TSubclassOf<AUltraKill_LikeProjectile> ProjectileClass;
	
	float lifeTime;

	

	
	virtual void BeginPlay() override;
	void Shoot(FRotator SpawnRotation,FVector SpawnLocation);
	void InitParams();


private:
	
	
};
