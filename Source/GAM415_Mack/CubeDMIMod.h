// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "CubeDMIMod.generated.h"

// Forward declaration for the Niagara particle system
class UNiagaraSystem;

UCLASS()
class GAM415_MACK_API ACubeDMIMod : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACubeDMIMod();

protected:
	// Called when the game starts or when the actor is spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Box collision component used to detect overlapping actors
	UPROPERTY(EditAnywhere)
	UBoxComponent* boxComp;

	// Static mesh component used to display the cube
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* cubeMesh;

	// Base material used to create the dynamic material instance
	UPROPERTY(EditAnywhere)
	UMaterialInterface* baseMat;

	// Dynamic material instance used to modify material properties at runtime
	UPROPERTY()
	UMaterialInstanceDynamic* dmiMat;

	// Niagara particle system used for the color effect
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* colorP;

	// Called when another actor begins overlapping the box collision component
	UFUNCTION()
	void OnOverlapBegin(
		class UPrimitiveComponent* OverlappedComp,
		class AActor* OtherActor,
		class UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
};