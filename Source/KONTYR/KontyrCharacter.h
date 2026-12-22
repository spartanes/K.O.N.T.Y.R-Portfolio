// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "Documents.h"
#include "KontyrCharacter.generated.h"

class AEnemySpawmPoint;
class UCameraComponent;

UCLASS()
class KONTYR_API AKontyrCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AKontyrCharacter();
	//Flashlight
	UFUNCTION(BlueprintPure, Category = "Flashlight")
	float GetBatteryCharge() const { return BatteryCharge; }
	UFUNCTION(BlueprintCallable, Category = "Flashlight")
	bool RechargeBattery(float Amount);
	//Key
	UFUNCTION(BlueprintPure, Category = "Key")
	bool HasKey()const;
	UFUNCTION(BlueprintCallable, Category = "Key")
	void GiveKey();
	UFUNCTION(BlueprintImplementableEvent, Category = "Quest")
	void OnKeyPickedUp();
	
	//Documents
	UFUNCTION(BlueprintCallable)
	AActor* FindInteractableInView();
	//Spawn Enemy
	UPROPERTY()
	AEnemySpawmPoint* PendingSpawner = nullptr;
	UFUNCTION(BlueprintCallable, Category = "Spawn Point")
	void OnDocumentClosed();
	//========================================================================================================================================================
	//Documents 
	//Start storing collected documents on the character.
	UPROPERTY(BlueprintReadOnly, Category = "Documents")
	TArray<FDocumentsData> CollectedDocuments;
	//========================================================================================================================================================
	//ESC
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> PauseMenuWidgetClass;
	//Save the link to the created widget and avoid generating duplicates when accessing it again.
	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenuInstance;
	UFUNCTION(BlueprintCallable, Category = "UI")
	void TogglePause();
	//========================================================================================================================================================	
	//Movement
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 300.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxCrouchSpeed = 150.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxSprintSpeed = 600.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting = false;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//========================================================================================================================================================
	//Flashlight
	bool bIsFlashLightOn{ false };
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BatteryCharge = 100.0f; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BatteryDrainRate = 1.0f;
	FTimerHandle BatteryDrainTimer;
	//========================================================================================================================================================	
	//Key
	bool bHasKey{ false };

	void ToggleFlashLight(); //FlashLight function
	void DrainBattery(); //Battery drain function

	UPROPERTY(VisibleAnywhere, Category = "Flashlight")
	class USpotLightComponent* Flashlight{ nullptr };
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* FlashlightAction{ nullptr };
	
	//========================================================================================================================================================
	//Enemy
	//Time of the last step
	UFUNCTION(BlueprintCallable, Category = "Stealth")
	void MakeFootstepNoise();
	float LastFootStepTime = 0.0f;
	UPROPERTY(EditAnywhere, Category = "Stealth")
	float FootstepInterval = 0.5f;
	//========================================================================================================================================================
	//Reaction to bright light

	FTimerHandle FlashlightTraceTimer;

	void CheckFlashlightHit();
	
	//========================================================================================================================================================	
	//Movement
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void StartSprint();
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void StopSprint();
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void ToggleCrouch();
	//========================================================================================================================================================
	//End Play
	void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
private:
	UPROPERTY(EditAnywhere, Category = "Flashlight|Lag")
	float FlashlightLagSpeed = 8.0f;

	FRotator CurrentFlashlightRotation = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, Category = "Camera|FOV")
	float SprintFOV = 96.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|FOV")
	float FOVInterpSpeed = 5.0f;

	float DefaultFOV = 90.0f;

	UPROPERTY(Transient)
	TObjectPtr<UCameraComponent> PlayerCamera = nullptr;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void TryCollectDocument();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
