#include "NexoGameState.h"

ANexoGameState::ANexoGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANexoGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (TiempoMensaje > 0.f)
	{
		TiempoMensaje -= DeltaSeconds;
		if (TiempoMensaje <= 0.f)
		{
			MensajeHUD = FText::GetEmpty();
		}
	}
}

void ANexoGameState::MostrarMensaje(const FText& Mensaje, float Duracion)
{
	MensajeHUD = Mensaje;
	TiempoMensaje = Duracion;
}

void ANexoGameState::EstablecerAlerta(ENexoEstadoAlerta NuevoEstado)
{
	EstadoAlerta = NuevoEstado;
}
