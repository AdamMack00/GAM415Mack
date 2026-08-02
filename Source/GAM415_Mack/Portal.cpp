// Fill out your copyright notice in the Description page of Project Settings.

#include "Portal.h"
#include "GAM415_MackCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for the portal actor.
APortal::APortal()
{
	// Allows the portal actor to run its Tick function every frame.
	PrimaryActorTick.bCanEverTick = true;

	// Creates the portal's visible mesh.
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");

	// Creates the collision box used to detect when the player enters the portal.
	boxComp = CreateDefaultSubobject<UBoxComponent>("Box Comp");

	// Creates the scene capture component used to display the view from the other portal.
	sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>("Capture");

	// Uses the collision box as the root component of the portal actor.
	RootComponent = boxComp;

	// Attaches the portal mesh to the collision box.
	mesh->SetupAttachment(boxComp);

	// Attaches the scene capture component to the portal mesh.
	sceneCapture->SetupAttachment(mesh);

	// Prevents the portal mesh from physically blocking or colliding with other objects.
	mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
}

// Called when the game starts or when the portal is spawned.
void APortal::BeginPlay()
{
	Super::BeginPlay();

	// Connects the collision box overlap event to the OnOverlapBegin function.
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &APortal::OnOverlapBegin);

	// Prevents the portal mesh from appearing inside its own scene capture.
	mesh->SetHiddenInSceneCapture(true);

	// Applies the selected portal material to the mesh if one was assigned.
	if (mat)
	{
		mesh->SetMaterial(0, mat);
	}
}

// Called every frame.
void APortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Updates the scene capture location and rotation to match the player camera.
	UpdatePortals();
}

// Called when another actor begins overlapping the portal's collision box.
void APortal::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	// Attempts to cast the overlapping actor to the project's player character class.
	AGAM415_MackCharacter* playerChar =
		Cast<AGAM415_MackCharacter>(OtherActor);

	// Continues only if the overlapping actor is the player character.
	if (playerChar)
	{
		// Makes sure this portal has another portal assigned as its destination.
		if (OtherPortal)
		{
			// Prevents the player from repeatedly teleporting between both portals.
			if (!playerChar->isTeleporting)
			{
				// Marks the player as currently teleporting.
				playerChar->isTeleporting = true;

				// Gets the location of the destination portal.
				FVector loc = OtherPortal->GetActorLocation();

				// Moves the player to the destination portal.
				playerChar->SetActorLocation(loc);

				// Creates a timer handle and delegate used to reset the teleporting Boolean.
				FTimerHandle TimerHandle;
				FTimerDelegate TimerDelegate;

				// Connects the timer delegate to SetBool and passes the player character.
				TimerDelegate.BindUFunction(this, "SetBool", playerChar);

				// Calls SetBool after one second so the player can teleport again.
				GetWorld()->GetTimerManager().SetTimer(
					TimerHandle,
					TimerDelegate,
					1,
					false
				);
			}
		}
	}
}

// Resets the player's teleporting state after the timer finishes.
void APortal::SetBool(AGAM415_MackCharacter* playerChar)
{
	// Makes sure the player character reference is still valid.
	if (playerChar)
	{
		// Allows the player to use a portal again.
		playerChar->isTeleporting = false;
	}
}

// Updates the portal's scene capture to display the view from the linked portal.
void APortal::UpdatePortals()
{
	// Calculates the positional difference between this portal and the linked portal.
	FVector Location =
		this->GetActorLocation() - OtherPortal->GetActorLocation();

	// Gets the current location of the player's camera.
	FVector camLocation =
		UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)
		->GetTransformComponent()
		->GetComponentLocation();

	// Gets the current rotation of the player's camera.
	FRotator camRotation =
		UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)
		->GetTransformComponent()
		->GetComponentRotation();

	// Offsets the camera location based on the distance between the two portals.
	FVector CombinedLocation = camLocation + Location;

	// Moves and rotates the scene capture to create the portal's displayed view.
	sceneCapture->SetWorldLocationAndRotation(
		CombinedLocation,
		camRotation
	);
}