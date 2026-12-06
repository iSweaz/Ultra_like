// Copyright Epic Games, Inc. All Rights Reserved.

#include "UltraKill_LikeGameMode.h"
#include "UltraKill_LikeCharacter.h"
#include "UObject/ConstructorHelpers.h"

AUltraKill_LikeGameMode::AUltraKill_LikeGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;
}


