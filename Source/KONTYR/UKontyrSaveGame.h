// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "UKontyrSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class KONTYR_API UKontyrSaveGame : public USaveGame
{
	GENERATED_BODY()
	public:
		UKontyrSaveGame();

		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		//Current map
		FName SavedLevelName;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		//coordinates and rotation
		FTransform PlayerTransform;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		//flashlight status
		bool bFlashlightOn;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		//list of found documents
		TArray<FName>CollectedDocumentIDs;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		//narrative triggers
		TArray<FName> CompletedTriggers;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		FString SaveSlotName;
		UPROPERTY(VisibleAnywhere, Category = "SaveData")
		uint32 UserIndex;
};
