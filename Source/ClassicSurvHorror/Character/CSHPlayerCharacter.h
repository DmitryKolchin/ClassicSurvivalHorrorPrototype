// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CSHPlayerCharacter.generated.h"

struct FInputActionValue;
class UInputAction;
class UInputMappingContext;

/**
 * Struct containing input mapping and related data for the player character.
 *
 * This BlueprintType USTRUCT is used to configure input mapping assets and
 * priorities for the Enhanced Input system.
 */
USTRUCT( BlueprintType )
struct FCharacterInputData
{
	GENERATED_BODY()

	/** Input mapping context asset used by this character. */
	UPROPERTY( EditDefaultsOnly )
	UInputMappingContext* InputMappingContext = nullptr;

	/** Priority used when adding the input mapping context to the local player input stack. */
	UPROPERTY( EditDefaultsOnly )
	int32 InputMappingPriority = 0;

	/** Action used for movement input (typically a Vector2 action). */
	UPROPERTY( EditDefaultsOnly )
	UInputAction* MovementInputAction = nullptr;
};

/**
 * Player character class for the Classic Survival Horror prototype.
 *
 * Handles input binding and forwards movement input to the movement component.
 */
UCLASS()
class CLASSICSURVHORROR_API ACSHPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACSHPlayerCharacter(const FObjectInitializer& ObjectInitializer);

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Called when the character is possessed by a controller. */
	virtual void PossessedBy(AController* NewController) override;

	/** Tick override for per-frame logic. */
	virtual void Tick(float DeltaSeconds) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	/** Input configuration for this character. */
	UPROPERTY( EditDefaultsOnly, Category="Input" )
	FCharacterInputData CharacterInputData;

private:
	/** Callback for handling movement input from Enhanced Input.
	 *
	 * @param MovementInputValue - Input value containing movement vector data.
	 */
	UFUNCTION()
	void Move(const FInputActionValue& MovementInputValue);
};
