#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NexoTipos.h"
#include "NexoClimaDirector.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class UExponentialHeightFogComponent;
class USkyAtmosphereComponent;
class UPostProcessComponent;
class ADirectionalLight;
class ASkyLight;
class AExponentialHeightFog;
class ASkyAtmosphere;
class APostProcessVolume;
class AVolumetricCloud;

UCLASS()
class NEXOCIUDAD_API ANexoClimaDirector : public AActor
{
	GENERATED_BODY()

public:
	ANexoClimaDirector();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void AplicarEstadoCiudad(const FNexoEstadoCiudad& Estado);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clima")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Lluvia;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clima")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Vapor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Clima")
	ENexoClima Clima = ENexoClima::Lluvia;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Clima")
	int32 CantidadGotas = 1800;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clima")
	float HoraDelDia = 19.35f;

protected:
	void CrearIluminacion();
	void CrearLluvia();
	void ActualizarLluvia(float DeltaSeconds);
	void ActualizarCiclo(float DeltaSeconds);
	void ActualizarPostProceso();

	UPROPERTY()
	TObjectPtr<ADirectionalLight> Sol;

	UPROPERTY()
	TObjectPtr<ASkyLight> Cielo;

	UPROPERTY()
	TObjectPtr<AExponentialHeightFog> Niebla;

	UPROPERTY()
	TObjectPtr<ASkyAtmosphere> Atmosfera;

	UPROPERTY()
	TObjectPtr<APostProcessVolume> PostProceso;

	TArray<FVector> PosicionesLluvia;
	TArray<FVector> PosicionesVapor;
	float IntensidadNeon = 1.f;
	bool bApagon = false;
};
