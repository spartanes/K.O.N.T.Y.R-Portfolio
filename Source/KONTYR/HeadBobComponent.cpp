// Fill out your copyright notice in the Description page of Project Settings.


#include "HeadBobComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values for this component's properties
UHeadBobComponent::UHeadBobComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}


// Called when the game starts
void UHeadBobComponent::BeginPlay()
{
	Super::BeginPlay();

    Character = Cast<ACharacter>(GetOwner());

    if (!Character)
    {
        return;
    }

    Camera = Character->FindComponentByClass<UCameraComponent>();

    if (!Camera)
    {
        return;
    }

    BaseLocation = Camera->GetRelativeLocation();
	
}


// Called every frame
void UHeadBobComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!Character || !Camera)
    {
        return;
    }

    const float Speed = Character->GetVelocity().Size2D();

    const bool bMoving = Speed > 10.0f;
    const bool bRunning = bMoving && Speed >= RunThreshold;

    const auto* Movement = Character->GetCharacterMovement();

    const bool bGrounded = Movement && Movement->IsMovingOnGround();

    float TargetAmplitude = IdleAmplitude;
    float TargetFrequency = 0.25f;

    if (bRunning)
    {
        TargetAmplitude = RunAmplitude;
        TargetFrequency = 2.6f;
    }
    else if (bMoving)
    {
        TargetAmplitude = WalkAmplitude;
        TargetFrequency = 1.65f;
    }

    if (!bBobEnabled || !bGrounded)
    {
        TargetAmplitude = 0.0f;
    }
    Amplitude = FMath::FInterpTo(Amplitude, TargetAmplitude, DeltaTime, BlendSpeed);
    Frequency = FMath::FInterpTo(Frequency, TargetFrequency, DeltaTime, BlendSpeed);
    const float TargetSide = bMoving ? TargetAmplitude * 0.35f : 0.0f;
    //side z
    SideAmplitude = FMath::FInterpTo(SideAmplitude, TargetSide, DeltaTime, BlendSpeed);
    Phase += DeltaTime * Frequency * 2.0f * PI;
    const float Z = FMath::Sin(Phase) * Amplitude;
    //side y
    const float Y = FMath::Sin(Phase * 0.5f) * SideAmplitude;
    //Camera
    Camera->SetRelativeLocation(BaseLocation + FVector(0.0f, Y, Z));

}

