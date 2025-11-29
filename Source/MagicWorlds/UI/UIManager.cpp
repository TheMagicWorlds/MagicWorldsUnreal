// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UIManager.h"

#include "Blueprint/WidgetBlueprintLibrary.h"

template<typename T>
T* UUIManager::ShowWidget(TSubclassOf<UUserWidget> WidgetClass)
{
	if (!WidgetClass) return nullptr;

	// Já existe?
	if (UUserWidget** FoundWidget = WidgetMap.Find(WidgetClass))
	{
		(*FoundWidget)->AddToViewport();
		return Cast<T>(*FoundWidget);
	}

	// Criar widget
	UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);
	if (!Widget) return nullptr;

	Widget->AddToViewport();
	WidgetMap.Add(WidgetClass, Widget);

	return Cast<T>(Widget);
}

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
