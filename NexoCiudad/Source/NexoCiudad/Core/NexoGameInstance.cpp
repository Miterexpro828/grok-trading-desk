#include "NexoGameInstance.h"

void UNexoGameInstance::Init()
{
	Super::Init();

	Reputacion.Add(ENexoFaccion::Aurora, 0.f);
	Reputacion.Add(ENexoFaccion::Kurogane, 0.f);
	Reputacion.Add(ENexoFaccion::Vigilia, 10.f);
	Reputacion.Add(ENexoFaccion::NexoLibre, 5.f);
	Reputacion.Add(ENexoFaccion::Neutral, 0.f);
}

void UNexoGameInstance::AjustarReputacion(ENexoFaccion Faccion, float Delta)
{
	float& Valor = Reputacion.FindOrAdd(Faccion);
	Valor = FMath::Clamp(Valor + Delta, -100.f, 100.f);
}

float UNexoGameInstance::ObtenerReputacion(ENexoFaccion Faccion) const
{
	if (const float* Valor = Reputacion.Find(Faccion))
	{
		return *Valor;
	}
	return 0.f;
}
