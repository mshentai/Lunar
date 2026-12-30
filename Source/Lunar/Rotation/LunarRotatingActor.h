// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LunarRotatingActor.generated.h"

class USceneComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class USphereComponent;
class ULunarRotationComponent;
/** 通知外部监听者旋转状态发生了变化。 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnLunarRotationChanged,
	bool,
	bNewIsRotating);

UCLASS(Blueprintable)
class LUNAR_API ALunarRotatingActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALunarRotatingActor();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Display")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Display")
	TObjectPtr<UStaticMeshComponent> DisplayMesh;

	/** 检测玩家是否进入旋转触发范围。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Detection")
	TObjectPtr<USphereComponent> ProximitySphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rotation")
	TObjectPtr<ULunarRotationComponent> RotationComponent;

	UPROPERTY(EditAnywhere, BlueprintSetter = SetRotationSpeed, Category = "Display")
	float RotationSpeed = 90.0f;

public:
	/** 开始旋转，使用当前配置的旋转速度。 */
	UFUNCTION(BlueprintCallable, Category = "Display")
	void StartRotation();

	/** 停止旋转，保持当前朝向。 */
	UFUNCTION(BlueprintCallable, Category = "Display")
	void StopRotation();

	/** 当旋转状态改变时，通知所有已绑定的外部监听者。 */
	UPROPERTY(BlueprintAssignable, Category = "Display|Events")
	FOnLunarRotationChanged OnRotationChanged;

	UFUNCTION(BlueprintPure, Category = "Display")
	bool IsRotating() const;

protected:
	/** 旋转状态改变后通知蓝图，由蓝图更新视觉表现。 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Display")
	void OnRotationStateChanged(bool bNewIsRotating);

	/** 游戏开始时绑定范围检测事件。 */
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	/** 处理其他组件进入检测范围的事件。 */
	UFUNCTION()
	void HandleBeginOverlap(
		UPrimitiveComponent *OverlappedComponent,
		AActor *OtherActor,
		UPrimitiveComponent *OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult &SweepResult);

	/** 处理其他组件离开检测范围的事件。 */
	UFUNCTION()
	void HandleEndOverlap(
		UPrimitiveComponent *OverlappedComponent,
		AActor *OtherActor,
		UPrimitiveComponent *OtherComp,
		int32 OtherBodyIndex);

	UFUNCTION(BlueprintSetter)
	void SetRotationSpeed(float NewRotationSpeed);

	void HandleRotationChanged(bool bNewIsRotating);
};
