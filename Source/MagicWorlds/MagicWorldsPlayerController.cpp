// Copyright Epic Games, Inc. All Rights Reserved.


#include "MagicWorldsPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "MagicWorlds.h"
#include "Widgets/Input/SVirtualJoystick.h"

#include "Core/MWGameInstance.h"

void AMagicWorldsPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogMagicWorlds, Error, TEXT("Could not spawn mobile controls widget."));
		}
	}

	if (GetUIManager())
	{
		UE_LOG(LogMagicWorlds, Display, TEXT("Trying to spawning Widget."));
		GetUIManager()->ShowWidget<UUserWidget>(LobbyWidgetClass);
	}
	else
	{
		UE_LOG(LogMagicWorlds, Error, TEXT("Could not get UI Manager."));
	}
}

void AMagicWorldsPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

UUIManager* AMagicWorldsPlayerController::GetUIManager() const
{
	if (UMWGameInstance* GI = GetGameInstance<UMWGameInstance>())
	{
		return GI->GetUIManager();
	}
	return nullptr;
}