// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UIManager.h"

#include "Blueprint/WidgetBlueprintLibrary.h"

void UUIManager::HideWidget(TSubclassOf<UUserWidget> WidgetClass)
{
	if (UUserWidget** Found = WidgetMap.Find(WidgetClass))
	{
		UUserWidget* Widget = *Found;

		if (Widget)
		{
			Widget->RemoveFromParent();
			Widget->ConditionalBeginDestroy(); // destrói o widget
		}

		WidgetMap.Remove(WidgetClass); // remove do map
	}
}

void UUIManager::HideAllWidgets()
{
	for (auto& Pair : WidgetMap)
	{
		if (UUserWidget* Widget = Pair.Value)
		{
			Widget->RemoveFromParent();
			Widget->ConditionalBeginDestroy();
		}
	}

	WidgetMap.Empty();
}
