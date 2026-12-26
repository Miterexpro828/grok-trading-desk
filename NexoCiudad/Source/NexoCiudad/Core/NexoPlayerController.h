#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NexoPlayerController.generated.h"

UCLASS()
class NEXOCIUDAD_API ANexoPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ANexoPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

protected:
	void AlternarPausa();
};
