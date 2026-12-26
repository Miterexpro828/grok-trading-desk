#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NexoComponenteCombate.generated.h"

UCLASS(ClassGroup = (Nexo), meta = (BlueprintSpawnableComponent))
class NEXOCIUDAD_API UNexoComponenteCombate : public UActorComponent
{
	GENERATED_BODY()

public:
	UNexoComponenteCombate();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
	float DanoArma = 18.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
	float DanoCuerpo = 28.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	float Cadencia = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
	float EnfriamientoCuerpo = 0.f;

	UFUNCTION(BlueprintCallable, Category = "Combate")
	void Disparar();

	UFUNCTION(BlueprintCallable, Category = "Combate")
	void GolpeCuerpoACuerpo();
};
