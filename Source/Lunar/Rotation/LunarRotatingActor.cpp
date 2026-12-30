// Fill out your copyright notice in the Description page of Project Settings.


#include "LunarRotatingActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "LunarRotationComponent.h"

ALunarRotatingActor::ALunarRotatingActor()
{
	this->PrimaryActorTick.bCanEverTick = false;

	this->SceneRoot =
		this->CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

	this->SceneRoot->SetMobility(EComponentMobility::Movable);
	this->SetRootComponent(this->SceneRoot);

	this->DisplayMesh =
		this->CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DisplayMesh"));

	this->DisplayMesh->SetupAttachment(this->SceneRoot);
	this->DisplayMesh->SetMobility(EComponentMobility::Movable);
	this->DisplayMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	this->ProximitySphere =
		this->CreateDefaultSubobject<USphereComponent>(TEXT("ProximitySphere"));
	this->ProximitySphere->SetupAttachment(this->SceneRoot);
	this->ProximitySphere->InitSphereRadius(250.0f);
	this->ProximitySphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	this->ProximitySphere->SetCollisionObjectType(ECC_WorldDynamic);
	this->ProximitySphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	this->ProximitySphere->SetCollisionResponseToChannel(
		ECC_Pawn,
		ECR_Overlap
	);
	this->ProximitySphere->SetGenerateOverlapEvents(true);

	this->RotationComponent =
		this->CreateDefaultSubobject<ULunarRotationComponent>(TEXT("RotationComponent"));
	this->RotationComponent->SetAutoStart(false);
}

void ALunarRotatingActor::StartRotation()
{
	this->RotationComponent->StartRotation();
}

void ALunarRotatingActor::StopRotation()
{
	this->RotationComponent->StopRotation();
}

void ALunarRotatingActor::HandleRotationChanged(bool bNewIsRotating)
{
	this->OnRotationStateChanged(bNewIsRotating);
	this->OnRotationChanged.Broadcast(bNewIsRotating);
}

void ALunarRotatingActor::BeginPlay()
{
	this->RotationComponent->SetRotationSpeed(this->RotationSpeed);
	this->RotationComponent->SetAutoStart(false);
	this->RotationComponent->OnRotationChanged.AddUObject(this, &ALunarRotatingActor::HandleRotationChanged);
	Super::BeginPlay();
	this->ProximitySphere->OnComponentBeginOverlap.AddDynamic(
		this,
		&ALunarRotatingActor::HandleBeginOverlap
	);
	this->ProximitySphere->OnComponentEndOverlap.AddDynamic(
		this,
		&ALunarRotatingActor::HandleEndOverlap
	);
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (PlayerPawn != nullptr)
	{
		if (this->ProximitySphere->IsOverlappingActor(PlayerPawn))
		{
			this->StartRotation();
		}
	}
}

void ALunarRotatingActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	this->RotationComponent->OnRotationChanged.RemoveAll(this);
	this->ProximitySphere->OnComponentBeginOverlap.RemoveDynamic(this, &ALunarRotatingActor::HandleBeginOverlap);
	this->ProximitySphere->OnComponentEndOverlap.RemoveDynamic(this, &ALunarRotatingActor::HandleEndOverlap);
	Super::EndPlay(EndPlayReason);
}

void ALunarRotatingActor::HandleBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (OtherActor != nullptr && OtherActor == PlayerPawn)
	{
		if (this->ProximitySphere->IsOverlappingActor(PlayerPawn))
		{
			this->StartRotation();
		}
	}
}

void ALunarRotatingActor::HandleEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (OtherActor != nullptr && OtherActor == PlayerPawn)
	{
		if (!this->ProximitySphere->IsOverlappingActor(PlayerPawn))
		{
			this->StopRotation();
		}
	}
}

bool ALunarRotatingActor::IsRotating() const
{
	return this->RotationComponent->IsRotating();
}

void ALunarRotatingActor::SetRotationSpeed(float NewRotationSpeed)
{
	this->RotationComponent->SetRotationSpeed(NewRotationSpeed);
}
