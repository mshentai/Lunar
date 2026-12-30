// Fill out your copyright notice in the Description page of Project Settings.


#include "LunarRotationComponent.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
ULunarRotationComponent::ULunarRotationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void ULunarRotationComponent::BeginPlay()
{
	Super::BeginPlay();
	if (this->bAutoStart)
	{
		this->StartRotation();
	}
}

void ULunarRotationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AActor* OwnerActor = this->GetOwner();
	if (OwnerActor != nullptr && this->IsRotating()) 
	{
		const float RotationThisFrame = this->RotationSpeed * DeltaTime;
		OwnerActor->AddActorLocalRotation(FRotator(0.0f, RotationThisFrame, 0.0f));
	}
}

void ULunarRotationComponent::StartRotation() 
{
	if (!this->bIsRotating)
	{
		this->bIsRotating = true;
		this->SetComponentTickEnabled(true);
		this->OnRotationChanged.Broadcast(true);
	}
}

void ULunarRotationComponent::StopRotation() 
{
	if (this->bIsRotating)
	{
		this->bIsRotating = false;
		this->SetComponentTickEnabled(false);
		this->OnRotationChanged.Broadcast(false);
	}
}

bool ULunarRotationComponent::IsRotating() const
{
	return this->bIsRotating;
}

void ULunarRotationComponent::SetAutoStart(bool bEnabled)
{
	this->bAutoStart = bEnabled;
}

void ULunarRotationComponent::SetRotationSpeed(float NewRotationSpeed)
{
	this->RotationSpeed = NewRotationSpeed;
}