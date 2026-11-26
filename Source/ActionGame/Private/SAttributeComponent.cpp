// Fill out your copyright notice in the Description page of Project Settings.


#include "SAttributeComponent.h"

#include "GameFramework/Character.h"

// Sets default values for this component's properties
USAttributeComponent::USAttributeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	Health = 100;
	// ...
}

bool USAttributeComponent::ApplyHealthChange(float Delta, AActor* Instigator)
{
	int OldHealth = Health;
	Health = FMath::Clamp( Health + Delta, 0, GetDefault<USAttributeComponent>()->Health);

	if (!FMath::IsNearlyEqual(OldHealth, Health))
	{
		OnHealthChanged.Broadcast(Instigator, this, Health, Delta);
		return true;
	}
	
	return false;
}

