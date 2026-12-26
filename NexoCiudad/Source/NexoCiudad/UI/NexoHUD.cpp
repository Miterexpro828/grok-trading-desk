#include "NexoHUD.h"
#include "NexoPersonaje.h"
#include "NexoGameState.h"
#include "NexoGameInstance.h"
#include "NexoSistemaMisiones.h"
#include "NexoInventarioComponent.h"
#include "NexoImplantesComponent.h"
#include "NexoComponenteHackeo.h"
#include "NexoDron.h"
#include "NexoEnemigo.h"
#include "NexoTerminalHackeable.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "CanvasItem.h"
#include "Kismet/GameplayStatics.h"

void ANexoHUD::DibujarTexto(const FString& Texto, float X, float Y, const FLinearColor& Color, float Escala)
{
	if (Canvas)
	{
		Canvas->SetDrawColor(Color.ToFColor(true));
		FCanvasTextItem Item(FVector2D(X, Y), FText::FromString(Texto), GEngine->GetSmallFont(), Color);
		Item.Scale = FVector2D(Escala, Escala);
		Canvas->DrawItem(Item);
	}
}

void ANexoHUD::DibujarBarra(float X, float Y, float W, float H, float Pct, const FLinearColor& Color)
{
	DrawRect(FLinearColor(0.02f, 0.03f, 0.05f, 0.75f), X, Y, W, H);
	DrawRect(Color, X, Y, W * FMath::Clamp(Pct, 0.f, 1.f), H);
}

void ANexoHUD::DibujarMinimapa(float CX, float CY, float Radio)
{
	DrawRect(FLinearColor(0.01f, 0.04f, 0.07f, 0.72f), CX - Radio, CY - Radio, Radio * 2.f, Radio * 2.f);
	DrawLine(CX - Radio, CY, CX + Radio, CY, FLinearColor(0.1f, 0.8f, 1.f, 0.35f));
	DrawLine(CX, CY - Radio, CX, CY + Radio, FLinearColor(0.1f, 0.8f, 1.f, 0.35f));

	ANexoPersonaje* P = Cast<ANexoPersonaje>(GetOwningPawn());
	if (!P)
	{
		TArray<AActor*> Personajes;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoPersonaje::StaticClass(), Personajes);
		if (Personajes.Num() > 0)
		{
			P = Cast<ANexoPersonaje>(Personajes[0]);
		}
	}
	if (!P)
	{
		return;
	}

	auto Punto = [&](const FVector& Mundo, const FLinearColor& Color, float Tam)
	{
		const FVector Rel = Mundo - P->GetActorLocation();
		const float MX = CX + FMath::Clamp(Rel.Y / 28.f, -Radio + 4.f, Radio - 4.f);
		const float MY = CY - FMath::Clamp(Rel.X / 28.f, -Radio + 4.f, Radio - 4.f);
		DrawRect(Color, MX, MY, Tam, Tam);
	};

	TArray<AActor*> Enemigos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoEnemigo::StaticClass(), Enemigos);
	for (AActor* A : Enemigos) Punto(A->GetActorLocation(), FLinearColor(1.f, 0.2f, 0.3f), 4.f);

	TArray<AActor*> Terminales;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoTerminalHackeable::StaticClass(), Terminales);
	for (AActor* A : Terminales) Punto(A->GetActorLocation(), FLinearColor(1.f, 0.2f, 0.85f), 5.f);

	if (P->Misiones)
	{
		const FNexoObjetivoMision Obj = P->Misiones->ObtenerObjetivoActual();
		Punto(Obj.Ubicacion, FLinearColor(1.f, 0.85f, 0.2f), 6.f);
	}

	DrawRect(FLinearColor(0.2f, 1.f, 0.9f), CX - 3.f, CY - 3.f, 6.f, 6.f);
}

