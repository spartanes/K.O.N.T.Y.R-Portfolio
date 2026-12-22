// Fill out your copyright notice in the Description page of Project Settings.


#include "KeyPickup.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "KontyrCharacter.h"

// Sets default values
AKeyPickup::AKeyPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	KeyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeyMesh"));
	SetRootComponent(KeyMesh);

	InteractionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBox"));
	InteractionBox->SetupAttachment(KeyMesh);

	KeyMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	KeyMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	KeyMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	InteractionBox->SetBoxExtent(FVector(100.0f));
	InteractionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	InteractionBox->SetGenerateOverlapEvents(true);

}

// Called when the game starts or when spawned
void AKeyPickup::BeginPlay()
{
	Super::BeginPlay();
	InteractionBox->OnComponentBeginOverlap.AddDynamic(
		this,
		&AKeyPickup::OnInteractionBeginOverlap);
}

// Called every frame
void AKeyPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKeyPickup::OnInteractionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) 
{
	AKontyrCharacter* Character = Cast<AKontyrCharacter>(OtherActor);

	if (Character) 
	{
		if (!Character->HasKey())
		{
			Character->GiveKey();
			Destroy();
		}
		else { UE_LOG(LogTemp, Warning, TEXT("Already have a key!")) }
	}
}

void AKeyPickup::Interact_Implementation(AActor* Caller) 
{
	AKontyrCharacter* KeyPick = Cast<AKontyrCharacter>(Caller);
	if (KeyPick) 
	{
		if (!KeyPick->HasKey()) 
		{
			KeyPick->GiveKey();
			Destroy();
		}
	}
}

FText AKeyPickup::GetInteractText_Implementation()
{
	return FText::FromString(TEXT("Pick up key"));
}

