// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/Button.h"
#include "Components/TextBlock.h"

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HitCircleMinigame.generated.h"

UENUM(BlueprintType)
enum class Equality : uint8
{
	Common   UMETA(DisplayName="Common"),
	Good     UMETA(DisplayName="Good"),
	VeryGood   UMETA(DisplayName="VeryGood"),
	Excellent   UMETA(DisplayName="Excellent")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FonMinigameEnd, int, score);
/**
 * 
 */
UCLASS()
class FORGETEST_API UHitCircleMinigame : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(meta=(BindWidget)) UButton* Btn0 = nullptr;
	UPROPERTY(meta=(BindWidget)) UButton* Btn1 = nullptr;
	UPROPERTY(meta=(BindWidget)) UButton* Btn2 = nullptr;
	UPROPERTY(meta=(BindWidget)) UButton* Btn3 = nullptr;

	UPROPERTY(meta=(BindWidget)) UTextBlock* Txt0 = nullptr;
	UPROPERTY(meta=(BindWidget)) UTextBlock* Txt1 = nullptr;
	UPROPERTY(meta=(BindWidget)) UTextBlock* Txt2 = nullptr;
	UPROPERTY(meta=(BindWidget)) UTextBlock* Txt3 = nullptr;

	TArray<TPair<UButton*, UTextBlock*>> ButtonTextPairs;

	int index = 0;

	virtual void NativeOnInitialized() override;

	UFUNCTION() void OnBtn0();
	UFUNCTION() void OnBtn1();
	UFUNCTION() void OnBtn2();
	UFUNCTION() void OnBtn3();

	float TimeToPress = 2.0f;
	float TimePressed = 0.0f;
	float elapsedTime = 0.0f;
	
	void PlayMiniGame();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
public:
	UPROPERTY(BlueprintAssignable, Category="Events")
	FonMinigameEnd OnMinigameEnd;
	
	UFUNCTION()
	void SetScore();

	int score = 0;
};
