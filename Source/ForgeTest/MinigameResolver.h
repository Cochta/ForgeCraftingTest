// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/StaticMeshActor.h"
#include "MinigameResolver.generated.h"

UENUM(BlueprintType)
enum class EStationType : uint8
{
    NONE   UMETA(DisplayName="NONE"),
    Anvil     UMETA(DisplayName="Anvil"),
    Alchemy   UMETA(DisplayName="Alchemy"),
    Loom   UMETA(DisplayName="Loom"),
    Tailoring   UMETA(DisplayName="Tailoring")
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FORGETEST_API UMinigameResolver : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMinigameResolver();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MinigameMesh")
	UStaticMeshComponent* MinigameMesh;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category="MyFunctions")
	void StartMinigame(EStationType station);
	void ForgeMinigame();
	UFUNCTION(BlueprintCallable, Category="MyFunctions")
	void SetMiniGameMesh(UStaticMeshComponent* mesh);

private:
	int32 CurrentHit = 0;
	float Timer = 0.f;
	bool IsAnimating = false;

	float SwingDuration = 0.75f; // durée d’un aller-retour
};
