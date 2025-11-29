// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "Interfaces/OnlineSessionInterface.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "OnlineSubsystemTypes.h"
#include "OnlineSessionSettings.h"

#include "OnlineSystem.generated.h"

/**
 * 
 */
UCLASS()
class MAGICWORLDS_API UOnlineSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// LOGIN
	void LoginWithDevAuth(const FString& UserId);

	// SESSION
	UFUNCTION(BlueprintCallable, Category = "Online")
	void CreateSession(int32 NumPublicConnections = 2);
	
	UFUNCTION(BlueprintCallable, Category = "Online")
	void FindSessions();

	void JoinSession(FOnlineSessionSearchResult SearchResult);

	UFUNCTION(BlueprintCallable, Category = "Online")
	void JoinFirstSession(); // New helper function

	UFUNCTION(BlueprintCallable, Category = "Online")
	void DestroySession();

private:
	IOnlineSubsystem* Subsystem;
	IOnlineIdentityPtr Identity;
	IOnlineSessionPtr Sessions;

	// Session search
	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	// CALLBACK HANDLES
	FDelegateHandle OnLoginCompleteHandle;
	FDelegateHandle OnCreateSessionCompleteHandle;
	FDelegateHandle OnFindSessionsCompleteHandle;
	FDelegateHandle OnJoinSessionCompleteHandle;

	// CALLBACKS
	void OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnFindSessionsComplete(bool bWasSuccessful);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
};
