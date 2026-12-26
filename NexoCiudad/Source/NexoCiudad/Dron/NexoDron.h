#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "NexoDron.generated.h"

class ANexoPersonaje;
class USphereComponent;
class UStaticMeshComponent;
class USpotLightComponent;
class UPointLightComponent;
class UFloatingPawnMovement;

UCLASS()
class NEXOCIUDAD_API ANexoDron : public APawn
{
	GENERATED_BODY()

public:
	ANexoDron();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void AsignarDuenio(ANexoPersonaje* EnDuenio);
	void EjecutarOrdenContextual();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	TObjectPtr<USphereComponent> Colision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	TObjectPtr<UStaticMeshComponent> Nucleo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	TObjectPtr<USpotLightComponent> Foco;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	TObjectPtr<UPointLightComponent> LuzAmbiente;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	TObjectPtr<ANexoPersonaje> Duenio;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron")
	FString EstadoActual = TEXT("Orbita");

protected:
	void ConstruirVisual();
	void Orbitar(float DeltaSeconds);
	void AsistirCombate(float DeltaSeconds);
	void IluminarZona();
	AActor* BuscarAmenaza() const;
	AActor* BuscarTerminalCercana() const;

	float AnguloOrbita = 0.f;
	float CadenciaDisparo = 0.f;
	float TiempoOrden = 0.f;
};
