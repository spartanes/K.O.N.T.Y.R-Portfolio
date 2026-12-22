// Fill out your copyright notice in the Description page of Project Settings.


#include "KontyrCharacter.h"
#include "EnemyCharacter.h"
#include "EnhancedInputComponent.h"
#include "KontyrGameInstance.h"
#include "Perception/AISense_Hearing.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SpotLightComponent.h"
#include "InputAction.h"
#include "Documents.h"
#include "Interactable.h"
#include "KontyrGameInstance.h"
#include "EnemySpawmPoint.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/Controller.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"
#include "Camera/CameraComponent.h"
//========================================================================================================================================================
// Sets default values
AKontyrCharacter::AKontyrCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
	Flashlight->SetupAttachment(GetRootComponent());
	Flashlight->SetVisibility(false);

	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
	//GetCharacterMovement()->SetCrouchedHalfHeight();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = MaxCrouchSpeed;
}
//========================================================================================================================================================
// Called when the game starts or when spawned
void AKontyrCharacter::BeginPlay()
{
	Super::BeginPlay();
	//========================================================================================================================================================
	//Game Stage
	UKontyrGameInstance* GameIns = Cast<UKontyrGameInstance>(GetGameInstance());
	if (GameIns) 
	{
		BatteryCharge = GameIns->SavedBatteryCharge;
	}
	UE_LOG(LogTemp, Log, TEXT("Journal on start: %d"), CollectedDocuments.Num());
	//========================================================================================================================================================
	//Attaching a flashlight to the camera
	UCameraComponent* Camera = FindComponentByClass<UCameraComponent>();
	PlayerCamera = Camera;

	if (PlayerCamera)
	{
		DefaultFOV = PlayerCamera->FieldOfView;
	}

	if (Camera != nullptr && Flashlight != nullptr) 
	{
		Flashlight->AttachToComponent(Camera, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		CurrentFlashlightRotation = Camera->GetComponentRotation();

		Flashlight->SetUsingAbsoluteRotation(true);
		Flashlight->SetWorldRotation(CurrentFlashlightRotation);
	}
	//========================================================================================================================================================
	//Flashlight discharge timer
	GetWorldTimerManager().SetTimer(BatteryDrainTimer, this, &AKontyrCharacter::DrainBattery, 1.0f, true);
	//========================================================================================================================================================
	//Nest Spawn
	TArray <AActor*> PlayerStarts;
	if (GameIns && !GameIns->NextSpawnTag.IsNone())
	{
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);
		for (AActor* Actor : PlayerStarts)
		{
			APlayerStart* PlayerStart = Cast<APlayerStart>(Actor);
			if (PlayerStart && PlayerStart->PlayerStartTag == GameIns->NextSpawnTag)
			{
				SetActorLocationAndRotation(PlayerStart->GetActorLocation(), PlayerStart->GetActorRotation());
				GameIns->NextSpawnTag = NAME_None;
				break;
			}
		}
	}

}
//========================================================================================================================================================
// Called every frame
void AKontyrCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (Flashlight && Flashlight->GetAttachParent())
	{
		const FRotator TargetRotation =
			Flashlight->GetAttachParent()->GetComponentRotation();

		CurrentFlashlightRotation = FMath::RInterpTo(
			CurrentFlashlightRotation,
			TargetRotation,
			DeltaTime,
			FlashlightLagSpeed
		);

		Flashlight->SetWorldRotation(CurrentFlashlightRotation);
	}
	if (PlayerCamera)
	{
		const float Speed = GetVelocity().Size2D();

		const bool bRunning = Speed >= 450.0f
			&& GetCharacterMovement()->IsMovingOnGround();

		const float TargetFOV = bRunning ? SprintFOV : DefaultFOV;

		const float NewFOV = FMath::FInterpTo(
			PlayerCamera->FieldOfView,
			TargetFOV,
			DeltaTime,
			FOVInterpSpeed
		);

		PlayerCamera->SetFieldOfView(NewFOV);
	}
}

