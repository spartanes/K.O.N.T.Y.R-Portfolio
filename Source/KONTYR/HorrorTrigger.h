// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorrorTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class KONTYR_API AHorrorTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHorrorTrigger();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//HorrorTrigger
	UPROPERTY(VisibleAnywhere, Category = "HorrorTrigger")
	UBoxComponent* TriggerBox;

	bool bHasTrigger = false;

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
