// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "LightSwitch.generated.h"

class UStaticMeshComponent;
class ALight;
UCLASS()
class KONTYR_API ALightSwitch : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALightSwitch();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light switch")
	UStaticMeshComponent* LightSwitch;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light switch")
	bool bLightIsOn = false;
	//single light reference
	UPROPERTY(EditInstanceOnly, Category = "Light switch")
	ALight* TestLamp = nullptr; 
	//Ground of controlled lights
	UPROPERTY(EditInstanceOnly, Category = "Light switch")
	TArray<ALight*> LightsArray;
	//Unique switch identifier
	UPROPERTY(EditInstanceOnly, Category = "Light switch")
	FName SwitchID;
	
	UFUNCTION(BlueprintCallable, Category = "Light switch")
	void ToggleLight();

	virtual void Interact_Implementation(AActor* Caller) override;
	virtual FText GetInteractText_Implementation() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
