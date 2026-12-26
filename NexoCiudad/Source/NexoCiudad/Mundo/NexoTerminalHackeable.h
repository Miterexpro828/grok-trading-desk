#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NexoTerminalHackeable.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;
class UBoxComponent;

UCLASS()
class NEXOCIUDAD_API ANexoTerminalHackeable : public AActor
{
	GENERATED_BODY()

public:
	ANexoTerminalHackeable();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	bool Hackear(APawn* Hacker);

	UFUNCTION(BlueprintCallable, Category = "Hackeo")
	void MarcarEscaneado(bool bMarcado);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hackeo")
	FName IdTerminal = TEXT("terminal_mantenimiento");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hackeo")
	bool bEsPrincipal = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	bool bHackeada = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	bool bEscaneada = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	TObjectPtr<UBoxComponent> Caja;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	TObjectPtr<UStaticMeshComponent> Malla;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hackeo")
	TObjectPtr<UPointLightComponent> Luz;
};
