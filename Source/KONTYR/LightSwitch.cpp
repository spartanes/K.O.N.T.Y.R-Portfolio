// Fill out your copyright notice in the Description page of Project Settings.


#include "LightSwitch.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Light.h"
#include "Components/LightComponent.h"
#include "KontyrGameInstance.h"

// Sets default values
ALightSwitch::ALightSwitch()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	LightSwitch = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Light Switch"));
	LightSwitch->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	LightSwitch->SetCollisionResponseToAllChannels(ECR_Ignore);
	LightSwitch->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(LightSwitch);
}

// Called when the game starts or when spawned
void ALightSwitch::BeginPlay()
{
	Super::BeginPlay();
//========================================================================================================================================================
//Preservation of the state of light
	UKontyrGameInstance* GI = Cast<UKontyrGameInstance>(GetGameInstance());
	if(!GI)
	{
		return;
	}
	const bool* bInteractLight = GI->HallLight.Find(SwitchID);
	if(bInteractLight)
	{
		bLightIsOn = *bInteractLight;
		if(LightsArray.IsEmpty())
		{
			//Get light component and check it
			if(TestLamp)
			{
				ULightComponent* LightComp = TestLamp->GetLightComponent();
				if(!LightComp)
				{
					return;
				}
				//set visibility
				LightComp->SetVisibility(bLightIsOn);
			}
		}
		else
		{
			//if array is full, we set the visibility
			for(ALight* Lamp : LightsArray)
			{
				if(Lamp)
				{
					ULightComponent* LightOn = Lamp->GetLightComponent();
					if(LightOn)
					{
						LightOn->SetVisibility(bLightIsOn);
					}
				}
			}
		}
	}
	
}

// Called every frame
void ALightSwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
//========================================================================================================================================================
void ALightSwitch::ToggleLight()
{
	//check for an empty array
	if(LightsArray.IsEmpty())
	{
		if(!TestLamp)
		{
			return;
		}
		//get component
		ULightComponent* LightComp = TestLamp->GetLightComponent();
		if(!LightComp)
		{
			return;
		}
		//asigned a value to a local variable
		const bool bWasLightOn = LightComp -> IsVisible();
		LightComp->SetVisibility(!bWasLightOn);
		bLightIsOn = !bWasLightOn;
	}
	else
	{
		bool OnOffLights = false;
		//check if any light is on
		for(ALight* Lamp : LightsArray)
		{
			if(Lamp)
			{
				ULightComponent* LampComp = Lamp->GetLightComponent();
				if(!LampComp)
				{
					continue;
				}
				if(LampComp->IsVisible())
				{
					OnOffLights = true;
					break;
				}
			}
		}
		//Apply new state all lights
		for(ALight* Lamp : LightsArray)
		{
			if(Lamp)
			{
				ULightComponent* LightC = Lamp -> GetLightComponent();
				if(LightC)
				{
					LightC->SetVisibility(!OnOffLights);
				}
			}
		}
		bLightIsOn = !OnOffLights;
	}
	UKontyrGameInstance* GI = Cast<UKontyrGameInstance>(GetGameInstance());
	//Store light state in GameInstance
	if(GI && !SwitchID.IsNone())
	{
		GI->HallLight.Add(SwitchID, bLightIsOn);
	}
}

void ALightSwitch::Interact_Implementation(AActor* Caller)
{
	ToggleLight();
	UE_LOG(LogTemp, Log, TEXT("Light switch pressed"));
}
FText ALightSwitch::GetInteractText_Implementation()
{
	return FText::FromString(TEXT("Toggle Light"));
}
