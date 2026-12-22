// Fill out your copyright notice in the Description page of Project Settings.


#include "BatteryPickup.h"
#include "KontyrCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "KontyrCharacter.h"

// Sets default values
ABatteryPickup::ABatteryPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);
}

// Called when the game starts or when spawned
void ABatteryPickup::BeginPlay()
{
	Super::BeginPlay();
}
//========================================================================================================================================================
void ABatteryPickup::PickupBattery(AActor* Interaction) 
{
	AKontyrCharacter* Player = Cast<AKontyrCharacter>(Interaction);

	if (!Player) 
	{
		return;
	}
	if (Player->RechargeBattery(ChargeBattery)) 
	{
		if (PickupSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
		}
		Destroy();
	}
}
//========================================================================================================================================================
//Interaction flashlight
void ABatteryPickup::Interact_Implementation(AActor* Caller)
{
	PickupBattery(Caller);
}
//========================================================================================================================================================
FText ABatteryPickup::GetInteractText_Implementation()
{
	return FText::FromString(TEXT("Pick up Battery"));
}

