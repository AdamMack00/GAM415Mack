// Fill out your copyright notice in the Description page of Project Settings.

#include "CubeDMIMod.h"
#include "GAM415_MackCharacter.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

// Sets default values for the actor
ACubeDMIMod::ACubeDMIMod()
{
	// Enable Tick() so this actor can update every frame if needed
	PrimaryActorTick.bCanEverTick = true;

	// Create the collision box and cube mesh components
	boxComp = CreateDefaultSubobject<UBoxComponent>("Box Component");
	cubeMesh = CreateDefaultSubobject<UStaticMeshComponent>("Cube Mesh");

	// Make the collision box the root component and attach the cube mesh to it
	RootComponent = boxComp;
	cubeMesh->SetupAttachment(boxComp);
}

// Called when the game starts or when the actor is spawned
void ACubeDMIMod::BeginPlay()
{
	Super::BeginPlay();

	// Bind the overlap event to the OnOverlapBegin function
	boxComp->OnComponentBeginOverlap.AddDynamic(
		this,
		&ACubeDMIMod::OnOverlapBegin
	);

	// Create a dynamic material instance from the assigned base material
	if (baseMat)
	{
		dmiMat = UMaterialInstanceDynamic::Create(baseMat, this);
	}

	// Apply the dynamic material instance to the cube mesh
	if (cubeMesh)
	{
		cubeMesh->SetMaterial(0, dmiMat);
	}
}

// Called every frame
void ACubeDMIMod::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called when another actor begins overlapping the box component
void ACubeDMIMod::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	// Check whether the overlapping actor is the player character
	AGAM415_MackCharacter* overlappedActor =
		Cast<AGAM415_MackCharacter>(OtherActor);

	if (overlappedActor)
	{
		// Generate random RGB values between 0 and 1
		float ranNumX = UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);
		float ranNumY = UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);
		float ranNumZ = UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		// Build a random color using the generated values
		FLinearColor randColor =
			FLinearColor(ranNumX, ranNumY, ranNumZ, 1.f);

		if (dmiMat)
		{
			// Update the cube's material color and darkness parameters
			dmiMat->SetVectorParameterValue("Color", randColor);
			dmiMat->SetScalarParameterValue("Darkness", ranNumX);

			if (colorP)
			{
				// Spawn the Niagara particle effect attached to the overlapping component
				UNiagaraComponent* particleComp =
					UNiagaraFunctionLibrary::SpawnSystemAttached(
						colorP,
						OtherComp,
						NAME_None,
						FVector(0.f),
						FRotator(0.f),
						EAttachLocation::KeepRelativeOffset,
						true
					);

				// Pass the same random color to the Niagara particle system
				particleComp->SetNiagaraVariableLinearColor(
					FString("RandColor"),
					randColor
				);
			}
		}
	}
}