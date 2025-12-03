// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/MWGameInstance.h"

#include "Kismet/GameplayStatics.h"

#include "Core/Online/OnlineSystem.h"

UMWGameInstance::UMWGameInstance()
{
	OnlineSystem = nullptr;
}

void UMWGameInstance::Init()
{
	Super::Init();

	UE_LOG(LogTemp, Warning, TEXT("Initializing Game Instance"));
	UE_LOG(LogTemp, Warning, TEXT("Loading online system"));

	bIsInLobby = false;

	OnlineSystem = GetSubsystem<UOnlineSystem>();
	if (OnlineSystem)
	{
		// Read username from command line
		FString Username = TEXT("andrew_dev"); // default
		FParse::Value(FCommandLine::Get(), TEXT("DevAuthUser="), Username);

		UE_LOG(LogTemp, Warning, TEXT("Logging in with: %s"), *Username);
		OnlineSystem->LoginWithDevAuth(Username);
	}

	UIManager = NewObject<UUIManager>(this, UUIManager::StaticClass());

	// Só cria UI quando o jogo tiver um World válido
	/*FWorldDelegates::OnWorldInitialized.AddLambda([this](UWorld* World, const UWorld::InitializationValues IV)
	{
		if (LobbyMenuClass)
		{
			UIManager->ShowWidget<UUserWidget>(LobbyMenuClass);
		}
	});*/
}

UUIManager* UMWGameInstance::GetUIManager() const
{
	return UIManager;
}

UOnlineSystem* UMWGameInstance::GetOnlineSystem() const
{
	return OnlineSystem;
}
