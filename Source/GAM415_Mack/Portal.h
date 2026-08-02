// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/BoxComponent.h"
#include "Portal.generated.h"

// Forward declaration of the project's player character class.
class AGAM415_MackCharacter;

UCLASS()
class GAM415_MACK_API APortal : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for the portal actor's properties.
	APortal();

protected:
	// Called when the game starts or when the portal is spawned.
	virtual void BeginPlay() override;

public:
	// Called every frame.
	virtual void Tick(float DeltaTime) override;

	// Mesh used to display the visible portal surface.
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* mesh;

	// Captures the scene from the perspective of the linked portal.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneCaptureComponent2D* sceneCapture;

	// Stores the image produced by the scene capture component.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextureRenderTarget2D* renderTarget;

	// Collision box used to detect when the player enters the portal.
	UPROPERTY(EditAnywhere)
	UBoxComponent* boxComp;

	// Reference to the portal that this portal is connected to.
	UPROPERTY(EditAnywhere)
	APortal* OtherPortal;

	// Material used to display the captured portal view on the mesh.
	UPROPERTY(EditAnywhere)
	UMaterialInterface* mat;

	// Called when an actor begins overlapping the portal's collision box.
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// Resets the player's teleporting Boolean after the teleport delay.
	UFUNCTION()
	void SetBool(AGAM415_MackCharacter* playerChar);

	// Updates the scene capture location and rotation for the portal view.
	UFUNCTION()
	void UpdatePortals();
};