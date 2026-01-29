// Fill out your copyright notice in the Description page of Project Settings.

#include "CameraZone.h"

#include "CSHPlayerCameraManager.h"
#include "Camera/CameraActor.h"
#include "Components/BoxComponent.h"

// Sets default values
ACameraZone::ACameraZone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>( TEXT( "BoxComponent" ) );
	SetRootComponent( BoxComponent );

	OnActorBeginOverlap.AddDynamic( this, &ACameraZone::ProcessCameraZoneBeginOverlap );
	OnActorEndOverlap.AddDynamic( this, &ACameraZone::ProcessCameraZoneEndOverlap );
}

void ACameraZone::BeginPlay()
{
	Super::BeginPlay();

	if ( !IsValid( AssociatedCameraActor ) )
	{
		ensureAlwaysMsgf( false, TEXT("ACameraZone::BeginPlay: AssociatedCameraActor is not valid!") );
		return;
	}
}

int32 ACameraZone::GetCameraZonePriority() const
{
	return CameraZonePriority;
}

ACameraActor* ACameraZone::GetAssociatedCameraActor() const
{
	return AssociatedCameraActor;
}

void ACameraZone::ProcessCameraZoneBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	{
		if ( !PlayerCharacterClass )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: PlayerCharacterClass is not set!") );
			return;
		}
		if ( !IsValid( OtherActor ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: OtherActor is not valid!") );
			return;
		}
	}

	if ( !OtherActor->IsA( PlayerCharacterClass ) )
	{
		return;
	}

	APawn* OverlappedPlayerPawn = Cast<APawn>( OtherActor );
	{
		if ( !IsValid( OverlappedPlayerPawn ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneEndOverlap: OverlappedPlayerPawn is not valid!") );
			return;
		}
	}

	APlayerController* PlayerController = Cast<APlayerController>( OverlappedPlayerPawn->GetController() );
	{
		if ( !IsValid( PlayerController ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneEndOverlap: PlayerController is not valid!") );
			return;
		}
	}

	ACSHPlayerCameraManager* PlayerCameraManager = Cast<ACSHPlayerCameraManager>( PlayerController->PlayerCameraManager );
	{
		if ( !IsValid( PlayerCameraManager ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: PlayerCameraManager is not valid!") );
			return;
		}
	}

	if ( !PlayerCameraManager->IsCameraZoneActive( this ) )
	{
		PlayerCameraManager->AddNewActiveCameraZone( this );
	}
}

void ACameraZone::ProcessCameraZoneEndOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	{
		if ( !PlayerCharacterClass )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: PlayerCharacterClass is not set!") );
			return;
		}
		if ( !IsValid( OtherActor ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: OtherActor is not valid!") );
			return;
		}
	}

	if ( !OtherActor->IsA( PlayerCharacterClass ) )
	{
		return;
	}

	APawn* OverlappedPlayerPawn = Cast<APawn>( OtherActor );
	{
		if ( !IsValid( OverlappedPlayerPawn ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneEndOverlap: OverlappedPlayerPawn is not valid!") );
			return;
		}
	}

	APlayerController* PlayerController = Cast<APlayerController>( OverlappedPlayerPawn->GetController() );
	{
		if ( !IsValid( PlayerController ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneEndOverlap: PlayerController is not valid!") );
			return;
		}
	}

	ACSHPlayerCameraManager* PlayerCameraManager = Cast<ACSHPlayerCameraManager>( PlayerController->PlayerCameraManager );
	{
		if ( !IsValid( PlayerCameraManager ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACameraZone::ProcessCameraZoneBeginOverlap: PlayerCameraManager is not valid!") );
			return;
		}
	}

	if ( PlayerCameraManager->IsCameraZoneActive( this ) )
	{
		PlayerCameraManager->RemoveActiveCameraZone( this );
	}
}
