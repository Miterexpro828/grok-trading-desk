#include "NexoFabricaVisual.h"
#include "Components/StaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

UStaticMesh* UNexoFabricaVisual::MallaCubo()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
}

UStaticMesh* UNexoFabricaVisual::MallaCilindro()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
}

UStaticMesh* UNexoFabricaVisual::MallaEsfera()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
}

UStaticMesh* UNexoFabricaVisual::MallaPlano()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
}

UStaticMesh* UNexoFabricaVisual::MallaCono()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
}

UMaterialInterface* UNexoFabricaVisual::MaterialBase()
{
	if (UMaterialInterface* Juego = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Materiales/M_SuperficieNexo.M_SuperficieNexo")))
	{
		return Juego;
	}
	if (UMaterialInterface* Basico = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		return Basico;
	}
	return LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial"));
}

UMaterialInterface* UNexoFabricaVisual::MaterialEmisivo()
{
	if (UMaterialInterface* Juego = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Materiales/M_NeonNexo.M_NeonNexo")))
	{
		return Juego;
	}
	if (UMaterialInterface* Emisivo = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/EngineMaterials/EmissiveMeshMaterial.EmissiveMeshMaterial")))
	{
		return Emisivo;
	}
	return MaterialBase();
}

UMaterialInstanceDynamic* UNexoFabricaVisual::CrearDinamico(UObject* Outer, const FLinearColor& Color, float Emision, float Rugosidad, float Metalico)
{
	UMaterialInterface* Padre = Emision > 0.05f ? MaterialEmisivo() : MaterialBase();
	if (!Padre)
	{
		return nullptr;
	}

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Padre, Outer);
	if (!MID)
	{
		return nullptr;
	}

	const FLinearColor ColorFinal = Emision > 0.05f ? Color * FMath::Max(1.f, Emision) : Color;
	MID->SetVectorParameterValue(TEXT("Color"), ColorFinal);
	MID->SetVectorParameterValue(TEXT("BaseColor"), Color);
	MID->SetVectorParameterValue(TEXT("EmissiveColor"), Color * Emision);
	MID->SetVectorParameterValue(TEXT("Tint"), ColorFinal);
	MID->SetScalarParameterValue(TEXT("Roughness"), Rugosidad);
	MID->SetScalarParameterValue(TEXT("Metallic"), Metalico);
	MID->SetScalarParameterValue(TEXT("EmissiveStrength"), Emision);
	MID->SetScalarParameterValue(TEXT("Wetness"), 0.85f);
	return MID;
}

UStaticMeshComponent* UNexoFabricaVisual::CrearPieza(AActor* Owner, USceneComponent* Padre, UStaticMesh* Malla, const FVector& RelLoc, const FRotator& RelRot, const FVector& Escala, const FLinearColor& Color, float Emision, bool bColision)
{
	if (!Owner || !Malla)
	{
		return nullptr;
	}

	UStaticMeshComponent* Pieza = NewObject<UStaticMeshComponent>(Owner);
	Pieza->SetStaticMesh(Malla);
	Pieza->SetupAttachment(Padre ? Padre : Owner->GetRootComponent());
	Pieza->SetRelativeLocation(RelLoc);
	Pieza->SetRelativeRotation(RelRot);
	Pieza->SetRelativeScale3D(Escala);
	Pieza->SetCollisionEnabled(bColision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	Pieza->SetCastShadow(true);
	if (UMaterialInstanceDynamic* MID = CrearDinamico(Owner, Color, Emision, Emision > 0.f ? 0.2f : 0.5f, Emision > 0.f ? 0.7f : 0.15f))
	{
		Pieza->SetMaterial(0, MID);
	}
	Pieza->RegisterComponent();
	return Pieza;
}

UHierarchicalInstancedStaticMeshComponent* UNexoFabricaVisual::CrearHISM(AActor* Owner, USceneComponent* Padre, UStaticMesh* Malla, const FLinearColor& Color, float Emision, bool bColision)
{
	if (!Owner || !Malla)
	{
		return nullptr;
	}

	UHierarchicalInstancedStaticMeshComponent* HISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(Owner);
	HISM->SetStaticMesh(Malla);
	HISM->SetupAttachment(Padre ? Padre : Owner->GetRootComponent());
	HISM->SetCollisionEnabled(bColision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	HISM->SetCastShadow(true);
	HISM->SetCullDistances(0.f, 80000.f);
	if (UMaterialInstanceDynamic* MID = CrearDinamico(Owner, Color, Emision, Emision > 0.f ? 0.18f : 0.42f, Emision > 0.f ? 0.8f : 0.2f))
	{
		HISM->SetMaterial(0, MID);
	}
	HISM->RegisterComponent();
	return HISM;
}
