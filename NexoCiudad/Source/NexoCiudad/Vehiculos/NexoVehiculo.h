#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "NexoVehiculo.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UPointLightComponent;
class ANexoPersonaje;

UCLASS()
class NEXOCIUDAD_API ANexoVehiculo : public APawn
{
	GENERATED_BODY()

public:
	ANexoVehiculo();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void Configurar(bool bJugable, bool bAereo, const FLinearColor& Color);
	void Ocupar(ANexoPersonaje* Conductor);
	void Desocupar();
	void SeguirRuta(const TArray<FVector>& Puntos, float Velocidad);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehiculo")
	TObjectPtr<UBoxComponent> Caja;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehiculo")
	TObjectPtr<UStaticMeshComponent> Carroceria;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehiculo")
	TObjectPtr<USpringArmComponent> Brazo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehiculo")
	TObjectPtr<UCameraComponent> Camara;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehiculo")
	TObjectPtr<UPointLightComponent> Faro;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehiculo")
	bool bEsJugable = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehiculo")
	bool bEsAereo = false;

	UPROPERTY()
	TObjectPtr<ANexoPersonaje> ConductorActual;

protected:
	void Acelerar(float Valor);
	void Girar(float Valor);
	void Salir();
	void ConstruirVisual(const FLinearColor& Color);
	void TickRuta(float DeltaSeconds);

	float EntradaAcelerar = 0.f;
	float EntradaGiro = 0.f;
	float Velocidad = 0.f;
	TArray<FVector> Ruta;
	int32 IndiceRuta = 0;
	float VelocidadRuta = 0.f;
	bool bSigueRuta = false;
	FLinearColor ColorVehiculo = FLinearColor(0.1f, 0.7f, 0.9f);
};
