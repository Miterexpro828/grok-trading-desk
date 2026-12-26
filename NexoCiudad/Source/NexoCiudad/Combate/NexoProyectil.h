#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NexoProyectil.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;
class UPointLightComponent;

UCLASS()
class NEXOCIUDAD_API ANexoProyectil : public AActor
{
	GENERATED_BODY()

public:
	ANexoProyectil();

	void Inicializar(AActor* EnInstigador, float EnDano, const FLinearColor& Color);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	TObjectPtr<USphereComponent> Colision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	TObjectPtr<UStaticMeshComponent> Malla;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	TObjectPtr<UProjectileMovementComponent> Movimiento;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	TObjectPtr<UPointLightComponent> Luz;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
	float Dano = 18.f;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void AlImpactar(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
