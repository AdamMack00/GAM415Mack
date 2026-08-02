// Fill out your copyright notice in the Description page of Project Settings.

#include "PerlinProcTerrain.h"
#include "ProceduralMeshComponent.h"
#include "KismetProceduralMeshLibrary.h"

// Sets default values
APerlinProcTerrain::APerlinProcTerrain()
{
	// Disable Tick because the terrain does not need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// Create and attach the procedural mesh component
	ProcMesh = CreateDefaultSubobject<UProceduralMeshComponent>("Procedural Mesh");
	ProcMesh->SetupAttachment(GetRootComponent());
}

// Called when the game starts or when spawned
void APerlinProcTerrain::BeginPlay()
{
	Super::BeginPlay();

	// Generate the vertex and triangle data for the terrain
	CreateVertices();
	CreateTriangles();

	// Create the procedural mesh using the generated terrain data
	ProcMesh->CreateMeshSection(
		sectionID,
		Vertices,
		Triangles,
		Normals,
		UV0,
		UpVertexColors,
		TArray<FProcMeshTangent>(),
		true
	);

	// Apply the terrain material to the mesh
	ProcMesh->SetMaterial(0, Mat);
}

// Called every frame
void APerlinProcTerrain::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Alters the terrain around a specified impact point
void APerlinProcTerrain::AlterMesh(FVector impactPoint)
{
	// Check each vertex in the procedural mesh
	for (int i = 0; i < Vertices.Num(); i++)
	{
		// Convert the world impact point into the terrain's local space
		FVector tempVector = impactPoint - this->GetActorLocation();

		// Check whether the vertex is within the impact radius
		if (FVector(Vertices[i] - tempVector).Size() < radius)
		{
			// Lower the vertex to create an indentation
			Vertices[i] = Vertices[i] - Depth;

			// Update the procedural mesh with the modified vertices
			ProcMesh->UpdateMeshSection(
				sectionID,
				Vertices,
				Normals,
				UV0,
				UpVertexColors,
				TArray<FProcMeshTangent>()
			);
		}
	}
}

// Creates the vertices and UV coordinates for the terrain
void APerlinProcTerrain::CreateVertices()
{
	// Generate a grid of vertices
	for (int X = 0; X <= XSize; X++)
	{
		for (int Y = 0; Y <= YSize; Y++)
		{
			// Use Perlin noise to calculate the height of each vertex
			float Z = FMath::PerlinNoise2D(
				FVector2D(X * NoiseScale + 0.1, Y * NoiseScale + 0.1)
			) * ZMultiplier;

			// Display the generated height for debugging
			GEngine->AddOnScreenDebugMessage(
				-1,
				999.0f,
				FColor::Yellow,
				FString::Printf(TEXT("Z %f"), Z)
			);

			// Add the vertex position and its UV coordinate
			Vertices.Add(FVector(X * Scale, Y * Scale, Z));
			UV0.Add(FVector2D(X * UVScale, Y * UVScale));
		}
	}
}

// Creates the triangles that connect the terrain vertices
void APerlinProcTerrain::CreateTriangles()
{
	int Vertex = 0;

	// Move through each section of the vertex grid
	for (int X = 0; X < XSize; X++)
	{
		for (int Y = 0; Y < YSize; Y++)
		{
			// Create the first triangle of the grid section
			Triangles.Add(Vertex);
			Triangles.Add(Vertex + 1);
			Triangles.Add(Vertex + YSize + 1);

			// Create the second triangle of the grid section
			Triangles.Add(Vertex + 1);
			Triangles.Add(Vertex + YSize + 2);
			Triangles.Add(Vertex + YSize + 1);

			// Move to the next vertex
			Vertex++;
		}

		// Skip to the beginning of the next row
		Vertex++;
	}
}