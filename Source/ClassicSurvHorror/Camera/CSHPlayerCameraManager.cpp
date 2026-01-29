// Fill out your copyright notice in the Description page of Project Settings.

#include "CSHPlayerCameraManager.h"

#include "CameraZone.h"
#include "Camera/CameraActor.h"
#include "GameFramework/Character.h"

void ACSHPlayerCameraManager::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* PlayerCharacter = GetOwningPlayerController()->GetCharacter();
	{
		if ( !IsValid( PlayerCharacter ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::BeginPlay: PlayerCharacter is not valid!") );
			return;
		}
	}

	TArray<AActor*> ActorsOverlappingPlayer;
	PlayerCharacter->GetOverlappingActors( ActorsOverlappingPlayer, ACameraZone::StaticClass() );

	if ( ActorsOverlappingPlayer.Num() == 0 )
	{
		ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::BeginPlay: No CameraZones overlapping PlayerCharacter at begin play!") );
		return;
	}

	for ( auto ActorOverlappingPlayer : ActorsOverlappingPlayer )
	{
		ACameraZone* CameraZone = Cast<ACameraZone>( ActorOverlappingPlayer );
		{
			if ( !IsValid( CameraZone ) )
			{
				ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::BeginPlay: CameraZone is not valid!") );
				continue;
			}
		}

		AddNewActiveCameraZone( CameraZone );
	}
}

bool ACSHPlayerCameraManager::IsCameraZoneActive(ACameraZone* CameraZone) const
{
	if ( !IsValid( CameraZone ) )
	{
		return false;
	}

	for ( auto IteratedZone : ActiveCameraZones )
	{
		if ( IsValid( IteratedZone ) && IteratedZone.Get() == CameraZone )
		{
			return true;
		}
	}
	return false;
}

void ACSHPlayerCameraManager::AddNewActiveCameraZone(ACameraZone* NewCameraZone)
{
	{
		if ( !IsValid( NewCameraZone ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::AddNewActiveCameraZone: NewCameraZone is not valid!") );
			return;
		}
		if ( IsCameraZoneActive( NewCameraZone ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::AddNewActiveCameraZone: NewCameraZone is already in ActiveCameraZones!") );
			return;
		}
	}

	// Clean up any invalid camera zones before adding a new one
	RemoveInvalidCameraZones();

	auto IndexOfFirstCameraWithLessOrEqualPriority = ActiveCameraZones.IndexOfByPredicate( [NewCameraZone ](const TObjectPtr<ACameraZone>& IteratedCameraZone)
	{
		if ( !IsValid( IteratedCameraZone ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::AddNewActiveCameraZone: IteratedCameraZone is not valid!") );
			return false;
		}
		return IteratedCameraZone->GetCameraZonePriority() <= NewCameraZone->GetCameraZonePriority();
	} );
	// If no such camera zone was found, IndexOfFirstCameraWithLessOrEqualPriority will be -1, so we add the new camera zone to the end of the array
	if ( IndexOfFirstCameraWithLessOrEqualPriority == INDEX_NONE )
	{
		ActiveCameraZones.Add( NewCameraZone );
	}
	// Otherwise, we insert the new camera zone before the found index
	else
	{
		ActiveCameraZones.Insert( NewCameraZone, IndexOfFirstCameraWithLessOrEqualPriority );
	}
	UpdateActiveCamera();
}

void ACSHPlayerCameraManager::RemoveActiveCameraZone(ACameraZone* CameraZone)
{
	{
		if ( !IsValid( CameraZone ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::RemoveActiveCameraZone: CameraZone is not valid!") );
			return;
		}
		if ( !IsCameraZoneActive( CameraZone ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::RemoveActive )CameraZone: CameraZone is not in ActiveCameraZones!") );
			return;
		}
	}

	ActiveCameraZones.Remove( CameraZone );
	RemoveInvalidCameraZones();
	UpdateActiveCamera();
}

void ACSHPlayerCameraManager::UpdateActiveCamera()
{
	{
		if ( ActiveCameraZones.Num() == 0 )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::UpdateActiveCamera: No active camera zones to update camera from!") );
			return;
		}
		if ( !IsValid( ActiveCameraZones[ 0 ] ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::UpdateActiveCamera: ActiveCameraZones[0] is not valid!") );
			return;
		}
	}

	ACameraZone* HighestPriorityCameraZone = ActiveCameraZones[ 0 ].Get();
	ACameraActor* HighestPriorityCameraActor = HighestPriorityCameraZone->GetAssociatedCameraActor();
	{
		if ( !IsValid( HighestPriorityCameraActor ) )
		{
			ensureAlwaysMsgf( false, TEXT("ACSHPlayerCameraManager::UpdateActiveCamera: HighestPriorityCameraActor is not valid!") );
			return;
		}
	}
	if ( GetViewTarget() != HighestPriorityCameraActor )
	{
		SetViewTarget( HighestPriorityCameraActor );
	}
}

void ACSHPlayerCameraManager::RemoveInvalidCameraZones()
{
	ActiveCameraZones.RemoveAll( [](TObjectPtr<ACameraZone>& IteratedCameraZone)
	{
		return !IsValid( IteratedCameraZone );
	} );
}
