// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIController.generated.h"
//========================================================================================================================================================
class UBehaviorTree;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;
//class UBlackboardComponent;
//========================================================================================================================================================
UCLASS()
class KONTYR_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	//========================================================================================================================================================
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;
	//========================================================================================================================================================D
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	UAIPerceptionComponent* PerceptionComp;
	//========================================================================================================================================================
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	UAISenseConfig_Hearing* ConfigHearing;
	//========================================================================================================================================================
	UFUNCTION(BlueprintCallable)
	void OnTargetPerceived(AActor* Actor, FAIStimulus Stimulus);
	//========================================================================================================================================================
	//Vision
	UPROPERTY(VisibleAnywhere, Category = "AI")
	UAISenseConfig_Sight* SightConfig;
	virtual void OnMoveCompleted(
		FAIRequestID RequestID,
		const FPathFollowingResult& Result
	) override;
};

