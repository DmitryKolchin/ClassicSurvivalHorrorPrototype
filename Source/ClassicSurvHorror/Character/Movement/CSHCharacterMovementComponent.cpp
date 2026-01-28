// Fill out your copyright notice in the Description page of Project Settings.

#include "CSHCharacterMovementComponent.h"

#include "MovementBehaviors/CharacterMovementBehavior_Base.h"

// Sets default values for this component's properties
UCSHCharacterMovementComponent::UCSHCharacterMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UCSHCharacterMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	SetCharacterMovementBehavior( ECharacterMovementBehaviorType::TankControls );

	// ...
}

void UCSHCharacterMovementComponent::SetCharacterMovementBehavior(ECharacterMovementBehaviorType NewBehaviorType)
{
	{
		if ( NewBehaviorType == ECharacterMovementBehaviorType::None )
		{
			ensureAlwaysMsgf( false, TEXT("UCSHCharacterMovementComponent::SwitchCharacterMovementBehavior: NewBehaviorType is None!") );
			return;
		}
	}

	ActiveCharacterMovementBehaviorType = NewBehaviorType;

	{
		if ( !IsActiveMovementBehaviorValid() )
		{
			ensureAlwaysMsgf( false, TEXT("UCSHCharacterMovementComponent::SwitchCharacterMovementBehavior: Active movement behavior is not valid!") );
			return;
		}
	}
	MovementBehaviors[ ActiveCharacterMovementBehaviorType ]->InitMovementBehavior( GetCharacterOwner() );
}

void UCSHCharacterMovementComponent::ProcessCharacterMovementInput(const float ForwardValue, const float RightValue)
{
	{
		if ( !IsActiveMovementBehaviorValid() )
		{
			ensureAlwaysMsgf( false, TEXT("UCSHCharacterMovementComponent::ProcessCharacterForwardMovement: Active movement behavior is not valid!") );
			return;
		}
	}

	UCharacterMovementBehavior_Base* ActiveMovementBehavior = GetActiveMovementBehavior();

	ActiveMovementBehavior->ProcessCharacterForwardMovement( GetCharacterOwner(), ForwardValue );
	ActiveMovementBehavior->ProcessCharacterRightMovement( GetCharacterOwner(), RightValue );
}

bool UCSHCharacterMovementComponent::IsActiveMovementBehaviorValid() const
{
	if ( ActiveCharacterMovementBehaviorType == ECharacterMovementBehaviorType::None )
	{
		return false;
	}

	if ( !MovementBehaviors.Contains( ActiveCharacterMovementBehaviorType ) )
	{
		return false;
	}

	if ( !IsValid( MovementBehaviors[ ActiveCharacterMovementBehaviorType ] ) )
	{
		return false;
	}

	return true;
}

UCharacterMovementBehavior_Base* UCSHCharacterMovementComponent::GetActiveMovementBehavior() const
{
	return MovementBehaviors[ ActiveCharacterMovementBehaviorType ];
}
