// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterMovementBehavior_Base.h"
#include "CharacterMovementBehavior_TankControls.generated.h"

/**
 * Tank-style movement behavior.
 *
 * This behavior rotates the character based on input (like classic tank controls)
 * and applies movement accordingly. It overrides the base behavior's forward
 * direction handling to use character rotation.
 */
UCLASS()
class CLASSICSURVHORROR_API UCharacterMovementBehavior_TankControls : public UCharacterMovementBehavior_Base
{
	GENERATED_BODY()

public:
	/** Initialize tank controls specific settings for the character.
	 *
	 * @param Character - The character to initialize; must be valid.
	 */
	virtual void InitMovementBehavior(ACharacter* Character) override;

	/** Handle horizontal input for tank controls.
	 *
	 * @param Character - The character receiving the input; must be valid.
	 * @param Value - Input magnitude for turning.
	 */
	virtual void ProcessCharacterRightMovement(ACharacter* Character, float Value) override;

protected:
	/** Return forward direction based on the character's facing (rotation) for tank controls.
	 *
	 * @param Character - The character to query; must be valid.
	 */
	virtual FVector GetCharacterMovementForwardDirection(const ACharacter* Character) const override;

private:
	/** Rotation rate used to rotate the character when processing right/turn input. */
	UPROPERTY( EditDefaultsOnly, Category = "Rotation" )
	float RotationRate = 1.f;
};
