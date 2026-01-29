// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "CSHPlayerCameraManager.generated.h"

class ACameraZone;
/**
 *
 */
UCLASS()
class CLASSICSURVHORROR_API ACSHPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

protected:
	/** Called when the game starts or when spawned; initialize camera manager state here. */
	virtual void BeginPlay() override;

private:
	/** List of currently active camera zones tracked by the manager.
	 *
	 * TObjectPtr is used to hold references to ACameraZone instances. Entries
	 * may become null/invalid (for example, if a zone is destroyed), and the
	 * array is cleaned by RemoveInvalidCameraZones() on every addition/insertion.
	 */
	UPROPERTY()
	TArray<TObjectPtr<ACameraZone>> ActiveCameraZones;

public:
	/** Returns true if the provided camera zone is currently tracked as active.
	 *
	 * @param CameraZone - Pointer to the camera zone to check; must be a valid pointer.
	 * @return true if CameraZone is present in ActiveCameraZones and still valid, false otherwise.
	 */
	bool IsCameraZoneActive(ACameraZone* CameraZone) const;

	/** Add a new camera zone to the active list.
	 *
	 * If the provided zone is invalid or already present, this call has no effect.
	 *
	 * @param NewCameraZone - Camera zone to add; pointer must be valid.
	 */
	void AddNewActiveCameraZone(ACameraZone* NewCameraZone);

	/** Remove a camera zone from the active list.
	 *
	 * If the provided zone is not present, this call has no effect.
	 *
	 * @param CameraZone - Camera zone to remove; pointer must be valid.
	 */
	void RemoveActiveCameraZone(ACameraZone* CameraZone);

private:
	/** Re-evaluate the active camera selection based on the current set of active zones.
	 *
	 * This function typically chooses the highest-priority zone's camera and
	 * blends to it, or falls back to default behavior if none are active.
	 */
	void UpdateActiveCamera();

	/** Remove invalid or null entries from ActiveCameraZones.
	 *
	 * This will iterate the array and remove any TObjectPtr entries that are
	 * null or whose underlying objects are no longer valid to keep the list accurate.
	 */
	void RemoveInvalidCameraZones();
};
