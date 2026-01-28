// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterMovementBehavior_Base.h"
#include "CharacterMovementBehavior_AlternativeControls.generated.h"

/**
 * Alternative movement controls behavior.
 *
 * Uses the current view target to determine forward/right movement directions,
 * enabling camera-relative movement (typical for third-person games).
 */
UCLASS()
class CLASSICSURVHORROR_API UCharacterMovementBehavior_AlternativeControls : public UCharacterMovementBehavior_Base
{
	GENERATED_BODY()

public:
	/** Initialize behavior that uses view-target based directions.
	 *
	 * @param Character - The character to initialize; must be valid.
	 */
	virtual void InitMovementBehavior(ACharacter* Character) override;

	/** Process right movement input in view-target-relative space.
	 *
	 * @param Character - The character receiving the input; must be valid.
	 * @param Value - Input magnitude for right movement.
	 */
	virtual void ProcessCharacterRightMovement(ACharacter* Character, float Value) override;

protected:
	/** Return forward direction based on the current view target.
	 *
	 * @param Character - The character to query; must be valid.
	 * @return Forward vector of the view target or FVector::ZeroVector on error.
	 */
	virtual FVector GetCharacterMovementForwardDirection(const ACharacter* Character) const override;

private:
	/** Helper that returns the actor currently used as the character's view target.
	 *
	 * @param Character - The character whose controller/view we're querying; must be valid.
	 * @return Pointer to the current view target actor, or nullptr on error.
	 */
	float GetCurrentViewTargetYawRotation(const ACharacter* Character) const;
};
