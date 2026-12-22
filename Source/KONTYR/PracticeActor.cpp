// Fill out your copyright notice in the Description page of Project Settings.


#include "PracticeActor.h"

// Sets default values
APracticeActor::APracticeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APracticeActor::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("Health: %d"), Health);
	
}

// Called every frame
void APracticeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

