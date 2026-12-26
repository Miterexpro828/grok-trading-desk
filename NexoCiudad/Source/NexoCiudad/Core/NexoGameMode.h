#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NexoGameMode.generated.h"

class ANexoGeneradorDistrito;
class ANexoClimaDirector;
class ANexoAudioDirector;

UCLASS()
class NEXOCIUDAD_API ANexoGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANexoGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void StartPlay() override;
	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;

protected:
	void SembrarMundo();

	UPROPERTY()
	TObjectPtr<ANexoGeneradorDistrito> Distrito;

	UPROPERTY()
	TObjectPtr<ANexoClimaDirector> Clima;

	UPROPERTY()
	TObjectPtr<ANexoAudioDirector> Audio;

	bool bMundoSembrado = false;
};
