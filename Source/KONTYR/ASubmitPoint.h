// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "ASubmitPoint.generated.h"

class UStaticMeshComponent;
UCLASS()
class KONTYR_API AASubmitPoint : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AASubmitPoint();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SubmitPoint")
	UStaticMeshComponent* SubmitMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere)
	
	FName RequiredDocumentsID;
	
	UFUNCTION(BlueprintCallable)
	void TrySubmitDocuments();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Documents")
	bool bIsSubmitted{ false };
	//========================================================================================================================================================
	//On Episode Completed
	UFUNCTION(BlueprintImplementableEvent)
	void OnEpisodeCompleted();

	virtual void Interact_Implementation(AActor* Caller) override;
	virtual FText GetInteractText_Implementation() override;
};