// Called to bind functionality to input
//========================================================================================================================================================
//Documents and Flashlight
void AKontyrCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInput != nullptr && FlashlightAction != nullptr)
	{
		EnhancedInput->BindAction(
			FlashlightAction, ETriggerEvent::Started,
			this,
			&AKontyrCharacter::ToggleFlashLight
		);
	}
}
//========================================================================================================================================================
//Flashlight
void AKontyrCharacter::ToggleFlashLight()
{
	//If the charge is less than or equal to zero
	if (BatteryCharge <= 0.0f) 
	{
		return;
	}
	//flashlight functionality
	bIsFlashLightOn = !bIsFlashLightOn;
	Flashlight->SetVisibility(bIsFlashLightOn);
	if (bIsFlashLightOn) 
	{
		GetWorldTimerManager().SetTimer(FlashlightTraceTimer, this, &AKontyrCharacter::CheckFlashlightHit, 0.15f, true);
		UE_LOG(LogTemp, Log, TEXT("FLashlight ON"));
	}
	else 
	{
		GetWorldTimerManager().ClearTimer(FlashlightTraceTimer);
		UE_LOG(LogTemp, Log, TEXT("FLashlight OFF"));
	}
}
//========================================================================================================================================================
//Battery drain
void AKontyrCharacter::DrainBattery() 
{
	if (!bIsFlashLightOn) 
	{
		return;
	}
	BatteryCharge -= BatteryDrainRate;
	
	//zero charge
	if (BatteryCharge <= 0.0f) 
	{
		GetWorldTimerManager().ClearTimer(FlashlightTraceTimer);
		BatteryCharge = 0.0f;
		bIsFlashLightOn = false;
		Flashlight->SetVisibility(false);
	}
}
//========================================================================================================================================================
//Key
void AKontyrCharacter::GiveKey()
{
	UKontyrGameInstance* KeyG = Cast<UKontyrGameInstance>(GetGameInstance());
	if (KeyG)
	{
		const bool bHadKey = HasKey();
		KeyG->GiveKey();

		if (!bHadKey && HasKey())
		{
			OnKeyPickedUp();
		}
	}
}

bool AKontyrCharacter::HasKey()const 
{
	UKontyrGameInstance* GI = Cast<UKontyrGameInstance>(GetGameInstance());
	return GI ? GI->HasKey() : false;
}

AActor* AKontyrCharacter::FindInteractableInView()
{
	FVector ViewLocation;
	FRotator ViewRotation;
	AController* ViewController = GetController();
	if (ViewController == nullptr) 
	{
		return nullptr;
	}
	//It records the camera's position in the first variable, and its rotation in the second.
	ViewController->GetPlayerViewPoint(ViewLocation, ViewRotation);

	float TraceDistance{ 250.0f };

	FVector TraceEnd = ViewLocation + ViewRotation.Vector() * TraceDistance;
	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, ViewLocation, TraceEnd, ECC_Visibility, QueryParams);

	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor && HitActor->Implements<UInteractable>()) 
		{
			return HitActor;
		}
	}

	return nullptr;
}
//========================================================================================================================================================
//Try collect document
void AKontyrCharacter::TryCollectDocument()
{
	//Obtain a game copy
	UKontyrGameInstance* GI = GetGameInstance<UKontyrGameInstance>();
	if (GI == nullptr)
	{
		return;
	}

	AActor* Target = FindInteractableInView();
	if (Target == nullptr)
	{
		return;
	}
	ADocuments* Doc = Cast<ADocuments>(Target);
	if (Doc == nullptr)
	{
		return;
	}
	for (const FDocumentsData& Data : GI->CollectedDocuments)
	{
		if (Data.DocumentsID == Doc->DocumentsData.DocumentsID)
		{
			UE_LOG(LogTemp, Log, TEXT("Document already collected"));
			return;
		}
	}
	GI->CollectedDocuments.Add(Doc->DocumentsData);
	UE_LOG(LogTemp, Log, TEXT("Documents in journal: %d"), GI->CollectedDocuments.Num());
	PendingSpawner = Doc->EnemySpawner;
	Doc->Destroy();
}
//Closed Document
void AKontyrCharacter::OnDocumentClosed() 
{
	if (PendingSpawner) 
	{
		PendingSpawner -> ActivateSpawner();
		PendingSpawner = nullptr;
	}
}
//========================================================================================================================================================
//Make Foot step Noise
void AKontyrCharacter::MakeFootstepNoise()
{
	if (GetCharacterMovement()->IsMovingOnGround() && !bIsCrouched && GetVelocity().Size2D() > 150.0f)
	{
		float CurrentTime = GetWorld()->GetTimeSeconds();
		if (CurrentTime - LastFootStepTime >= FootstepInterval)
		{
			LastFootStepTime = CurrentTime;
			UAISense_Hearing::ReportNoiseEvent(GetWorld(), GetActorLocation(), 1.0f, this, 2500.0f);
		}
	}
}
//========================================================================================================================================================
//Reaction to bright light
void AKontyrCharacter::CheckFlashlightHit()
{
	if (Flashlight != nullptr && Flashlight->IsVisible())
	{
		FVector Start = Flashlight->GetComponentLocation();
		FVector Forward = Flashlight->GetForwardVector();
		FVector End = Start + Forward * Flashlight->AttenuationRadius;
		FHitResult Hit;

		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		bool bHitR = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

		if (bHitR)
		{
			AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Hit.GetActor());
			if (Enemy != nullptr)
			{
				Enemy->OnFlashlightHit(this);
			}
		}
	}
}//========================================================================================================================================================