void ANexoHUD::DibujarBrujula()
{
	APawn* P = GetOwningPawn();
	if (!P || !Canvas)
	{
		return;
	}
	const float Yaw = P->GetControlRotation().Yaw;
	const float CX = Canvas->SizeX * 0.5f;
	DrawRect(FLinearColor(0.02f, 0.04f, 0.07f, 0.55f), CX - 220.f, 18.f, 440.f, 28.f);
	const TCHAR* Marcas[] = { TEXT("N"), TEXT("E"), TEXT("S"), TEXT("O") };
	const float Angulos[] = { 0.f, 90.f, 180.f, 270.f };
	for (int32 i = 0; i < 4; ++i)
	{
		float Delta = FMath::FindDeltaAngleDegrees(Yaw, Angulos[i]);
		if (FMath::Abs(Delta) < 70.f)
		{
			DibujarTexto(Marcas[i], CX + Delta * 2.6f, 22.f, FLinearColor(0.4f, 0.95f, 1.f), 1.2f);
		}
	}
}

void ANexoHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas)
	{
		return;
	}

	ANexoPersonaje* P = Cast<ANexoPersonaje>(GetOwningPawn());
	ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>();
	UNexoGameInstance* GI = Cast<UNexoGameInstance>(GetGameInstance());
	if (!P)
	{
		TArray<AActor*> Personajes;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoPersonaje::StaticClass(), Personajes);
		if (Personajes.Num() > 0)
		{
			P = Cast<ANexoPersonaje>(Personajes[0]);
		}
	}
	if (!P)
	{
		return;
	}

	DibujarBrujula();
	DibujarMinimapa(92.f, Canvas->SizeY - 110.f, 72.f);

	DibujarBarra(24.f, Canvas->SizeY - 250.f, 220.f, 14.f, P->Salud / FMath::Max(1.f, P->SaludMaxima), FLinearColor(0.95f, 0.2f, 0.35f));
	DibujarBarra(24.f, Canvas->SizeY - 228.f, 220.f, 12.f, P->Energia / FMath::Max(1.f, P->EnergiaMaxima), FLinearColor(0.15f, 0.85f, 1.f));
	DibujarTexto(FString::Printf(TEXT("SALUD  %d"), FMath::RoundToInt(P->Salud)), 24.f, Canvas->SizeY - 268.f, FLinearColor::White, 1.f);
	DibujarTexto(FString::Printf(TEXT("NV %d   CR %d"), P->Nivel, P->Inventario ? P->Inventario->Creditos : 0), 24.f, Canvas->SizeY - 210.f, FLinearColor(1.f, 0.8f, 0.3f), 1.f);

	DibujarTexto(TEXT("[Q] Escaner   [1] EMP   [2] Escudo   [3] Sobrecarga   [R] NEXO"), 250.f, Canvas->SizeY - 42.f, FLinearColor(0.55f, 0.9f, 1.f), 1.f);

	if (P->Misiones)
	{
		const FNexoMision M = P->Misiones->ObtenerMisionActiva();
		const FNexoObjetivoMision O = P->Misiones->ObtenerObjetivoActual();
		DibujarTexto(M.Titulo.ToString(), Canvas->SizeX - 460.f, 64.f, FLinearColor(1.f, 0.85f, 0.35f), 1.25f);
		DibujarTexto(O.Texto.ToString(), Canvas->SizeX - 460.f, 90.f, FLinearColor::White, 1.05f);
		if (P->Misiones->bEsperandoDecision)
		{
			DibujarTexto(P->Misiones->TextoDecision().ToString(), Canvas->SizeX * 0.5f - 340.f, 120.f, FLinearColor(1.f, 0.4f, 0.8f), 1.15f);
		}
	}

	if (!P->TextoInteraccion.IsEmpty())
	{
		DibujarTexto(P->TextoInteraccion.ToString(), Canvas->SizeX * 0.5f - 80.f, Canvas->SizeY * 0.62f, FLinearColor(0.4f, 1.f, 0.9f), 1.2f);
	}

	if (P->Dron)
	{
		DibujarTexto(FString::Printf(TEXT("NEXO // %s"), *P->Dron->EstadoActual), Canvas->SizeX - 260.f, Canvas->SizeY - 48.f, FLinearColor(0.3f, 0.95f, 1.f), 1.f);
	}

	if (GS)
	{
		const int32 Hora = FMath::FloorToInt(GS->HoraDelDia);
		const int32 Min = FMath::FloorToInt(FMath::Frac(GS->HoraDelDia) * 60.f);
		DibujarTexto(FString::Printf(TEXT("%02d:%02d  PUERTO NEON"), Hora, Min), Canvas->SizeX * 0.5f - 70.f, 50.f, FLinearColor(0.7f, 0.85f, 1.f), 1.f);
		if (GS->TiempoMensaje > 0.f)
		{
			DibujarTexto(GS->MensajeHUD.ToString(), 40.f, 70.f, FLinearColor(0.85f, 0.95f, 1.f), 1.15f);
		}
	}

	if (GI)
	{
		DibujarTexto(FString::Printf(TEXT("AUR %.0f  KURO %.0f  VIG %.0f  LIBRE %.0f"),
			GI->ObtenerReputacion(ENexoFaccion::Aurora),
			GI->ObtenerReputacion(ENexoFaccion::Kurogane),
			GI->ObtenerReputacion(ENexoFaccion::Vigilia),
			GI->ObtenerReputacion(ENexoFaccion::NexoLibre)),
			Canvas->SizeX - 460.f, 118.f, FLinearColor(0.7f, 0.75f, 0.85f), 0.95f);
	}

	if (P->bMostrarInventario && P->Inventario)
	{
		DrawRect(FLinearColor(0.02f, 0.04f, 0.07f, 0.82f), 40.f, 140.f, 380.f, 260.f);
		DibujarTexto(TEXT("INVENTARIO"), 56.f, 152.f, FLinearColor(0.3f, 0.95f, 1.f), 1.3f);
		float Y = 184.f;
		for (const FNexoObjetoInventario& O : P->Inventario->Objetos)
		{
			DibujarTexto(FString::Printf(TEXT("%s  x%d"), *O.Nombre.ToString(), O.Cantidad), 56.f, Y, FLinearColor::White, 1.05f);
			Y += 24.f;
		}
	}

	if (P->bMostrarImplantes && P->Implantes)
	{
		DrawRect(FLinearColor(0.02f, 0.04f, 0.07f, 0.82f), Canvas->SizeX - 460.f, 160.f, 420.f, 280.f);
		DibujarTexto(FString::Printf(TEXT("IMPLANTES  (%d pts)"), P->Implantes->PuntosDisponibles), Canvas->SizeX - 444.f, 172.f, FLinearColor(1.f, 0.4f, 0.8f), 1.25f);
		float Y = 206.f;
		for (const FNexoImplante& I : P->Implantes->Arbol)
		{
			DibujarTexto(FString::Printf(TEXT("%s %s"), I.bDesbloqueado ? TEXT("[*]") : TEXT("[ ]"), *I.Nombre.ToString()), Canvas->SizeX - 444.f, Y, FLinearColor::White, 1.05f);
			Y += 24.f;
		}
		DibujarTexto(TEXT("Pulsa I para instalar el siguiente implante disponible."), Canvas->SizeX - 444.f, Y + 8.f, FLinearColor(0.6f, 0.7f, 0.8f), 0.9f);
	}

	if (P->bMostrarMisiones && P->Misiones)
	{
		DrawRect(FLinearColor(0.02f, 0.04f, 0.07f, 0.82f), Canvas->SizeX * 0.5f - 240.f, 160.f, 480.f, 220.f);
		DibujarTexto(TEXT("MISIONES"), Canvas->SizeX * 0.5f - 220.f, 172.f, FLinearColor(1.f, 0.85f, 0.3f), 1.3f);
		float Y = 206.f;
		for (const FNexoMision& M : P->Misiones->Misiones)
		{
			DibujarTexto(FString::Printf(TEXT("%s  -  %s"), *M.Titulo.ToString(), *UEnum::GetDisplayValueAsText(M.Estado).ToString()), Canvas->SizeX * 0.5f - 220.f, Y, FLinearColor::White, 1.05f);
			Y += 26.f;
		}
	}

	if (P->Hackeo && P->Hackeo->bEscudoActivo)
	{
		DibujarTexto(TEXT("ESCUDO DE FASE"), Canvas->SizeX * 0.5f - 70.f, Canvas->SizeY * 0.55f, FLinearColor(0.4f, 0.8f, 1.f), 1.2f);
	}
}
