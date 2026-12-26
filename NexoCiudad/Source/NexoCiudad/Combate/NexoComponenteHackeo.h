#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoTipos.h"
#include "NexoComponenteHackeo.generated.h"

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoComponenteHackeo : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoComponenteHackeo();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	bool bEscanerActivo = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	bool bEscudoActivo = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	float EnfriamientoEMP = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	float EnfriamientoEscudo = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	float EnfriamientoSobrecarga = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	float TiempoEscudo = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	float TiempoEscaner = 0.f;

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool ActivarEscaner();

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool ActivarPulsoEMP();

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool ActivarEscudoFase();

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool ActivarSobrecarga();

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool HackearActor(AActor* Objetivo);

	UFUNCTION(BlueprintPure, Category = "Hackeo")
	bool EstaEscudoActivo() const { return bEscudoActivo; }

private:
	bool ConsumirEnergia(float Coste);
};
