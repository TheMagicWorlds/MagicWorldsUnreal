// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "Characters/MagicBot.h"
#include "UI/UIManager.h"

#include "MagicWorldsPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerEnteredBotInteractionArea, AMagicBot*, Bot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLeftBotInteractionArea, AMagicBot*, Bot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerEnteredConversation, AMagicBot*, Bot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLeftConversation, AMagicBot*, Bot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerStartedSpeaking);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerStoppedSpeaking, AMagicBot*, Bot);

/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings
 */
UCLASS(abstract)
class AMagicWorldsPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UUIManager* GetUIManager() const;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerEnteredBotInteractionArea OnPlayerEnteredBotInteractionArea;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerLeftBotInteractionArea OnPlayerLeftBotInteractionArea;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerEnteredConversation OnPlayerEnteredConversation;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerLeftConversation OnPlayerLeftConversation;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerStartedSpeaking OnPlayerStartedSpeaking;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPlayerStoppedSpeaking OnPlayerStoppedSpeaking;
	
	UFUNCTION(BlueprintCallable)
	void NotifyPlayerEnteredBotInteractionArea(AMagicBot* Bot);

	UFUNCTION(BlueprintCallable)
	void NotifyPlayerLeftBotInteractionArea(AMagicBot* Bot);

	UFUNCTION(BlueprintCallable)
	void NotifyOnPlayerEnteredConversation(AMagicBot* Bot);

	UFUNCTION(BlueprintCallable)
	void NotifyOnPlayerLeftConversation(AMagicBot* Bot);

	UFUNCTION(BlueprintCallable)
	void NotifyPlayerStartedSpeaking();

	UFUNCTION(BlueprintCallable)
	void NotifyPlayerStoppedSpeaking(AMagicBot* Bot);
	
protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	TObjectPtr<UUserWidget> MobileControlsWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> LobbyWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> MainHUDWidgetClass;

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	UFUNCTION()
	void HandleConnectionCompleted(bool bSuccess);
};
