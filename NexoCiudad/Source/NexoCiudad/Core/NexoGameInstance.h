#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "NexoTipos.h"
#include "NexoGameInstance.generated.h"

UCLASS()
class NEXOCIUDAD_API UNexoGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	UPROPERTY(BlueprintReadWrite, Category = "Nexo")
	FNexoEstadoCiudad EstadoCiudad;

	UPROPERTY(BlueprintReadWrite, Category = "Nexo")
	TMap<ENexoFaccion, float> Reputacion;

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	void AjustarReputacion(ENexoFaccion Faccion, float Delta);

	UFUNCTION(BlueprintPure, Category = "Nexo")
	float ObtenerReputacion(ENexoFaccion Faccion) const;
};
