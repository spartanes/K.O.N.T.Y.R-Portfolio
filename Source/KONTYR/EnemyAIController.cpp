// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
//========================================================================================================================================================
AEnemyAIController::AEnemyAIController()
{
	bAttachToPawn = true;
	//========================================================================================================================================================
	//Perception
	PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception Component"));
	SetPerceptionComponent(*PerceptionComp);
	//========================================================================================================================================================
	//Hearing
	ConfigHearing = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Component"));
	//========================================================================================================================================================
	//Hearing radius
	ConfigHearing->HearingRange = 2500.0f;
	ConfigHearing->DetectionByAffiliation.bDetectEnemies = true;
	ConfigHearing->DetectionByAffiliation.bDetectNeutrals = true;
	ConfigHearing->DetectionByAffiliation.bDetectFriendlies = true;
	//========================================================================================================================================================
	//Pass settings to the perception component
	PerceptionComp->ConfigureSense(*ConfigHearing);
	//========================================================================================================================================================
	//Vision
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));
	//Detection range
	SightConfig->SightRadius = 700.0f;
	//Distance at which an object is lost from sight
	SightConfig->LoseSightRadius = 1500.0f;
	//Narrow viewing angle
	SightConfig->PeripheralVisionAngleDegrees = 65.0f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	PerceptionComp->ConfigureSense(*SightConfig);
	//========================================================================================================================================================	
	//Subscribe to a sound event
	PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceived);
}
//========================================================================================================================================================
void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
}
//========================================================================================================================================================

//The enemy's hearing

void AEnemyAIController::OnTargetPerceived(AActor* Actor, FAIStimulus Stimulus)
{
	if (GetBlackboardComponent() != nullptr)
	{
		if (!Actor || !Actor->ActorHasTag(TEXT("Player")))
		{
			return;
		}
		//Vision test
		if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>()) 
		{
			if (Stimulus.WasSuccessfullySensed()) 
			{
				GetBlackboardComponent()->SetValueAsObject(TEXT("TargetActor"), Actor);
				GetBlackboardComponent()->SetValueAsBool(TEXT("bHasHeardNoise"), false);
				UE_LOG(LogTemp, Log, TEXT("SAW PLAYER!"));
			}
			else 
			{ 
				GetBlackboardComponent()->SetValueAsObject(TEXT("TargetActor"), nullptr);
				if (Actor != nullptr) 
				{
					FVector LastPos = Actor->GetActorLocation();
					if (UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld())) 
					{
						FNavLocation ProjectedLoc;
						if (NavSys->ProjectPointToNavigation(LastPos, ProjectedLoc, FVector(200.0f, 200.0f, 250.0f)))
						{
							LastPos = ProjectedLoc.Location;
						}
					}
					GetBlackboardComponent()->SetValueAsVector(TEXT("TargetLocation"), LastPos);
				}
				GetBlackboardComponent()->SetValueAsBool(TEXT("bHasHeardNoise"), true);
			}
		}
		//Hearing test
		else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Hearing>()) 
		{
			if (Stimulus.WasSuccessfullySensed()) 
			{
				GetBlackboardComponent()->SetValueAsVector(TEXT("TargetLocation"), Stimulus.StimulusLocation);
				GetBlackboardComponent()->SetValueAsBool(TEXT("bHasHeardNoise"), true);
				UE_LOG(LogTemp, Log, TEXT("HEARD SOUND!"));
			}
		}
	}
}
void AEnemyAIController::OnMoveCompleted(
	FAIRequestID RequestID,
	const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);

	UE_LOG(LogTemp, Warning, TEXT("Move Completed: %s"),
		*Result.ToString());
}