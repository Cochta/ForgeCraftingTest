// Fill out your copyright notice in the Description page of Project Settings.


#include "ForgeTest/Public/HitCircleMinigame.h"

#include <string>

void UHitCircleMinigame::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (Btn0) Btn0->OnClicked.AddDynamic(this, &UHitCircleMinigame::OnBtn0);
	if (Btn1) Btn1->OnClicked.AddDynamic(this, &UHitCircleMinigame::OnBtn1);
	if (Btn2) Btn2->OnClicked.AddDynamic(this, &UHitCircleMinigame::OnBtn2);
	if (Btn3) Btn3->OnClicked.AddDynamic(this, &UHitCircleMinigame::OnBtn3);

	Txt0->SetText(FText::FromString("2.0"));
	Txt1->SetText(FText::FromString("2.0"));
	Txt2->SetText(FText::FromString("2.0"));
	Txt3->SetText(FText::FromString("2.0"));

	ButtonTextPairs = {
		TPair<UButton*, UTextBlock*>(Btn0, Txt0),
		TPair<UButton*, UTextBlock*>(Btn1, Txt1),
		TPair<UButton*, UTextBlock*>(Btn2, Txt2),
		TPair<UButton*, UTextBlock*>(Btn3, Txt3)
	};
	score = 0;
}

void UHitCircleMinigame::OnBtn0()
{
	SetScore();
	index++;
	TimeToPress = 2.0f;
}

void UHitCircleMinigame::OnBtn1()
{
	SetScore();
	index++;
	TimeToPress = 2.0f;
}

void UHitCircleMinigame::OnBtn2()
{
	SetScore();
	index++;
	TimeToPress = 2.0f;
}

void UHitCircleMinigame::OnBtn3()
{
	SetScore();
	TimeToPress = 2.0f;
	OnMinigameEnd.Broadcast(score);
}

void UHitCircleMinigame::PlayMiniGame()
{
	elapsedTime = 0.0f;
	TimeToPress = 2.0f;
}

void UHitCircleMinigame::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	elapsedTime += InDeltaTime;
	TimeToPress -= InDeltaTime;
	ButtonTextPairs[index].Value->SetText(FText::FromString(FString::Printf(TEXT("%.2f"), TimeToPress)));
}

void UHitCircleMinigame::SetScore()
{
	if (TimeToPress < 1.0f && TimeToPress > -1.0f)
	{
		ButtonTextPairs[index].Key->SetBackgroundColor(FLinearColor::Blue);
		score += 1;

		if (TimeToPress < 0.25f && TimeToPress > -0.25f)
		{
			ButtonTextPairs[index].Key->SetBackgroundColor(FLinearColor::Yellow);
			score += 2;
		}
	}
	else
	{
		ButtonTextPairs[index].Key->SetBackgroundColor(FLinearColor::Green);
	}
}
