#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoTipos.h"
#include "NexoSistemaMisiones.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FNexoMisionActualizada, FName, IdMision);

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoSistemaMisiones : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoSistemaMisiones();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Misiones")
	TArray<FNexoMision> Misiones;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Misiones")
	FName MisionActivaId;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Misiones")
	int32 PasoNarrativo = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Misiones")
	bool bEsperandoDecision = false;

	UPROPERTY(BlueprintAssignable, Category = "Misiones")
	FNexoMisionActualizada OnMisionActualizada;

	void SembrarCampana();

	UFUNCTION(BlueprintCallable, Category = "Misiones")
	bool ActivarMision(FName Id);

	UFUNCTION(BlueprintCallable, Category = "Misiones")
	bool CompletarObjetivo(FName IdMision, FName IdObjetivo);

	UFUNCTION(BlueprintCallable, Category = "Misiones")
	void ResolverDecision(int32 Indice);

	UFUNCTION(BlueprintPure, Category = "Misiones")
	FNexoMision ObtenerMisionActiva() const;

	UFUNCTION(BlueprintPure, Category = "Misiones")
	FNexoObjetivoMision ObtenerObjetivoActual() const;

	UFUNCTION(BlueprintPure, Category = "Misiones")
	FText TextoDecision() const;

	void AvanzarTrasHackeo();
	void AvanzarTrasCombate();
	void AvanzarTrasExtraccion();

private:
	FNexoMision* Buscar(FName Id);
	const FNexoMision* Buscar(FName Id) const;
	void MarcarObjetivo(FNexoMision& Mision, int32 Indice);
};
