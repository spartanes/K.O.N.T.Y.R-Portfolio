// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawmPoint.h"
#include "AIController.h"
#include "Components/SceneComponent.h"
#include "Engine/TargetPoint.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"
#include "Sound/SoundBase.h"

// Sets default values
AEnemySpawmPoint::AEnemySpawmPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AEnemySpawmPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemySpawmPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
// Activate Spawner Enemy
void AEnemySpawmPoint::ActivateSpawner()
{
	if(bHasSpawned || GetWorldTimerManager().IsTimerActive(SpawnTimer))
	{
		return;
	}
	else
	{
		GetWorldTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawmPoint::SpawnEnemy, SpawnDelay, false);
	}
}
//Spawn Enemy
void AEnemySpawmPoint::SpawnEnemy()
{
	if(EnemyClass && SpawnPoint)
	{
		FVector SpawnLocation = SpawnPoint -> GetActorLocation();
		FRotator SpawnRotation = SpawnPoint -> GetActorRotation();
		SpawnedEnemy = GetWorld()->SpawnActor<ACharacter>(EnemyClass, SpawnLocation, SpawnRotation);
		if(SpawnedEnemy)
		{
			bHasSpawned = true;
			UE_LOG(LogTemp, Log, TEXT("EnemySpawned"));
			StartEntrance();
		}
	}
}
//Start Entrance
void AEnemySpawmPoint::StartEntrance()
{
	if(SpawnedEnemy && EntrancePoint)
	{
		AController* EnemyController = SpawnedEnemy->GetController();
		AAIController* AIController = Cast<AAIController>(EnemyController);
		if(!AIController)
		{
			return;
		}
		auto Result = AIController->MoveToActor(EntrancePoint, 50.0f);

		UE_LOG(LogTemp, Warning, TEXT("Move Result: %d"),
			static_cast<int32>(Result));

		UE_LOG(LogTemp, Warning, TEXT("Distance: %f"),
			SpawnedEnemy->GetDistanceTo(EntrancePoint));
	}
}