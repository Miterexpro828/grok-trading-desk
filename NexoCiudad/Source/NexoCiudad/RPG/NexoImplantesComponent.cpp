#include "NexoImplantesComponent.h"

UNexoImplantesComponent::UNexoImplantesComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

static FNexoImplante HacerImplante(FName Id, const TCHAR* Nombre, const TCHAR* Desc, int32 Coste, float Salud, float Energia, float Dano, float Vel)
{
	FNexoImplante I;
	I.Id = Id;
	I.Nombre = FText::FromString(Nombre);
	I.Descripcion = FText::FromString(Desc);
	I.Coste = Coste;
	I.BonusSalud = Salud;
	I.BonusEnergia = Energia;
	I.BonusDano = Dano;
	I.BonusVelocidad = Vel;
	return I;
}

void UNexoImplantesComponent::SembrarArbol()
{
	Arbol.Reset();
	Arbol.Add(HacerImplante(TEXT("dermis"), TEXT("Dermis balistica"), TEXT("Placas subdermicas. +25 salud."), 1, 25.f, 0.f, 0.f, 0.f));
	Arbol.Add(HacerImplante(TEXT("reactor"), TEXT("Reactor toracico"), TEXT("Nucleo de energia compacto. +30 energia."), 1, 0.f, 30.f, 0.f, 0.f));
	Arbol.Add(HacerImplante(TEXT("tendones"), TEXT("Tendones de fibra"), TEXT("Dash y sprint mas agresivos. +80 velocidad."), 1, 0.f, 0.f, 0.f, 80.f));
	Arbol.Add(HacerImplante(TEXT("mira"), TEXT("Mira cuantica"), TEXT("Armas de energia mas letales. +8 dano."), 2, 0.f, 0.f, 8.f, 0.f));
	Arbol.Add(HacerImplante(TEXT("sinapsis"), TEXT("Sinapsis de combate"), TEXT("Cuerpo y mente sincronizados. +15 salud, +4 dano."), 2, 15.f, 0.f, 4.f, 0.f));
}

bool UNexoImplantesComponent::Desbloquear(FName Id)
{
	for (FNexoImplante& I : Arbol)
	{
		if (I.Id == Id && !I.bDesbloqueado && PuntosDisponibles >= I.Coste)
		{
			PuntosDisponibles -= I.Coste;
			I.bDesbloqueado = true;
			return true;
		}
	}
	return false;
}

float UNexoImplantesComponent::BonusSalud() const
{
	float T = 0.f;
	for (const FNexoImplante& I : Arbol) { if (I.bDesbloqueado) T += I.BonusSalud; }
	return T;
}

float UNexoImplantesComponent::BonusEnergia() const
{
	float T = 0.f;
	for (const FNexoImplante& I : Arbol) { if (I.bDesbloqueado) T += I.BonusEnergia; }
	return T;
}

float UNexoImplantesComponent::BonusDano() const
{
	float T = 0.f;
	for (const FNexoImplante& I : Arbol) { if (I.bDesbloqueado) T += I.BonusDano; }
	return T;
}

float UNexoImplantesComponent::BonusVelocidad() const
{
	float T = 0.f;
	for (const FNexoImplante& I : Arbol) { if (I.bDesbloqueado) T += I.BonusVelocidad; }
	return T;
}
