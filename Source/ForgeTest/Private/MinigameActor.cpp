// Fill out your copyright notice in the Description page of Project Settings.


#include "ForgeTest/Public/MinigameActor.h"

#include "Blueprint/UserWidget.h"

// Sets default values
AMinigameActor::AMinigameActor()
{
	PrimaryActorTick.bCanEverTick = true;
	
	CameraToFind = CreateDefaultSubobject<ACameraActor>(TEXT("CameraToFind"));

}

// Called when the game starts or when spawned
void AMinigameActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMinigameActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void AMinigameActor::SetupMinigame()
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		FViewTargetTransitionParams BlendParams;
		BlendParams.BlendTime = CameraBlendTime;
		PC->SetViewTarget(CameraToFind, BlendParams);
		PC->SetShowMouseCursor(true);
		PC->bEnableMouseOverEvents = true;
	}
	if (!MinigameWidget) return;

	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		MinigameWidgetInstance = CreateWidget<UHitCircleMinigame>(PC, MinigameWidget);
		MinigameWidgetInstance->OnMinigameEnd.AddDynamic(this, &AMinigameActor::HandleMinigameEnd);
		
		if (MinigameWidgetInstance)
		{
			MinigameWidgetInstance->AddToViewport(100);
			
			FInputModeGameAndUI Mode;
			Mode.SetWidgetToFocus(MinigameWidgetInstance->TakeWidget());
			Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PC->SetInputMode(Mode);
			PC->bShowMouseCursor = true;
		}
	}
}

void AMinigameActor::EndMinigame()
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		APawn* Pawn = PC->GetPawn();
		if (!Pawn)
		{
			Pawn = UGameplayStatics::GetPlayerCharacter(this, 0);
		}

		if (Pawn)
		{
			PC->SetViewTargetWithBlend(Pawn, CameraBlendTime);
		}
	}
	if (MinigameWidgetInstance)
	{
		MinigameWidgetInstance->RemoveFromParent(); 
		MinigameWidgetInstance = nullptr;          
	}
	
}

void AMinigameActor::HandleMinigameEnd(int score)
{
	EndMinigame();
	OnMinigameEndedInActor.Broadcast(score);
}

