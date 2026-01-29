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
	void BeginPlay() override;

private:
	UPROPERTY()
	TArray<TWeakObjectPtr<ACameraZone>> ActiveCameraZones;

public:
	bool IsCameraZoneActive(ACameraZone* CameraZone) const;

	void AddNewActiveCameraZone(ACameraZone* NewCameraZone);

	void RemoveActiveCameraZone(ACameraZone* CameraZone);

private:
	void UpdateActiveCamera();
};
