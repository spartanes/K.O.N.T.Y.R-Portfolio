// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Documents.generated.h"

class AEnemySpawmPoint;
class UStaticMeshComponent;

USTRUCT(BlueprintType)

struct FDocumentsData 
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documents")
	FName DocumentsID = FName(TEXT("Document_ID"));
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documents")
	FText Title = FText::FromString(TEXT("Creature Report"));
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documents", meta = (MultiLine = true))
	TArray<FText> Pages;
};

UCLASS()
class KONTYR_API ADocuments : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADocuments();
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documents")
	FDocumentsData DocumentsData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documents")
	bool bTaskIsRequired = false;
	
	UFUNCTION(BlueprintCallable)
	void ReadDocument();

	//Spawner for ENemy
	UPROPERTY(EditInstanceOnly, Category = "Spawn Point")
	AEnemySpawmPoint* EnemySpawner = nullptr;

	//========================================================================================================================================================
	virtual void Interact_Implementation(AActor* Caller) override;
	virtual FText GetInteractText_Implementation() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Documents")
	UStaticMeshComponent* DocumentsMesh;
	


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
