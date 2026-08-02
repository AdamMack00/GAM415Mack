// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PerlinProcTerrain.generated.h"

// Forward declarations
class UProceduralMeshComponent;
class UMaterialInterface;

UCLASS()
class GAM415_MACK_API APerlinProcTerrain : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APerlinProcTerrain();

	// Number of vertices along the X axis
	UPROPERTY(EditAnywhere, Meta = (ClampMin = 0))
	int XSize = 0;

	// Number of vertices along the Y axis
	UPROPERTY(EditAnywhere, Meta = (ClampMin = 0))
	int YSize = 0;

	// Controls the maximum height of the terrain
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (ClampMin = 0))
	float ZMultiplier = 1.0f;

	// Controls the frequency of the Perlin noise
	UPROPERTY(EditAnywhere, Meta = (ClampMin = 0))
	float NoiseScale = 1.0f;

	// Controls the spacing between terrain vertices
	UPROPERTY(EditAnywhere, Meta = (ClampMin = 0.000001))
	float Scale = 0;

	// Controls the scale of the material's UV coordinates
	UPROPERTY(EditAnywhere, Meta = (ClampMin = 0.000001))
	float UVScale = 0;

	// Determines the size of the affected impact area
	UPROPERTY(EditAnywhere)
	float radius;

	// Determines how far the affected vertices are moved
	UPROPERTY(EditAnywhere)
	FVector Depth;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Material applied to the procedural terrain
	UPROPERTY(EditAnywhere)
	UMaterialInterface* Mat;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Alters the terrain around an impact point
	UFUNCTION()
	void AlterMesh(FVector impactPoint);

private:
	// Procedural mesh used to display the terrain
	UProceduralMeshComponent* ProcMesh;

	// Stores the positions of the terrain vertices
	TArray<FVector> Vertices;

	// Stores the vertex indices used to create triangles
	TArray<int> Triangles;

	// Stores the terrain's UV coordinates
	TArray<FVector2D> UV0;

	// Stores the normal direction of each vertex
	TArray<FVector> Normals;

	// Stores the color assigned to each vertex
	TArray<FColor> UpVertexColors;

	// Identifies the procedural mesh section
	int sectionID = 0;

	// Generates the terrain vertices and UV coordinates
	void CreateVertices();

	// Generates the triangles that connect the vertices
	void CreateTriangles();
};