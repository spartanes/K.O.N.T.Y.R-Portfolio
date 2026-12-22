#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKontyrSaveGame.h"
#include "KontyrSaveSubsystem.generated.h"

class ACharacter;
UCLASS()
class KONTYR_API UKontyrSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UPROPERTY()
    TObjectPtr<UKontyrSaveGame>CurrentSaveData;
    //saving, loading, and returning the player to a saved point
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    void CreateNewSave();
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    bool SaveGameToDisk(ACharacter* PlayerCharacter);
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    bool LoadGameFromDisk();
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    void ApplyLoadedStateToPlayer(ACharacter* PlayerCharacter);
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    void RegisterDocumentCollected(FName DocumentID);
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    bool IsDocumentCollected(FName DocumentID)const;
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    void RegisterTriggerCompleted(FName TriggerID);
    UFUNCTION(BlueprintCallable, Category = "Kontyr|Save")
    bool IsTriggerCompleted(FName TriggerID)const;
};