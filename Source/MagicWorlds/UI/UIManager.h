#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Blueprint/UserWidget.h"
#include "UIManager.generated.h"

UCLASS()
class MAGICWORLDS_API UUIManager : public UObject
{
    GENERATED_BODY()

public:
    template<typename T>
    T* ShowWidget(TSubclassOf<UUserWidget> WidgetClass)
    {
		UE_LOG(LogTemp, Warning, TEXT("UUIManager::ShowWidget"));
		if (!WidgetClass) return nullptr;

		UE_LOG(LogTemp, Warning, TEXT("UUIManager::ShowWidget Widget class exists"));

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

    void HideWidget(TSubclassOf<UUserWidget> WidgetClass);
    void HideAllWidgets();

private:
    UPROPERTY()
    TMap<TSubclassOf<UUserWidget>, UUserWidget*> WidgetMap;
};
