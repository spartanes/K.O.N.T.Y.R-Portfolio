#include "KontyrSaveSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
//========================================================================================================================================================
//Create New Save
void UKontyrSaveSubsystem::CreateNewSave()
{
    CurrentSaveData  = Cast<UKontyrSaveGame>(UGameplayStatics::CreateSaveGameObject(UKontyrSaveGame::StaticClass()));
}
//========================================================================================================================================================
//Save Game to disk
bool UKontyrSaveSubsystem::SaveGameToDisk(ACharacter* PlayerCharacter)
{
    if(CurrentSaveData == nullptr)
    {
        CreateNewSave();
        if(CurrentSaveData == nullptr)
        {
            return false;
        }   
    }
    CurrentSaveData ->SavedLevelName = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
    if(PlayerCharacter!=nullptr)
    {
        CurrentSaveData->PlayerTransform = PlayerCharacter->GetActorTransform();
    }
    return UGameplayStatics::SaveGameToSlot(CurrentSaveData, CurrentSaveData->SaveSlotName, CurrentSaveData->UserIndex);
}
//========================================================================================================================================================
//Load game from disk
bool UKontyrSaveSubsystem::LoadGameFromDisk()
{
    UKontyrSaveGame* LoadedSave = Cast<UKontyrSaveGame>(UGameplayStatics::LoadGameFromSlot (TEXT("KontyrSaveSlot_01"), 0));
    if(LoadedSave == nullptr)
    {
        return false;
    }
    CurrentSaveData = LoadedSave;
    return true;
}
//========================================================================================================================================================
//Apply Loaded state to player
void UKontyrSaveSubsystem::ApplyLoadedStateToPlayer(ACharacter* PlayerCharacter)
{
    if(CurrentSaveData == nullptr || PlayerCharacter == nullptr)
    {
        return;
    }
    FName CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
    if(CurrentLevelName != CurrentSaveData->SavedLevelName)
    {
        return;
    }
    PlayerCharacter -> SetActorTransform(CurrentSaveData -> PlayerTransform, false, nullptr, ETeleportType::TeleportPhysics);
    AController* Controller = PlayerCharacter->GetController();
    if(Controller)
    {
        Controller->SetControlRotation(CurrentSaveData->PlayerTransform.Rotator());
    }
}
//========================================================================================================================================================
//Register document collected
void UKontyrSaveSubsystem::RegisterDocumentCollected(FName DocumentID)
{
    if(CurrentSaveData == nullptr)
    {
        CreateNewSave();
    }
    if(CurrentSaveData == nullptr)
    {
        return;
    }
    CurrentSaveData -> CollectedDocumentIDs.AddUnique(DocumentID);
}
//========================================================================================================================================================
//Document collected
bool UKontyrSaveSubsystem::IsDocumentCollected(FName DocumentID)const
{
    if(CurrentSaveData == nullptr)
    {
        return false;
    }
    return CurrentSaveData -> CollectedDocumentIDs.Contains(DocumentID);
}
//========================================================================================================================================================
//Trigger completed
void UKontyrSaveSubsystem::RegisterTriggerCompleted(FName TriggerID)
{
    if(CurrentSaveData == nullptr)
    {
        CreateNewSave();
    }
    if(CurrentSaveData == nullptr)
    {
        return;
    }
    CurrentSaveData -> CompletedTriggers.AddUnique(TriggerID);
}
bool UKontyrSaveSubsystem::IsTriggerCompleted(FName TriggerID)const
{
    if(CurrentSaveData == nullptr)
    {
        return false;
    }
    return CurrentSaveData -> CompletedTriggers.Contains(TriggerID);
}