#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoTipos.h"
#include "NexoCamaraComponent.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoCamaraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoCamaraComponent();

	void Configurar(USpringArmComponent* EnBrazo, UCameraComponent* EnTercera, UCameraComponent* EnPrimera);
	void AlternarVista();
	void ActualizarCinematica(float DeltaTime, bool bCorriendo, bool bEnCombate);

	UFUNCTION(BlueprintPure, Category = "Camara")
	UCameraComponent* ObtenerCamaraActiva() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camara")
	ENexoVistaCamara Vista = ENexoVistaCamara::TerceraPersona;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camara")
	float FOVTercera = 78.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camara")
	float FOVPrimera = 86.f;

private:
	UPROPERTY()
	TObjectPtr<USpringArmComponent> Brazo;

	UPROPERTY()
	TObjectPtr<UCameraComponent> CamaraTercera;

	UPROPERTY()
	TObjectPtr<UCameraComponent> CamaraPrimera;

	float FOVActual = 78.f;
};
