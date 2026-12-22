// Fill out your copyright notice in the Description page of Project Settings.


#include "UKontyrSaveGame.h"

UKontyrSaveGame::UKontyrSaveGame()
{
    SavedLevelName = FName("Contaminated Zone");
    bFlashlightOn = false;
    SaveSlotName = TEXT("KontyrSaveSlot_01");
    UserIndex = 0;
}