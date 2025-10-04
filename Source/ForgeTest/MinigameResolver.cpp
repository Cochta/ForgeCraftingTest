// Fill out your copyright notice in the Description page of Project Settings.


#include "MinigameResolver.h"

// Sets default values for this component's properties
UMinigameResolver::UMinigameResolver()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

// ...


// Called when the game starts
void UMinigameResolver::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UMinigameResolver::TickComponent(float DeltaTime, ELevelTick TickType,
                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


	if (!IsAnimating) return;

	Timer += DeltaTime;
	if (Timer < SwingDuration && CurrentHit <= 4)
	{
		if (Timer < SwingDuration / 2)
		{
			MinigameMesh->AddLocalRotation(FRotator(2, 0, 0));
		}
		else if (Timer > SwingDuration / 2)
		{
			MinigameMesh->AddLocalRotation(FRotator(-2, 0, 0));
		}
	}
	else
	{
		Timer = 0.f;
		CurrentHit++;
	}

	if (CurrentHit >= 4)
	{
		IsAnimating = false;
		//MinigameMesh->SetRelativeRotation(FRotator::ZeroRotator);
		MinigameMesh->SetVisibility(false);
	}
}

void UMinigameResolver::StartMinigame(EStationType station)
{
	switch (station)
	{
	case EStationType::Anvil:
		ForgeMinigame();
		break;
	default:
		return;
	}
}

void UMinigameResolver::ForgeMinigame()
{
	MinigameMesh->SetVisibility(true);

	CurrentHit = 0;
	Timer = 0.f;
	IsAnimating = true;
}

void UMinigameResolver::SetMiniGameMesh(UStaticMeshComponent* mesh)
{
	MinigameMesh = mesh;
}
