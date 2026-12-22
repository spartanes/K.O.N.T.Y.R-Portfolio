// Fill out your copyright notice in the Description page of Project Settings.


#include "Documents.h"
#include "KontyrCharacter.h"
#include "KontyrGameInstance.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ADocuments::ADocuments()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	DocumentsMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DocumentsMesh"));
	SetRootComponent(DocumentsMesh);
}
//========================================================================================================================================================
// Called when the game starts or when spawned
void ADocuments::BeginPlay()
{
	Super::BeginPlay();

	//Quest document
	if(!bTaskIsRequired)
	{
		return;
	}
	UKontyrGameInstance* GI = Cast<UKontyrGameInstance>(GetGameInstance());
	if(!GI)
	{
		return;
	}
	
	if(GI->CurrentQuestStage != EQuestStage::GoToInfectedZone)
	{
		Destroy();
		return;
	}
	for(const FDocumentsData& Data : GI->CollectedDocuments)
	{
		if(Data.DocumentsID == DocumentsData.DocumentsID)
		{
			Destroy();
			return;
		}
	}
	
}
//========================================================================================================================================================
// Called every frame
void ADocuments::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
//========================================================================================================================================================
void ADocuments::ReadDocument() 
{
	UE_LOG(LogTemp, Warning, TEXT("Document opened"));
}
//========================================================================================================================================================
//Interaction document
void ADocuments::Interact_Implementation(AActor* Caller)
{
	AKontyrCharacter* ReadDoc = Cast<AKontyrCharacter>(Caller);
	if (ReadDoc) 
	{
		ReadDoc-> PendingSpawner = EnemySpawner;
		UKontyrGameInstance* GI = Cast<UKontyrGameInstance>(GetGameInstance());
		if (GI) 
		{
			GI->CollectedDocuments.Add(DocumentsData);
			if (bTaskIsRequired && GI->CurrentQuestStage == EQuestStage::GoToInfectedZone)
			{
				GI->SetQuestStage(EQuestStage::ReturnDocuments);
			}
		}
	}
	ReadDocument();
}
//========================================================================================================================================================
//Interact Text
FText ADocuments::GetInteractText_Implementation()
{
	return FText::FromString(TEXT("Read Document"));
}