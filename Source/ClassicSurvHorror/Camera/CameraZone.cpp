// Fill out your copyright notice in the Description page of Project Settings.

#include "CameraZone.h"

#include "CSHPlayerCameraManager.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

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

	ACSHPlayerCameraManager* PlayerCameraManager = Cast<ACSHPlayerCameraManager>( UGameplayStatics::GetPlayerCameraManager( GetWorld(), 0 ) );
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

	ACSHPlayerCameraManager* PlayerCameraManager = Cast<ACSHPlayerCameraManager>( UGameplayStatics::GetPlayerCameraManager( GetWorld(), 0 ) );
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
