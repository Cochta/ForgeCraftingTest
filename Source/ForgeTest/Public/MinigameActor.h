// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ForgeTest/Public/HitCircleMinigame.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MinigameActor.generated.h"

// In MinigameActor.h
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMinigameEndedInActor, int32, Score);

UCLASS()
class FORGETEST_API AMinigameActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMinigameActor();

	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UHitCircleMinigame> MinigameWidget;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* CameraToFind;
	
	UPROPERTY(EditDefaultsOnly, meta =(ClampMin = 0.0f))
	float CameraBlendTime;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "MinigameActor")
	void SetupMinigame();

	UFUNCTION(BlueprintCallable, Category = "MinigameActor")
	void EndMinigame();

	UFUNCTION()
	void HandleMinigameEnd(int score);

	UPROPERTY(BlueprintAssignable, Category="Events")
	FOnMinigameEndedInActor OnMinigameEndedInActor;

private:
	UPROPERTY()
	UHitCircleMinigame* MinigameWidgetInstance = nullptr;
};
