#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NexoTipos.h"
#include "NexoEnemigo.generated.h"

UCLASS()
class NEXOCIUDAD_API ANexoEnemigo : public ACharacter
{
	GENERATED_BODY()

public:
	ANexoEnemigo();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void Configurar(ENexoFaccion EnFaccion, const FLinearColor& Color);
	void MarcarEscaneado(bool bMarcado);
	void AplicarEMP(float Duracion);
	void AplicarSobrecarga(float Dano);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemigo")
	float Salud = 70.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemigo")
	ENexoFaccion Faccion = ENexoFaccion::Kurogane;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemigo")
	bool bEscaneado = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemigo")
	bool bDesactivado = false;

protected:
	void ConstruirVisual(const FLinearColor& Color);
	void PerseguirYDisparar(float DeltaSeconds);
	void DetenerRuta();

	float TiempoEMP = 0.f;
	float TiempoReplan = 0.f;
	float Cadencia = 0.f;
	float TiempoVidaTrasMuerte = 0.f;
	bool bPersiguiendo = false;
	FLinearColor ColorCuerpo = FLinearColor(0.8f, 0.1f, 0.2f);
};
