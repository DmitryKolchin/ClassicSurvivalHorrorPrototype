// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterMovementBehavior_AlternativeControls.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterMovementBehavior_AlternativeControls::InitMovementBehavior(ACharacter* Character)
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

	CharacterMovementComponent->bOrientRotationToMovement = true;
	CharacterMovementComponent->bUseControllerDesiredRotation = false;
}

void UCharacterMovementBehavior_AlternativeControls::ProcessCharacterRightMovement(ACharacter* Character, float Value)
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::GetPawnMovementForwardDirection: Pawn is not valid!") );
			return;
		}
	}

	FRotator CurrentViewTargetRotationYawOnly = FRotator( 0.f, GetCurrentViewTargetYawRotation( Character ), 0.f );

	FVector RightMovementDirection = CurrentViewTargetRotationYawOnly.RotateVector( FVector::RightVector );
	if ( RightMovementDirection.IsNearlyZero() )
	{
		ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::ProcessPawnRightMovement: RightMovementDirection is nearly zero!") );
		return;
	}

	Character->AddMovementInput( RightMovementDirection, Value );
}

FVector UCharacterMovementBehavior_AlternativeControls::GetCharacterMovementForwardDirection(const ACharacter* Character) const
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::GetPawnMovementForwardDirection: Pawn is not valid!") );
			return FVector::ZeroVector;
		}
	}

	FRotator CurrentViewTargetRotationYawOnly = FRotator( 0.f, GetCurrentViewTargetYawRotation( Character ), 0.f );

	return CurrentViewTargetRotationYawOnly.RotateVector( FVector::ForwardVector );
}

float UCharacterMovementBehavior_AlternativeControls::GetCurrentViewTargetYawRotation(const ACharacter* Character) const
{
	{
		if ( !IsValid( Character ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::GetPawnMovementForwardDirection: Pawn is not valid!") );
			return -1.f;
		}
	}

	AController* CharacterController = Character->GetController();
	{
		if ( !IsValid( CharacterController ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::GetPawnMovementForwardDirection: CharacterController is not valid!") );
			return -1.f;
		}
	}

	AActor* CurrentViewTarget = CharacterController->GetViewTarget();
	{
		if ( !IsValid( CurrentViewTarget ) )
		{
			ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_AlternativeControls::GetPawnMovementForwardDirection: CurrentViewTarget is not valid!") );
			return -1.f;
		}
	}

	return CurrentViewTarget->GetActorRotation().Yaw;
}
