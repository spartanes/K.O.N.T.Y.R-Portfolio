// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HeadBobComponent.generated.h"

class ACharacter;
class UCameraComponent;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class KONTYR_API UHeadBobComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHeadBobComponent();

	virtual void TickComponent(
		float DeltaTime,
		ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction
	) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	float IdleAmplitude = 0.12f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	float WalkAmplitude = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	float RunAmplitude = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	float RunThreshold = 450.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	float BlendSpeed = 7.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head Bob")
	bool bBobEnabled = true;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	

private:
	float Phase = 0.0f;
	float Amplitude = 0.0f;
	float Frequency = 0.0f;
	float SideAmplitude = 0.0f;

	FVector BaseLocation = FVector::ZeroVector;

	UPROPERTY(Transient)
	TObjectPtr<ACharacter> Character = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UCameraComponent> Camera = nullptr;	
};
