#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoTipos.h"
#include "NexoInventarioComponent.generated.h"

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoInventarioComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoInventarioComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventario")
	TArray<FNexoObjetoInventario> Objetos;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Economia")
	int32 Creditos = 750;

	UFUNCTION(BlueprintCallable, Category = "Inventario")
	void AgregarObjeto(const FNexoObjetoInventario& Objeto);

	UFUNCTION(BlueprintCallable, Category = "Inventario")
	bool ConsumirObjeto(FName Id);

	UFUNCTION(BlueprintCallable, Category = "Economia")
	bool GastarCreditos(int32 Cantidad);

	UFUNCTION(BlueprintCallable, Category = "Economia")
	void AgregarCreditos(int32 Cantidad);

	UFUNCTION(BlueprintPure, Category = "Inventario")
	int32 ContarObjeto(FName Id) const;

	void SembrarKitInicial();
};
