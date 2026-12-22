// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"
#include "EnemySpawmPoint.generated.h"

class ACharacter;
class ATargetPoint;
class USoundBase;

UCLASS()
class KONTYR_API AEnemySpawmPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemySpawmPoint();
	//Enemy function
	UFUNCTION(BlueprintCallable, Category = "Spawn Point")
	void ActivateSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//Enemy class
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	TSubclassOf<ACharacter> EnemyClass;
	//Enemy spawn point
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Spawn Point")
	ATargetPoint* SpawnPoint;
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Spawn Point")
	ATargetPoint* EntrancePoint;
	//Spawned Enemy
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	ACharacter* SpawnedEnemy = nullptr;
private:
	//Spawned Enemy check and time
	UPROPERTY(EditAnywhere, Category = "Spawn Point")
	bool bHasSpawned = false;
	UPROPERTY(EditAnywhere, Category = "Spawn Point")
	float SpawnDelay = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Spawn Point")
	FTimerHandle SpawnTimer;

	UFUNCTION(BlueprintCallable, Category = "Spawn Point")
	void SpawnEnemy();
	UFUNCTION(BlueprintCallable, Category = "Spawn Point")
	void StartEntrance();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
