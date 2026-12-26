#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoTipos.h"
#include "NexoImplantesComponent.generated.h"

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoImplantesComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoImplantesComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Implantes")
	TArray<FNexoImplante> Arbol;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Implantes")
	int32 PuntosDisponibles = 2;

	void SembrarArbol();

	UFUNCTION(BlueprintCallable, Category = "Implantes")
	bool Desbloquear(FName Id);

	UFUNCTION(BlueprintPure, Category = "Implantes")
	float BonusSalud() const;

	UFUNCTION(BlueprintPure, Category = "Implantes")
	float BonusEnergia() const;

	UFUNCTION(BlueprintPure, Category = "Implantes")
	float BonusDano() const;

	UFUNCTION(BlueprintPure, Category = "Implantes")
	float BonusVelocidad() const;
};
