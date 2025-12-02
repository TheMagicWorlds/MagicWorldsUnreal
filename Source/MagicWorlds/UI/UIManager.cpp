// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UIManager.h"

#include "Blueprint/WidgetBlueprintLibrary.h"

void UUIManager::HideWidget(TSubclassOf<UUserWidget> WidgetClass)
{
	if (UUserWidget** Found = WidgetMap.Find(WidgetClass))
	{
		(*Found)->RemoveFromParent();
	}
}

void UUIManager::HideAllWidgets()
{
	for (auto& Pair : WidgetMap)
	{
		if (Pair.Value)
		{
			Pair.Value->RemoveFromParent();
		}
	}
}
