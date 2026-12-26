#include "NexoPlayerController.h"
#include "NexoPersonaje.h"
#include "NexoImplantesComponent.h"

ANexoPlayerController::ANexoPlayerController()
{
	bShowMouseCursor = false;
}

void ANexoPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}

void ANexoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (InputComponent)
	{
		InputComponent->BindAction(TEXT("Pausa"), IE_Pressed, this, &ANexoPlayerController::AlternarPausa);
	}
}

void ANexoPlayerController::AlternarPausa()
{
	if (ANexoPersonaje* P = Cast<ANexoPersonaje>(GetPawn()))
	{
		if (P->bMostrarImplantes && P->Implantes)
		{
			for (const FNexoImplante& I : P->Implantes->Arbol)
			{
				if (!I.bDesbloqueado && P->Implantes->Desbloquear(I.Id))
				{
					P->RestaurarSalud(I.BonusSalud);
					P->RestaurarEnergia(I.BonusEnergia);
					break;
				}
			}
		}
	}

	const bool bPausar = !IsPaused();
	SetPause(bPausar);
	bShowMouseCursor = bPausar;
}
