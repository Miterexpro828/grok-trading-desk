#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NexoTipos.h"
#include "NexoGameState.generated.h"

UCLASS()
class NEXOCIUDAD_API ANexoGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ANexoGameState();

	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	ENexoEstadoAlerta EstadoAlerta = ENexoEstadoAlerta::Exploracion;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	float HoraDelDia = 19.4f;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	ENexoClima ClimaActual = ENexoClima::Lluvia;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	FNexoEstadoCiudad EstadoCiudad;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	FText MensajeHUD;

	UPROPERTY(BlueprintReadOnly, Category = "Nexo")
	float TiempoMensaje = 0.f;

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	void MostrarMensaje(const FText& Mensaje, float Duracion = 4.f);

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	void EstablecerAlerta(ENexoEstadoAlerta NuevoEstado);
};
