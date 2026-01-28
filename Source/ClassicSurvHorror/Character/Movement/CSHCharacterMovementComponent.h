// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CSHCharacterMovementComponent.generated.h"

/**
 * Types of movement behavior available for the character.
 *
 * "None" is required as the first value to allow validity checks.
 */
UENUM()
enum class ECharacterMovementBehaviorType : uint8
{
	None, // Non specified enum value
	TankControls,
	AlternativeControls
};

/**
 * Custom character movement component that supports swapping different movement
 * behavior implementations at runtime.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CLASSICSURVHORROR_API UCSHCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCSHCharacterMovementComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	/** Map of available movement behavior instances keyed by behavior type.
	 *
	 * Instanced UObjects are stored here so that the active behavior can be
	 * looked up and used when processing input.
	 */
	UPROPERTY( EditDefaultsOnly, Instanced )
	TMap<ECharacterMovementBehaviorType, class UCharacterMovementBehavior_Base*> MovementBehaviors;

	/** Currently active movement behavior type. Use IsActiveMovementBehaviorValid to
	 * check for correctness before using.
	 */
	UPROPERTY()
	ECharacterMovementBehaviorType ActiveCharacterMovementBehaviorType = ECharacterMovementBehaviorType::None;

public:
	/** Set the active character movement behavior.
	 *
	 * @param NewBehaviorType - Behavior enum value to set. Must not be None for a valid selection.
	 */
	UFUNCTION(BlueprintCallable)
	void SetCharacterMovementBehavior( ECharacterMovementBehaviorType NewBehaviorType );

	/** Process aggregated movement input for forward and right axes.
	 *
	 * @param ForwardValue - Forward axis input value.
	 * @param RightValue - Right axis input value.
	 */
	void ProcessCharacterMovementInput(const float ForwardValue, const float RightValue);

private:
	/** Returns true if the currently active movement behavior instance exists and is valid. */
	bool IsActiveMovementBehaviorValid() const;

	UCharacterMovementBehavior_Base* GetActiveMovementBehavior() const;
};
