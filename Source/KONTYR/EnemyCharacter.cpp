// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "EnemyAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
//========================================================================================================================================================
// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
}
//========================================================================================================================================================
// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}
//========================================================================================================================================================
// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
//========================================================================================================================================================
// Called to bind functionality to input
void AEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
//========================================================================================================================================================
//On Flashlight Hit
void AEnemyCharacter::OnFlashlightHit(AActor* LightSource) 
{
	if (LightSource == nullptr || bBlinded || bRage) 
	{
		return;
	}
	FVector PlayerLocation = LightSource -> GetActorLocation();
	FVector EnemyLocation = GetActorLocation();
	FVector DirFromEnemyToPlayer = (PlayerLocation - EnemyLocation).GetSafeNormal();

	FVector EnemyForward = GetActorForwardVector();
	
	float Dot = FVector::DotProduct(EnemyForward, DirFromEnemyToPlayer);
	if (Dot < 0.5f) 
	{
		return;
	}
	bBlinded = true;
	//Stopped enemy
	GetCharacterMovement()->MaxWalkSpeed = 0.0f;
	
	AAIController* AIFlash = Cast<AAIController>(GetController());
	if (AIFlash != nullptr) 
	{
		UBlackboardComponent* BlackB = AIFlash->GetBlackboardComponent();
		if (BlackB != nullptr) 
		{
			BlackB -> SetValueAsBool(FName("IsBlinded"), true);
			BlackB -> SetValueAsVector(TEXT("LastKnownLocation"), PlayerLocation);
		}
	}
	GetWorldTimerManager().SetTimer(StunTimer, this, &AEnemyCharacter::EndBlinded, 1.5f, false);
}
//========================================================================================================================================================
//Anti - dazzle function
void AEnemyCharacter::EndBlinded() 
{
	bBlinded = false;
	bRage = true;

	
	AAIController* BBoard = Cast<AAIController>(GetController());
	if (BBoard != nullptr) 
	{
		UBlackboardComponent* EBlinded = BBoard->GetBlackboardComponent();
		if (EBlinded != nullptr) 
		{
			EBlinded->SetValueAsBool(FName("IsBlinded"), false);
		}
	}
	
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	GetWorldTimerManager().SetTimer(RageTimer, this, &AEnemyCharacter::EndRage, 6.0f, false);
}
//========================================================================================================================================================
//Rage-ending function
void AEnemyCharacter::EndRage() 
{
	bRage = false;
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
}