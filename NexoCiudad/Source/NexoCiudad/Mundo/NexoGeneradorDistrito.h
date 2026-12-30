#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NexoGeneradorDistrito.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
class UStaticMeshComponent;

UCLASS()
class NEXOCIUDAD_API ANexoGeneradorDistrito : public AActor
{
	GENERATED_BODY()

public:
	ANexoGeneradorDistrito();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Distrito")
	int32 Celdas = 9;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Distrito")
	float TamanoCelda = 900.f;

protected:
	void ConstruirSuelo();
	void ConstruirManzanas();
	void ConstruirAutopista();
	void ConstruirPuentesDeLuz();
	void ConstruirCallejonMision();
	void SembrarLucesNeon();
	void SembrarJugabilidad();
	void ConstruirNavegacion();
	void AnimarHologramas(float DeltaSeconds);

	void AgregarCaja(UHierarchicalInstancedStaticMeshComponent* HISM, const FVector& Loc, const FVector& Escala, const FRotator& Rot = FRotator::ZeroRotator);

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Edificios;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Ventanas;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> NeonCian;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> NeonMagenta;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> NeonAmbar;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Calles;

	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Hologramas;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> CartelesAnimados;

	float TiempoAnim = 0.f;
};
