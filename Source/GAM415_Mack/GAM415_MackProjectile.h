// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GAM415_MackProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;


UCLASS(config=Game)
class AGAM415_MackProjectile : public AActor
{
	GENERATED_BODY()

	/** Sphere collision component */
	UPROPERTY(VisibleDefaultsOnly, Category=Projectile)
	USphereComponent* CollisionComp;

	/** Projectile movement component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Movement, meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovement;

	// Displays the projectile mesh.
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* ballMesh;

	// Material used for the splatter decal.
	UPROPERTY(EditAnywhere)
	UMaterial* baseMat;

	// Stores the projectile's randomized color.
	UPROPERTY()
	FLinearColor randColor;

	// Base material used on the projectile mesh.
	UPROPERTY(EditAnywhere)
	UMaterialInterface* projMat;

	// Dynamic material instance used to change projectile color.
	UPROPERTY()
	UMaterialInstanceDynamic* dmiMat;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* colorP;


public:
	// Creates and configures the projectile components.
	AGAM415_MackProjectile();

protected:
	// Randomizes and applies the projectile color when spawned.
	virtual void BeginPlay();

public:
	/** called when projectile hits something */
	// Creates a decal and applies an impulse when the projectile hits something.
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	/** Returns CollisionComp subobject **/
	USphereComponent* GetCollisionComp() const { return CollisionComp; }
	/** Returns ProjectileMovement subobject **/
	UProjectileMovementComponent* GetProjectileMovement() const { return ProjectileMovement; }
};

