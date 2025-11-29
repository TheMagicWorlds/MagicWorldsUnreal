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
    T* ShowWidget(TSubclassOf<UUserWidget> WidgetClass);

    void HideWidget(TSubclassOf<UUserWidget> WidgetClass);
    void HideAllWidgets();

private:
    UPROPERTY()
    TMap<TSubclassOf<UUserWidget>, UUserWidget*> WidgetMap;
};
