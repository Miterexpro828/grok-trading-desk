#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NexoTipos.h"
#include "NexoPersonaje.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UNexoCamaraComponent;
class UNexoComponenteCombate;
class UNexoComponenteHackeo;
class UNexoInventarioComponent;
class UNexoImplantesComponent;
class UNexoSistemaMisiones;
class ANexoDron;
class ANexoVehiculo;
class UStaticMeshComponent;

UCLASS()
class NEXOCIUDAD_API ANexoPersonaje : public ACharacter
{
	GENERATED_BODY()

public:
	ANexoPersonaje();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintPure, Category = "Nexo")
	UCameraComponent* ObtenerCamaraActiva() const;

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	bool ConsumirEnergia(float Coste);

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	void RestaurarEnergia(float Cantidad);

	UFUNCTION(BlueprintCallable, Category = "Nexo")
	void RestaurarSalud(float Cantidad);

	void EntrarVehiculo(ANexoVehiculo* Vehiculo);
	void SalirVehiculo();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camara")
	TObjectPtr<USpringArmComponent> BrazoCamara;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camara")
	TObjectPtr<UCameraComponent> CamaraTercera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camara")
	TObjectPtr<UCameraComponent> CamaraPrimera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoCamaraComponent> CamaraNexo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoComponenteCombate> Combate;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoComponenteHackeo> Hackeo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoInventarioComponent> Inventario;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoImplantesComponent> Implantes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nexo")
	TObjectPtr<UNexoSistemaMisiones> Misiones;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	float Salud = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	float SaludMaxima = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	float Energia = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	float EnergiaMaxima = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	int32 Nivel = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	int32 Experiencia = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	bool bMostrarInventario = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	bool bMostrarImplantes = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	bool bMostrarMisiones = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	TObjectPtr<ANexoDron> Dron;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	TObjectPtr<ANexoVehiculo> VehiculoActual;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Estado")
	FText TextoInteraccion;

protected:
	void MoverAdelante(float Valor);
	void MoverDerecha(float Valor);
	void MirarYaw(float Valor);
	void MirarPitch(float Valor);
	void EmpezarCorrer();
	void DejarCorrer();
	void SaltarOParkour();
	void EjecutarDash();
	void AlternarCamara();
	void Disparar();
	void CuerpoACuerpo();
	void Interactuar();
	void UsarEscaner();
	void UsarEMP();
	void UsarEscudo();
	void UsarSobrecarga();
	void OrdenarDron();
	void AlternarVehiculo();
	void AlternarInventario();
	void AlternarImplantes();
	void AlternarMisiones();
	void DecisionA();
	void DecisionB();
	void DecisionC();
	void UsarConsumible();

	void ConstruirCuerpoVisual();
	void ActualizarParkour(float DeltaSeconds);
	void ActualizarInteraccion();
	void ActualizarProgresionMision();
	void AplicarImplantes();
	AActor* BuscarInteractable() const;

	bool bCorriendo = false;
	bool bDashActivo = false;
	float TiempoDash = 0.f;
	float EnfriamientoDash = 0.f;
	float RegeneracionEnergia = 12.f;
};
