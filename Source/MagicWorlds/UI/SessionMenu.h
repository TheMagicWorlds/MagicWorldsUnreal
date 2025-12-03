// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SessionMenu.generated.h"

/**
 *
 */
UENUM(BlueprintType)
enum class EMenuState : uint8
{
	Main,
	CreateSession,
	FindSession,
	JoinSession,
};

UCLASS()
class MAGICWORLDS_API USessionMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	/* UI FUNCTIONS */
	UFUNCTION(BlueprintCallable)
	void SetMenuState(EMenuState NewState);

	/* UI EVENTS */
	UFUNCTION(BlueprintCallable)
	void HandleHostGameClicked();

	UFUNCTION(BlueprintCallable)
	void HandleFindGamesClicked();

	UFUNCTION(BlueprintCallable)
	void HandleQuickJoinClicked();

	UFUNCTION(BlueprintCallable)
	void HandleCreateClicked();


protected:
	UFUNCTION()
	void OnSessionsFound(bool bWasSuccessful);

	/* UI ELEMENTS */
	UPROPERTY(meta = (BindWidget))
	class UWidgetSwitcher* MenuSwitcher;

	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_HostGame;
	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_FindGames;
	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_QuickJoin;
	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_Create;

	UPROPERTY(meta = (BindWidget))
	class UListView* LV_Sessions;

	UFUNCTION()
	void HandleJoinSession(int32 SessionIndex);

	UFUNCTION(BlueprintImplementableEvent)
	void DestroyUI(bool bSuccess);

	void RenderSessionsList(const TArray<struct FSessionInfo> &Sessions);
};
