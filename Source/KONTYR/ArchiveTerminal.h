#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "ArchiveTerminal.generated.h"

class UStaticMeshComponent;
UCLASS()
class KONTYR_API AArchiveTerminal : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:
    AArchiveTerminal();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ArchiveTerminal")
	UStaticMeshComponent* TerminalMesh;

    virtual void Interact_Implementation(AActor* Caller) override;
	virtual FText GetInteractText_Implementation() override;
};