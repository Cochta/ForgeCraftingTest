// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextRenderComponent.h"
#include "Components/UniformGridSlot.h"
#include "ItemSlotWidget.h"
#include "CraftingWidget.generated.h"

UENUM(BlueprintType)
enum class ECraftingState : uint8
{
	NONE   UMETA(DisplayName="NONE"),
	SelectRecipe     UMETA(DisplayName="SelectRecipe"),
	SelectComponents   UMETA(DisplayName="SelectComponents"),
	CraftAvaillable   UMETA(DisplayName="PreviewItem")
};

/**
 * 
 */
UCLASS()
class FORGETEST_API UCraftingWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TextComponent;

	UPROPERTY(meta = (BindWidget))
	class UUniformGridPanel* ComponentGrid;

	UPROPERTY(meta = (BindWidget))
	class UButton* ButtonCraft;
	
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable, Category="UI")
	void SetWidgetUI(ECraftingState CraftingState);

	void SetSelectRecipe();
	void SetSelectComponents();
	void SetCraftAvaillable();

	UFUNCTION(BlueprintCallable, Category="UI")
	void SetGridComponentVisibility(int nbItems);
	
};
