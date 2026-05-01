// Copyright Epic Games, Inc. All Rights Reserved.


#include "MagicWorldsPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "MagicWorlds.h"
#include "Widgets/Input/SVirtualJoystick.h"

#include "Core/MWGameInstance.h"
#include "Core/Online/OnlineSystem.h"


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

		}
		else {

			UE_LOG(LogMagicWorlds, Error, TEXT("Could not spawn mobile controls widget."));
		}
	}

	UMWGameInstance* GI = GetGameInstance<UMWGameInstance>();
	if (GI)
	{
		if (GI->bIsInLobby)
		{
			if (GetUIManager())
			{
				UE_LOG(LogMagicWorlds, Display, TEXT("Trying to spawn widget."));
				GetUIManager()->ShowWidget<UUserWidget>(LobbyWidgetClass);

				GI->GetOnlineSystem()->OnConnectionCompleted.AddDynamic(this, &AMagicWorldsPlayerController::HandleConnectionCompleted);
			}
			else
			{
				UE_LOG(LogMagicWorlds, Error, TEXT("Could not get UI Manager."));
			}
		}
		else
		{
			if (GetUIManager())
			{
				UE_LOG(LogMagicWorlds, Display, TEXT("Trying to spawn main hud widget."));
				GetUIManager()->ShowWidget<UUserWidget>(MainHUDWidgetClass);
			}
			else
			{
				UE_LOG(LogMagicWorlds, Error, TEXT("Could not get UI Manager."));
			}
		}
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

void AMagicWorldsPlayerController::HandleConnectionCompleted(bool bSuccess)
{
	UMWGameInstance* GI = GetGameInstance<UMWGameInstance>();
	if (GI)
	{
		GI->bIsInLobby = false;
		GetUIManager()->HideWidget(LobbyWidgetClass);
		bShowMouseCursor = false;

		FInputModeGameOnly InputMode;
		InputMode.SetConsumeCaptureMouseDown(false);
		SetInputMode(InputMode);

		GetUIManager()->ShowWidget<UUserWidget>(MainHUDWidgetClass);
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

void AMagicWorldsPlayerController::NotifyPlayerEnteredBotInteractionArea(AMagicBot* Bot)
{
	OnPlayerEnteredBotInteractionArea.Broadcast(Bot);
}

void AMagicWorldsPlayerController::NotifyPlayerLeftBotInteractionArea(AMagicBot* Bot)
{
	OnPlayerLeftBotInteractionArea.Broadcast(Bot);
}

void AMagicWorldsPlayerController::NotifyOnPlayerEnteredConversation(AMagicBot* Bot)
{
	OnPlayerEnteredConversation.Broadcast(Bot);
}

void AMagicWorldsPlayerController::NotifyOnPlayerLeftConversation(AMagicBot* Bot)
{
	OnPlayerLeftConversation.Broadcast(Bot);
}

void AMagicWorldsPlayerController::NotifyPlayerStartedSpeaking()
{
	OnPlayerStartedSpeaking.Broadcast();
}

void AMagicWorldsPlayerController::NotifyPlayerStoppedSpeaking(AMagicBot* Bot)
{
	OnPlayerStoppedSpeaking.Broadcast(Bot);
}
