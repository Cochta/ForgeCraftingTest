// Fill out your copyright notice in the Description page of Project Settings.


#include "CraftingWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"

void UCraftingWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetSelectRecipe();
}

void UCraftingWidget::SetWidgetUI(ECraftingState CraftingState)
{
	switch (CraftingState)
	{
	case ECraftingState::NONE:
		break;
	case ECraftingState::SelectRecipe:
		SetSelectRecipe();
		break;
	case ECraftingState::SelectComponents:
		SetSelectComponents();
		break;
	case ECraftingState::CraftAvaillable:
		SetCraftAvaillable();
		break;
	default: ;
	}
}

void UCraftingWidget::SetSelectRecipe()
{
	TextComponent->SetVisibility(ESlateVisibility::Hidden);
	ComponentGrid->SetVisibility(ESlateVisibility::Hidden);
	ButtonCraft->SetVisibility(ESlateVisibility::Hidden);
}

void UCraftingWidget::SetSelectComponents()
{
	TextComponent->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	ComponentGrid->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UCraftingWidget::SetCraftAvaillable()
{
	ButtonCraft->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UCraftingWidget::SetGridComponentVisibility(int nbItems)
{
	int index = 1;
	for (auto item : ComponentGrid->GetAllChildren())
	{
		if (index <= nbItems)
		{
			item->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		}
		else
		{
			item->SetVisibility(ESlateVisibility::Hidden);
		}
		index++;
	}
}
