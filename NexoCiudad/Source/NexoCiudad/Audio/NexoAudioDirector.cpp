#include "NexoAudioDirector.h"
#include "NexoOndaProcedural.h"
#include "NexoGameState.h"
#include "Components/AudioComponent.h"

ANexoAudioDirector::ANexoAudioDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
}

UAudioComponent* ANexoAudioDirector::CrearCapa(const FName& Nombre, UNexoOndaProcedural*& Onda, uint8 Capa, float Volumen)
{
	Onda = NewObject<UNexoOndaProcedural>(this);
	Onda->Configurar(static_cast<ENexoCapaAudio>(Capa));
	Onda->EstablecerIntensidad(Volumen);

	UAudioComponent* Comp = NewObject<UAudioComponent>(this, Nombre);
	Comp->SetupAttachment(RootComponent);
	Comp->bAutoActivate = true;
	Comp->bIsUISound = true;
	Comp->SetVolumeMultiplier(Volumen);
	Comp->SetSound(Onda);
	Comp->RegisterComponent();
	Comp->Play();
	return Comp;
}

void ANexoAudioDirector::BeginPlay()
{
	Super::BeginPlay();
	UNexoOndaProcedural* Tmp = nullptr;
	CompExploracion = CrearCapa(TEXT("Exploracion"), Tmp, 0, 0.35f); OndaExploracion = Tmp;
	CompSigilo = CrearCapa(TEXT("Sigilo"), Tmp, 1, 0.f); OndaSigilo = Tmp;
	CompCombate = CrearCapa(TEXT("Combate"), Tmp, 2, 0.f); OndaCombate = Tmp;
	CompLluvia = CrearCapa(TEXT("Lluvia"), Tmp, 3, 0.45f); OndaLluvia = Tmp;
	CompCiudad = CrearCapa(TEXT("Ciudad"), Tmp, 4, 0.25f); OndaCiudad = Tmp;
}

void ANexoAudioDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>();
	if (!GS)
	{
		return;
	}

	const float Exp = GS->EstadoAlerta == ENexoEstadoAlerta::Exploracion ? 0.4f : 0.08f;
	const float Sig = GS->EstadoAlerta == ENexoEstadoAlerta::Sigilo ? 0.38f : 0.f;
	const float Com = GS->EstadoAlerta == ENexoEstadoAlerta::Combate ? 0.5f : 0.f;
	if (CompExploracion) CompExploracion->SetVolumeMultiplier(FMath::FInterpTo(CompExploracion->VolumeMultiplier, Exp, DeltaSeconds, 2.f));
	if (CompSigilo) CompSigilo->SetVolumeMultiplier(FMath::FInterpTo(CompSigilo->VolumeMultiplier, Sig, DeltaSeconds, 2.f));
	if (CompCombate) CompCombate->SetVolumeMultiplier(FMath::FInterpTo(CompCombate->VolumeMultiplier, Com, DeltaSeconds, 3.f));
}
