#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NexoTipos.h"
#include "NexoNPC.generated.h"

UCLASS()
class NEXOCIUDAD_API ANexoNPC : public ACharacter
{
	GENERATED_BODY()

public:
	ANexoNPC();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void ConfigurarRutina(const TArray<FVector>& EnRuta, ENexoFaccion EnFaccion, const FLinearColor& Color);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC")
	ENexoFaccion Faccion = ENexoFaccion::Neutral;

protected:
	void ConstruirVisual(const FLinearColor& Color);

	TArray<FVector> Ruta;
	int32 Indice = 0;
	int32 IndiceEnviado = INDEX_NONE;
	FLinearColor ColorRopa = FLinearColor(0.2f, 0.2f, 0.25f);
	float Espera = 0.f;
};
