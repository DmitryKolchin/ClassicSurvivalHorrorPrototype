// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "CameraZone.generated.h"

UCLASS()
class CLASSICSURVHORROR_API ACameraZone : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACameraZone();

protected:
	virtual void BeginPlay();

private:
	/** Box component defining the zone's bounds used to detect overlapping actors.
	 *
	 * This component must be set (initialized in the constructor). Overlap
	 * events on this box are used to add/remove the player to/from the camera
	 * manager's active zone list.
	 */
	UPROPERTY(EditDefaultsOnly, Category="Components")
	TObjectPtr<class UBoxComponent> BoxComponent = nullptr;

	/** The character class that will trigger this camera zone to become active.
	 *
	 * Only actors that are instances of this class (or subclasses) will be
	 * considered when processing overlaps. Defaults to ACharacter.
	 */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ACharacter> PlayerCharacterClass = ACharacter::StaticClass();

	/** Priority of this camera zone when selecting between multiple overlapping zones.
	 *
	 * Higher values indicate higher priority. Used by camera manager to choose
	 * which camera to activate. Defaults to 0.
	 */
	UPROPERTY(EditInstanceOnly, Category="Camera Zone")
	int32 CameraZonePriority = 0;

	/** Mandatory camera actor associated with this zone.
	 *
	 * When this zone is active, the camera manager will consider use this
	 * camera. Should not be a nullptr.
	 */
	UPROPERTY(EditInstanceOnly,  Category="Camera Zone")
	TObjectPtr<ACameraActor> AssociatedCameraActor = nullptr;

public:
	/** Get the priority value for this camera zone.
	 *
	 * @return The integer priority assigned to this zone.
	 */
	int32 GetCameraZonePriority() const;

	/** Get the associated camera actor for this zone.
	 *
	 * @return Pointer to the associated ACameraActor, or nullptr if none is set.
	 */
	ACameraActor* GetAssociatedCameraActor() const;

private:
	/** Handle begin-overlap events for the zone.
	 *
	 * This will check if OtherActor matches PlayerCharacterClass and, if so,
	 * notify the player camera manager (or perform other logic). Both pointers
	 * passed in should be validated before use.
	 *
	 * @param OverlappedActor - Actor that registered the overlap (this zone); must be valid.
	 * @param OtherActor - Actor that began overlapping the zone; must be valid.
	 */
	UFUNCTION()
	void ProcessCameraZoneBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);

	/** Handle end-overlap events for the zone.
	 *
	 * This will check if OtherActor matches PlayerCharacterClass and, if so,
	 * notify the player camera manager that the player left the zone. Both
	 * pointers passed in should be validated before use.
	 *
	 * @param OverlappedActor - Actor that registered the overlap (this zone); must be valid.
	 * @param OtherActor - Actor that ended overlapping the zone; must be valid.
	 */
	UFUNCTION()
	void ProcessCameraZoneEndOverlap(AActor* OverlappedActor, AActor* OtherActor);
};
