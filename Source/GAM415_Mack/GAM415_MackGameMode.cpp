// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAM415_MackGameMode.h"
#include "GAM415_MackCharacter.h"
#include "UObject/ConstructorHelpers.h"

AGAM415_MackGameMode::AGAM415_MackGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
