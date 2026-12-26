#include "NexoCamaraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

UNexoCamaraComponent::UNexoCamaraComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UNexoCamaraComponent::Configurar(USpringArmComponent* EnBrazo, UCameraComponent* EnTercera, UCameraComponent* EnPrimera)
{
	Brazo = EnBrazo;
	CamaraTercera = EnTercera;
	CamaraPrimera = EnPrimera;
	if (CamaraTercera)
	{
		CamaraTercera->SetActive(true);
		CamaraTercera->SetFieldOfView(FOVTercera);
	}
	if (CamaraPrimera)
	{
		CamaraPrimera->SetActive(false);
		CamaraPrimera->SetFieldOfView(FOVPrimera);
	}
}

void UNexoCamaraComponent::AlternarVista()
{
	Vista = Vista == ENexoVistaCamara::TerceraPersona ? ENexoVistaCamara::PrimeraPersona : ENexoVistaCamara::TerceraPersona;
	const bool bPrimera = Vista == ENexoVistaCamara::PrimeraPersona;
	if (CamaraTercera) CamaraTercera->SetActive(!bPrimera);
	if (CamaraPrimera) CamaraPrimera->SetActive(bPrimera);
}

void UNexoCamaraComponent::ActualizarCinematica(float DeltaTime, bool bCorriendo, bool bEnCombate)
{
	UCameraComponent* Activa = ObtenerCamaraActiva();
	if (!Activa)
	{
		return;
	}

	const float Objetivo = (Vista == ENexoVistaCamara::PrimeraPersona ? FOVPrimera : FOVTercera) + (bCorriendo ? 6.f : 0.f) + (bEnCombate ? 2.f : 0.f);
	FOVActual = FMath::FInterpTo(FOVActual, Objetivo, DeltaTime, 6.f);
	Activa->SetFieldOfView(FOVActual);

	if (Brazo && Vista == ENexoVistaCamara::TerceraPersona)
	{
		const float Largo = bEnCombate ? 310.f : 360.f;
		Brazo->TargetArmLength = FMath::FInterpTo(Brazo->TargetArmLength, Largo, DeltaTime, 4.f);
		const FVector OffsetDeseado = bEnCombate ? FVector(0.f, 55.f, 62.f) : FVector(0.f, 42.f, 58.f);
		Brazo->SocketOffset = FMath::VInterpTo(Brazo->SocketOffset, OffsetDeseado, DeltaTime, 4.f);
	}
}

UCameraComponent* UNexoCamaraComponent::ObtenerCamaraActiva() const
{
	return Vista == ENexoVistaCamara::PrimeraPersona ? CamaraPrimera.Get() : CamaraTercera.Get();
}
