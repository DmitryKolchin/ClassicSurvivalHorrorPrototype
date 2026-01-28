// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CharacterMovementBehavior_Base.generated.h"

/**
 * Base movement behavior for player-controlled characters.
 *
 * This UObject-derived class defines the interface for concrete movement
 * behaviors (e.g. tank-style or alternative controls). Implementations should
 * initialize behavior-specific parameters in InitMovementBehavior and handle
 * movement input in ProcessCharacter* methods.
 */
UCLASS( Abstract, BlueprintType, DefaultToInstanced, EditInlineNew )
class CLASSICSURVHORROR_API UCharacterMovementBehavior_Base : public UObject
{
	GENERATED_BODY()

public:
	/** Initialize movement behavior for the provided character.
	 *
	 * @param Character - The character this behavior will operate on. Must be valid.
	 */
	virtual void InitMovementBehavior(ACharacter* Character);

	/** Process horizontal movement input.
	 *
	 * @param Character - The character receiving the input. Must be valid.
	 * @param Value - Input value
	 */
	virtual void ProcessCharacterRightMovement(ACharacter* Character, float Value);

protected:
	/** Return the forward direction used by this movement behavior for the character.
	 *
	 * @param Character - The character to query. Must be valid.
	 * @return Forward direction vector in world space, or FVector::ZeroVector on error.
	 */
	virtual FVector GetCharacterMovementForwardDirection(const ACharacter* Character) const;

public:
	/** Process forward movement input using the behavior's forward direction.
	 *
	 * @param Character - The character receiving the input. Must be valid.
	 * @param Value - Input value (typically from -1.0 to 1.0).
	 */
	void ProcessCharacterForwardMovement(ACharacter* Character, const float Value);
};
