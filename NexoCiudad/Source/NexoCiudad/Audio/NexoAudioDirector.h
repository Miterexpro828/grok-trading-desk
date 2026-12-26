#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NexoTipos.h"
#include "NexoAudioDirector.generated.h"

class UAudioComponent;
class UNexoOndaProcedural;

UCLASS()
class NEXOCIUDAD_API ANexoAudioDirector : public AActor
{
	GENERATED_BODY()

public:
	ANexoAudioDirector();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

protected:
	UAudioComponent* CrearCapa(const FName& Nombre, UNexoOndaProcedural*& Onda, uint8 Capa, float Volumen);

	UPROPERTY()
	TObjectPtr<UAudioComponent> CompExploracion;
	UPROPERTY()
	TObjectPtr<UAudioComponent> CompSigilo;
	UPROPERTY()
	TObjectPtr<UAudioComponent> CompCombate;
	UPROPERTY()
	TObjectPtr<UAudioComponent> CompLluvia;
	UPROPERTY()
	TObjectPtr<UAudioComponent> CompCiudad;

	UPROPERTY()
	TObjectPtr<UNexoOndaProcedural> OndaExploracion;
	UPROPERTY()
	TObjectPtr<UNexoOndaProcedural> OndaSigilo;
	UPROPERTY()
	TObjectPtr<UNexoOndaProcedural> OndaCombate;
	UPROPERTY()
	TObjectPtr<UNexoOndaProcedural> OndaLluvia;
	UPROPERTY()
	TObjectPtr<UNexoOndaProcedural> OndaCiudad;
};
