// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"

#include "UI/UIManager.h"

#include "MWGameInstance.generated.h"

UCLASS()
class MAGICWORLDS_API UMWGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UMWGameInstance();

	virtual void Init() override;

	UUIManager* GetUIManager() const;

	UPROPERTY(EditDefaultsOnly, Category = "Dev")
	bool bIsInLobby;

	class UOnlineSystem* GetOnlineSystem() const;

protected:
	class UOnlineSystem* OnlineSystem;

	UPROPERTY()
	UUIManager* UIManager;
};
