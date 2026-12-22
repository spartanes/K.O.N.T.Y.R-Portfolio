// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Documents.h"
#include "KontyrGameInstance.generated.h"

//========================================================================================================================================================
UENUM(BlueprintType) enum class EQuestStage : uint8
{
	StartCall, GoToArchive, GoToInfectedZone, ReturnDocuments, Completed
};
//========================================================================================================================================================
UCLASS()
class KONTYR_API UKontyrGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Documents")
	TArray<FDocumentsData> CollectedDocuments;
	//========================================================================================================================================================
	UFUNCTION(BlueprintCallable, Category = "Quests")
	void SetQuestStage(EQuestStage NewStage);
	UFUNCTION(BlueprintCallable, Category = "Quests")
	void ResetGameProgress();
	//========================================================================================================================================================
	//Saved Battery Charge
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battery")
	float SavedBatteryCharge = 100.0f;
	//========================================================================================================================================================
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quests")
	EQuestStage CurrentQuestStage = EQuestStage::StartCall;
	//========================================================================================================================================================
	//Spawn
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Navigation")
	FName NextSpawnTag;
	//========================================================================================================================================================
	//Key
	UPROPERTY(BlueprintReadWrite)
	bool bHasKey = false;
	bool HasKey() const { return bHasKey; }
	void GiveKey() { bHasKey = true; }
	
	UPROPERTY()
	TMap<FName, bool> HallLight;
};

