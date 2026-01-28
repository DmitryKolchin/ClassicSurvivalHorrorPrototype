// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterMovementBehavior_TankControls.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterMovementBehavior_TankControls::InitMovementBehavior(ACharacter* Character)
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::InitMovementBehavior: Pawn is not valid!") );
			return;
		}
	}

	UCharacterMovementComponent* CharacterMovementComponent = Character->GetCharacterMovement();
	{
		if ( !IsValid( CharacterMovementComponent ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::InitMovementBehavior: CharacterMovementComponent is not valid!") );
			return;
		}
	}

	CharacterMovementComponent->bOrientRotationToMovement = false;

	AController* Controller = Character->GetController();
	{
		if ( !IsValid( Controller ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::InitMovementBehavior: Controller is not valid!") );
			return;
		}
	}
	// Clearing the controller rotation to match the character's rotation
	Controller->SetControlRotation( Character->GetActorRotation() );

	CharacterMovementComponent->bUseControllerDesiredRotation = true;
}

void UCharacterMovementBehavior_TankControls::ProcessCharacterRightMovement(ACharacter* Character, float Value)
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::ProcessPawnRightMovement: Pawn is not valid!") );
			return;
		}
	}

	AController* Controller = Character->GetController();
	{
		if ( !IsValid( Controller ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::ProcessPawnRightMovement: Controller is not valid!") );
			return;
		}
	}

	Character->AddControllerYawInput( Value * RotationRate );
}

FVector UCharacterMovementBehavior_TankControls::GetCharacterMovementForwardDirection(const ACharacter* Character) const
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_TankControls::GetPawnMovementForwardDirection: Pawn is not valid!") );
			return FVector::ZeroVector;
		}
	}

	return Character->GetActorForwardVector();
}
