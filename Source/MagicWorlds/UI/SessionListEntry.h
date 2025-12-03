// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Core/Online/OnlineSystem.h"
#include "SessionListEntry.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJoinSessionClicked, int32, SessionIndex);

/**
 * 
 */
UCLASS(BlueprintType)
class MAGICWORLDS_API USessionListEntry : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	FSessionInfo SessionData;

	UPROPERTY(BlueprintReadOnly)
	int32 SessionIndex;

	UFUNCTION(BlueprintCallable)
	void BroadcastJoinClicked();

	UPROPERTY(BlueprintAssignable)
	FOnJoinSessionClicked OnJoinClicked;
};
