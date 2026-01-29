// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CameraZone.generated.h"

UCLASS()
class CLASSICSURVHORROR_API ACameraZone : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACameraZone();

private:
	UPROPERTY(EditDefaultsOnly, Category="Components")
	TObjectPtr<class UBoxComponent> BoxComponent = nullptr;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AActor> PlayerCharacterClass;

	UPROPERTY(EditInstanceOnly)
	int32 CameraZonePriority = 0;

	UPROPERTY(EditInstanceOnly)
	TObjectPtr<ACameraActor> AssociatedCameraActor = nullptr;

public:
	int32 GetCameraZonePriority() const;

	ACameraActor* GetAssociatedCameraActor() const;

private:
	UFUNCTION()
	void ProcessCameraZoneBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);

	UFUNCTION()
	void ProcessCameraZoneEndOverlap(AActor* OverlappedActor, AActor* OtherActor);
};

