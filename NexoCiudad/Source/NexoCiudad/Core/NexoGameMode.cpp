#include "NexoGameMode.h"
#include "NexoPersonaje.h"
#include "NexoPlayerController.h"
#include "NexoHUD.h"
#include "NexoGameState.h"
#include "NexoGeneradorDistrito.h"
#include "NexoClimaDirector.h"
#include "NexoAudioDirector.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

ANexoGameMode::ANexoGameMode()
{
	DefaultPawnClass = ANexoPersonaje::StaticClass();
	PlayerControllerClass = ANexoPlayerController::StaticClass();
	HUDClass = ANexoHUD::StaticClass();
	GameStateClass = ANexoGameState::StaticClass();
}

void ANexoGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	SembrarMundo();
}

void ANexoGameMode::StartPlay()
{
	SembrarMundo();
	Super::StartPlay();
}

void ANexoGameMode::SembrarMundo()
{
	if (bMundoSembrado || !GetWorld())
	{
		return;
	}
	bMundoSembrado = true;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	Distrito = GetWorld()->SpawnActor<ANexoGeneradorDistrito>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	Clima = GetWorld()->SpawnActor<ANexoClimaDirector>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	Audio = GetWorld()->SpawnActor<ANexoAudioDirector>(FVector::ZeroVector, FRotator::ZeroRotator, Params);

	if (!UGameplayStatics::GetActorOfClass(GetWorld(), APlayerStart::StaticClass()))
	{
		GetWorld()->SpawnActor<APlayerStart>(FVector(0.f, 0.f, 160.f), FRotator::ZeroRotator, Params);
	}
}

APawn* ANexoGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	FTransform Ajustado = SpawnTransform;
	Ajustado.SetLocation(FVector(0.f, 0.f, 160.f));
	return Super::SpawnDefaultPawnAtTransform_Implementation(NewPlayer, Ajustado);
}
