// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "LunarRotationComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnLunarRotationComponentChanged, bool)

UCLASS( ClassGroup=(Lunar), meta=(BlueprintSpawnableComponent) )
class LUNAR_API ULunarRotationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	ULunarRotationComponent();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
	float RotationSpeed = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation")
	bool bAutoStart = true;


public:	

	FOnLunarRotationComponentChanged OnRotationChanged;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Rotation")
	void StartRotation();

	UFUNCTION(BlueprintCallable, Category = "Rotation")
	void StopRotation();

	UFUNCTION(BlueprintPure, Category = "Rotation")
	bool IsRotating() const;

	void SetAutoStart(bool bEnabled);

	void SetRotationSpeed(float NewRotationSpeed);


private:

	UPROPERTY(VisibleInstanceOnly, Category = "Rotation")
	bool bIsRotating = false;
};
