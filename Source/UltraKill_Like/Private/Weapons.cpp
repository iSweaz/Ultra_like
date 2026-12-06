// Fill out your copyright notice in the Description page of Project Settings.

#include "UltraKill_Like/Public/Weapons.h"

#include "GameFramework/ProjectileMovementComponent.h"


AWeapons::AWeapons():
fireRate(0.0f),
WeaponMagazineSize(0),
ammo(),
reloadTimer(0.0f),
speedBullet(0),
lifeTime(3.0f)
{
	
}

AWeapons::~AWeapons()
{
}

void AWeapons::BeginPlay()
{
	Super::BeginPlay();
}

void AWeapons::Shoot(FRotator SpawnRotation,FVector SpawnLocation)
{
	if (ProjectileClass)
	{
		UWorld* World = GetWorld();
		if (World)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();

			// Spawn the projectile at the muzzle.
			ammo = World->SpawnActor<AUltraKill_LikeProjectile>(ProjectileClass,SpawnLocation, SpawnRotation, SpawnParams);
			if (ammo)
			{
				InitParams();
				// Set the projectile's initial trajectory.
				FVector LaunchDirection = SpawnRotation.Vector();
				ammo->FireInDirection(LaunchDirection);
			}
		}
	}
}


void AWeapons::InitParams()
{
	UProjectileMovementComponent* ProjectileMovement = ammo->GetProjectileMovement();
	ProjectileMovement->InitialSpeed = speedBullet;
	ammo->InitialLifeSpan = lifeTime;
}

