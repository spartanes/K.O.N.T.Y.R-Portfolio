// Fill out your copyright notice in the Description page of Project Settings.


#include "HorrorTrigger.h"
#include "Components/BoxComponent.h"
#include "KontyrCharacter.h"

// Sets default values
AHorrorTrigger::AHorrorTrigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);
	
	TriggerBox->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f), true);
	//TriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerBox->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AHorrorTrigger::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AHorrorTrigger::OnTriggerBeginOverlap);
}

// Called every frame
void AHorrorTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

//HorrorTrigger

void AHorrorTrigger::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) 
{
	AKontyrCharacter* Character = Cast<AKontyrCharacter>(OtherActor);

	if (Character) 
	{
		if (!bHasTrigger) {
			bHasTrigger = true;
			UE_LOG(LogTemp, Warning, TEXT("Something is watching you"));
		}
	}
}

