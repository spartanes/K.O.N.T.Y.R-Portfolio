// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "BatteryPickup.generated.h"

UCLASS()
class KONTYR_API ABatteryPickup : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABatteryPickup();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//========================================================================================================================================================
	//Mesh component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	UStaticMeshComponent* MeshComp = nullptr;
	//for the amount of charge recovered
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Battery")
	float ChargeBattery = 50.0f;
	//pointer to an audio asset
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battery")
	USoundBase* PickupSound = nullptr;

public:	
	//========================================================================================================================================================
	//public selection method
	UFUNCTION(BlueprintCallable, Category = "Battery")
	void PickupBattery(AActor* Interaction);
	//========================================================================================================================================================
	//Interaction flashlight
	virtual void Interact_Implementation(AActor* Caller) override;
	virtual FText GetInteractText_Implementation() override;
};
