// Fill out your copyright notice in the Description page of Project Settings.

#include "CSHPlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Movement/CSHCharacterMovementComponent.h"

class UEnhancedInputLocalPlayerSubsystem;
// Sets default values
ACSHPlayerCharacter::ACSHPlayerCharacter(const FObjectInitializer& ObjectInitializer) :
Super( ObjectInitializer.SetDefaultSubobjectClass<UCSHCharacterMovementComponent>( ACharacter::CharacterMovementComponentName ) )
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ACSHPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}


// Called to bind functionality to input
void ACSHPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent( PlayerInputComponent );

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>( PlayerInputComponent );

	{
		if ( !IsValid( EnhancedInputComponent ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCharacter::SetupPlayerInputComponent: EnhancedInputComponent is not valid!") );
			return;
		}
	}

	EnhancedInputComponent->BindAction( CharacterInputData.MovementInputAction, ETriggerEvent::Triggered, this, &ACSHPlayerCharacter::Move );
}

void ACSHPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy( NewController );

	// Add Input Mapping Context
	APlayerController* PlayerController = Cast<APlayerController>( GetController() );
	{
		if ( !IsValid( PlayerController ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCharacter::PossessedBy: PlayerController is not valid!") );
			return;
		}
	}

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
	{
		if ( !IsValid( LocalPlayer ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCharacter::PossessedBy: LocalPlayer is not valid!") );
			return;
		}
	}

	UEnhancedInputLocalPlayerSubsystem* LocalPlayerSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	{
		if ( !IsValid( LocalPlayerSubsystem ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCharacter::PossessedBy: LocalPlayerSubsystem is not valid!") );
			return;
		}
	}

	LocalPlayerSubsystem->AddMappingContext( CharacterInputData.InputMappingContext, CharacterInputData.InputMappingPriority );
}

void ACSHPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick( DeltaSeconds );
}

void ACSHPlayerCharacter::Move(const FInputActionValue& MovementInputValue)
{
	const FVector2D MovementVector = MovementInputValue.Get<FVector2D>();

	UCSHCharacterMovementComponent* CSHCharacterMovementComponent = Cast<UCSHCharacterMovementComponent>( GetCharacterMovement() );
	{
		if ( !IsValid( CSHCharacterMovementComponent ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCharacter::Move: CSHCharacterMovementComponent is not valid!") );
			return;
		}
	}

	CSHCharacterMovementComponent->ProcessCharacterMovementInput( MovementVector.Y,
	                                                              MovementVector.X );
}
