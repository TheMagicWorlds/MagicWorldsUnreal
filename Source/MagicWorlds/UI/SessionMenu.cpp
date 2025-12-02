// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/SessionMenu.h"

#include "Components/WidgetSwitcher.h"
#include "Components/Button.h"

#include "MagicWorldsPlayerController.h"
#include "Core/MWGameInstance.h"
#include "Core/Online/OnlineSystem.h"

void USessionMenu::NativeConstruct()
{
	AMagicWorldsPlayerController* PC = GetOwningPlayer<AMagicWorldsPlayerController>();
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET PLAYER CONTROLLER"));
		return;
	}

	UMWGameInstance* GI = PC->GetGameInstance<UMWGameInstance>();
	if (!GI)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::NativeConstruct -> COULD NOT GET GAME INSTANCE"));
		return;
	}

	GI->GetOnlineSystem()->OnFindSessionsCompleted.AddDynamic(this, &USessionMenu::OnSessionsFound);

	PC->bShowMouseCursor = true;

	// Set input mode to UI only (disables game input)
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(this->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PC->SetInputMode(InputMode);

	if (Btn_HostGame)
	{
		Btn_HostGame->OnClicked.AddDynamic(this, &USessionMenu::HandleHostGameClicked);
	}
	if (Btn_FindGames)
	{
		Btn_FindGames->OnClicked.AddDynamic(this, &USessionMenu::HandleFindGamesClicked);
	}
	if (Btn_QuickJoin)
	{
		Btn_QuickJoin->OnClicked.AddDynamic(this, &USessionMenu::HandleQuickJoinClicked);
	}
	if (Btn_Create)
	{
		Btn_Create->OnClicked.AddDynamic(this, &USessionMenu::HandleCreateClicked);
	}
}

void USessionMenu::SetMenuState(EMenuState NewState)
{
	if (!MenuSwitcher) return;

	MenuSwitcher->SetActiveWidgetIndex(static_cast<int32>(NewState));
}


void USessionMenu::HandleHostGameClicked()
{
	SetMenuState(EMenuState::CreateSession);
}

void USessionMenu::HandleFindGamesClicked()
{
	SetMenuState(EMenuState::FindSession);

	AMagicWorldsPlayerController* PC = GetOwningPlayer<AMagicWorldsPlayerController>();
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET PLAYER CONTROLLER"));
		return;
	}

	UMWGameInstance* GI = PC->GetGameInstance<UMWGameInstance>();
	if (!GI)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET MW GAME INSTANCE"));
		return;
	}

	GI->GetOnlineSystem()->FindSessions();
}

void USessionMenu::HandleQuickJoinClicked()
{
	SetMenuState(EMenuState::JoinSession);
}

void USessionMenu::HandleCreateClicked()
{
	AMagicWorldsPlayerController* PC = GetOwningPlayer<AMagicWorldsPlayerController>();
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET PLAYER CONTROLLER"));
		return;
	}

	UMWGameInstance* GI = PC->GetGameInstance<UMWGameInstance>();
	if (!GI)
	{
		UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET MW GAME INSTANCE"));
		return;
	}

	GI->GetOnlineSystem()->CreateSession();
}

void USessionMenu::OnSessionsFound(bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Sessions found! Updating UI..."));

		AMagicWorldsPlayerController* PC = GetOwningPlayer<AMagicWorldsPlayerController>();
		if (!PC)
		{
			UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET PLAYER CONTROLLER"));
			return;
		}

		UMWGameInstance* GI = PC->GetGameInstance<UMWGameInstance>();
		if (!GI)
		{
			UE_LOG(LogTemp, Error, TEXT("USessionMenu::HandleCreateClicked -> COULD NOT GET MW GAME INSTANCE"));
			return;
		}

		// Atualizar sua UI aqui
		if (GI->GetOnlineSystem())
		{
			int32 SessionCount = OnlineSystem->CachedSearchResults.Num();
			UE_LOG(LogTemp, Warning, TEXT("Found %d sessions"), SessionCount);

			// Loop e cria botões/lista de sessões
			// ...
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find sessions"));
		// Mostrar mensagem de erro na UI
	}
}