bool AKontyrCharacter::RechargeBattery(float Amount)
{
	if (BatteryCharge >= 100.0f)
	{
		return false;
	}
	else
	{
		BatteryCharge = FMath::Clamp(BatteryCharge + Amount, 0.0f, 100.0f);
		return true;
	}
}
//========================================================================================================================================================
void AKontyrCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason) 
{
	UKontyrGameInstance* GameIns = Cast<UKontyrGameInstance>(GetGameInstance());
	if (GameIns) 
	{
		GameIns->SavedBatteryCharge = BatteryCharge;
	}
	Super::EndPlay(EndPlayReason);
}
//========================================================================================================================================================
//ESC
void AKontyrCharacter::TogglePause() 
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) 
	{
		return;
	}
	const bool bIsPaused = UGameplayStatics::IsGamePaused(GetWorld());
	if (!bIsPaused) 
	{
		if (PauseMenuWidgetClass) 
		{
			PauseMenuInstance = CreateWidget<UUserWidget>(PC, PauseMenuWidgetClass);
			if (PauseMenuInstance) 
			{
				PauseMenuInstance->AddToViewport();
			}
		}
		UGameplayStatics::SetGamePaused(GetWorld(), true);
		PC->bShowMouseCursor = true;
		FInputModeGameAndUI InputMode;
		if (PauseMenuInstance) 
		{
			InputMode.SetWidgetToFocus(PauseMenuInstance->TakeWidget());
			PC->SetInputMode(InputMode);
		}
	}
	else
	{
		if (PauseMenuInstance) 
		{
			PauseMenuInstance->RemoveFromParent();
			PauseMenuInstance = nullptr;
		}
		UGameplayStatics::SetGamePaused(GetWorld(), false);
		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
	}
}
//========================================================================================================================================================
//Movements
//Start Sprint
void AKontyrCharacter::StartSprint()
{
	if(GetCharacterMovement())
	{
		if(!bIsCrouched && !GetCharacterMovement()->IsFalling())
		{	
			bIsSprinting = true;
			GetCharacterMovement()->MaxWalkSpeed = MaxSprintSpeed;
		}
	}
}
//Stop Sprint
void AKontyrCharacter::StopSprint()
{
	bIsSprinting = false;
	if(!bIsCrouched)
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}
//Toggle Crouch
void AKontyrCharacter::ToggleCrouch()
{
	if(bIsCrouched)
	{
		UnCrouch();
	}
	if(!bIsCrouched)
	{
		if(bIsSprinting)
		{
			StopSprint();
		}
		Crouch();
	}
}