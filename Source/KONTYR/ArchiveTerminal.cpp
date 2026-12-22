#include "ArchiveTerminal.h"
#include "Components/StaticMeshComponent.h"
#include "KontyrGameInstance.h"

AArchiveTerminal::AArchiveTerminal()
{
    PrimaryActorTick.bCanEverTick = false;

	TerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TerminalMesh"));
	TerminalMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TerminalMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	TerminalMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(TerminalMesh);
}

void AArchiveTerminal::Interact_Implementation(AActor* Caller)
{
    UKontyrGameInstance* GameInstance = GetGameInstance<UKontyrGameInstance>();
    if(GameInstance == nullptr)
    {
        return;
    }
    if(GameInstance->CurrentQuestStage == EQuestStage::GoToArchive)
    {
        GameInstance->SetQuestStage(EQuestStage::GoToInfectedZone);
    }
}

FText AArchiveTerminal::GetInteractText_Implementation()
{
    UKontyrGameInstance* GameInstance = GetGameInstance<UKontyrGameInstance>();
    if(GameInstance == nullptr)
    {
        return FText::GetEmpty();
    }
    if(GameInstance->CurrentQuestStage == EQuestStage::GoToArchive)
    {
        return FText::FromString(TEXT("Accept quest"));
    }
    if(GameInstance->CurrentQuestStage == EQuestStage::GoToInfectedZone)
    {
        return FText::FromString(TEXT("Find the document in contaminated zone"));
    }
    if(GameInstance->CurrentQuestStage == EQuestStage::ReturnDocuments)
    {
        return FText::FromString(TEXT("Submit documents at the archive desk"));
    }
    return FText::GetEmpty();
}