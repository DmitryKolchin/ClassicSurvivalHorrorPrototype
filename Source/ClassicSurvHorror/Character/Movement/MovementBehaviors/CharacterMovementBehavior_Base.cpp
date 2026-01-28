// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterMovementBehavior_Base.h"

#include "GameFramework/Character.h"

void UCharacterMovementBehavior_Base::InitMovementBehavior(ACharacter* Character)
{
	ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_Base::InitMovementBehavior: Should be implemented in child classes") );
	return;
}

void UCharacterMovementBehavior_Base::ProcessCharacterRightMovement(ACharacter* Character, float Value)
{
	ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_Base::ProcessPawnRightMovement: Should be implemented in child classes") );
	return;
}

FVector UCharacterMovementBehavior_Base::GetCharacterMovementForwardDirection(const ACharacter* Character) const
{
	ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_Base::GetPawnMovementForwardDirection: Should be implemented in child classes") );
	return FVector::ZeroVector;
}

void UCharacterMovementBehavior_Base::ProcessCharacterForwardMovement(ACharacter* Character, const float Value)
{
	FVector ForwardMovementDirection = GetCharacterMovementForwardDirection( Character );
	if ( ForwardMovementDirection.IsNearlyZero() )
	{
		ensureAlwaysMsgf( false, TEXT("UPawnMovementBehavior_Base::ProcessPawnForwardMovement: ForwardMovementDirection is nearly zero!") );
		return;
	}

	Character->AddMovementInput( ForwardMovementDirection, Value );
}
