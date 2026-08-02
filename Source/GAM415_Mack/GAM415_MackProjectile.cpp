// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAM415_MackProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/SphereComponent.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "PerlinProcTerrain.h"





AGAM415_MackProjectile::AGAM415_MackProjectile() 
{
	// Use a sphere as a simple collision representation
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));

	// Set the size of the collision sphere.
	CollisionComp->InitSphereRadius(5.0f);

	// Apply the projectile collision profile.
	CollisionComp->BodyInstance.SetCollisionProfileName("Projectile");

	// Call OnHit when the projectile hits a blocking object.
	CollisionComp->OnComponentHit.AddDynamic(this, &AGAM415_MackProjectile::OnHit);		// set up a notification for when this component hits something blocking

	// Players can't walk on it
	CollisionComp->SetWalkableSlopeOverride(FWalkableSlopeOverride(WalkableSlope_Unwalkable, 0.f));
	CollisionComp->CanCharacterStepUpOn = ECB_No;

	// Create the visible projectile mesh.
	ballMesh = CreateDefaultSubobject<UStaticMeshComponent>("Ball Mesh");

	// Set as root component
	RootComponent = CollisionComp;

	// Attach the mesh to the collision component.
	ballMesh->SetupAttachment(CollisionComp);

	// Use a ProjectileMovementComponent to govern this projectile's movement
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 3000.f;
	ProjectileMovement->MaxSpeed = 3000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;

	// Die after 3 seconds by default
	InitialLifeSpan = 3.0f;
}

// Randomizes and applies the projectile's color when it spawns.
void AGAM415_MackProjectile::BeginPlay()
{
	// Call the parent actor's BeginPlay function.
	Super::BeginPlay();

	// Generate a random RGB color for the projectile.
	randColor = FLinearColor(
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		1.f
	);

	// Create a dynamic instance of the projectile material.
	dmiMat = UMaterialInstanceDynamic::Create(projMat, this);

	// Apply the dynamic material to the projectile mesh.
	ballMesh->SetMaterial(0, dmiMat);

	// Apply the random color to the material's ProjColor parameter.
	dmiMat->SetVectorParameterValue("ProjColor", randColor);
}

// Handles projectile collisions and creates the splatter decal.
void AGAM415_MackProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// Apply an impulse when the projectile hits a physics object.
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr) && OtherComp->IsSimulatingPhysics())
	{
		// Push the physics object in the projectile's direction.
		OtherComp->AddImpulseAtLocation(GetVelocity() * 100.0f, GetActorLocation());
		// Destroy the projectile after the collision.
		Destroy();
	}
	Destroy();
	// Spawn a decal when the projectile hits another actor.
	if (OtherActor != nullptr)
	{
		// Check that the particle system is valid
		if (colorP)
		{
			// Spawn and attach the particle effect to the hit component
			UNiagaraComponent* particleComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
				colorP,
				HitComp,
				NAME_None,
				FVector(-20.f, 0.f, 0.f),
				FRotator(0.f),
				EAttachLocation::KeepRelativeOffset,
				true
			);

			// Apply the randomly generated color to the particle effect
			particleComp->SetNiagaraVariableLinearColor(
				FString("RandomColor"),
				randColor
			);

			// Remove the projectile mesh after impact
			ballMesh->DestroyComponent();
			// Disable the projectile's collision after impact
			CollisionComp->BodyInstance.SetCollisionProfileName("NoCollision");
			
		}

			// Select a random splatter frame from the decal texture
			float frameNum = UKismetMathLibrary::RandomFloatInRange(0.f, 3.f);

			// Spawn a randomly sized decal at the hit location.
			auto Decal = UGameplayStatics::SpawnDecalAtLocation(
				GetWorld(),
				baseMat,
				FVector(UKismetMathLibrary::RandomFloatInRange(20.f, 40.f)),
				Hit.Location,
				Hit.Normal.Rotation(),
				0.f
			);

			// Create a dynamic material instance for the decal.
			auto MatInstance = Decal->CreateDynamicMaterialInstance();

			// Match the decal color to the projectile color.
			MatInstance->SetVectorParameterValue("Color", randColor);
			// Apply the randomized splatter frame to the decal.
			MatInstance->SetScalarParameterValue("Frame", frameNum);

			// Check whether the hit actor is the procedural terrain
			APerlinProcTerrain* procTerrain = Cast<APerlinProcTerrain>(OtherActor);

			if (procTerrain)
			{
				// Alter the terrain mesh at the projectile's impact location
				procTerrain->AlterMesh(Hit.ImpactPoint);
			}
		

	}
}