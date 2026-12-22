// Fill out your copyright notice in the Description page of Project Settings.

#include "ASubmitPoint.h"
#include "Components/StaticMeshComponent.h"
#include "KontyrGameInstance.h"

// Sets default values
AASubmitPoint::AASubmitPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SubmitMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SubmitPoint"));
	SubmitMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SubmitMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	SubmitMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(SubmitMesh);

}
//========================================================================================================================================================
// Called when the game starts or when spawned
void AASubmitPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AASubmitPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
//========================================================================================================================================================
//Checking the log for the presence of a document
void AASubmitPoint::TrySubmitDocuments() 
{
	//Removing infinite document nesting
	if (bIsSubmitted) 
	{
		UE_LOG(LogTemp, Log, TEXT("Already submitted"));
		return;
	}
	UKontyrGameInstance* SubPoint = GetGameInstance<UKontyrGameInstance>();
	if (SubPoint == nullptr) 
	{
		return;
	}
	for (const FDocumentsData& Data : SubPoint->CollectedDocuments) 
	{
		if (Data.DocumentsID == RequiredDocumentsID)
		{
			UE_LOG(LogTemp, Log, TEXT("Episode complete"));
			OnEpisodeCompleted();
			bIsSubmitted = true;
			return;
		}
	}
	UE_LOG(LogTemp, Log, TEXT("Missing documents"));
}
void AASubmitPoint::Interact_Implementation(AActor* Caller) 
{
	TrySubmitDocuments();
}
FText AASubmitPoint::GetInteractText_Implementation()
{
	if (bIsSubmitted == true) 
	{
		return FText::GetEmpty();
	}
	return FText::FromString(TEXT("Submit documents"));
}