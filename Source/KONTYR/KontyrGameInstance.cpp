// Fill out your copyright notice in the Description page of Project Settings.


#include "KontyrGameInstance.h"


//========================================================================================================================================================
void UKontyrGameInstance::SetQuestStage(EQuestStage NewStage) 
{
	if (NewStage != CurrentQuestStage) 
	{
		CurrentQuestStage = NewStage;
	}
}
//========================================================================================================================================================
void UKontyrGameInstance::ResetGameProgress() 
{
	bHasKey = false;
	SavedBatteryCharge = 100.0f;
	CurrentQuestStage = EQuestStage::StartCall;
	CollectedDocuments.Empty();
	NextSpawnTag = NAME_None;
}

