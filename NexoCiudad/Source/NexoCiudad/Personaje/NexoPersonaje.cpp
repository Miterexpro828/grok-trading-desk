#include "NexoPersonaje.h"
#include "NexoCamaraComponent.h"
#include "NexoComponenteCombate.h"
#include "NexoComponenteHackeo.h"
#include "NexoInventarioComponent.h"
#include "NexoImplantesComponent.h"
#include "NexoSistemaMisiones.h"
#include "NexoDron.h"
#include "NexoVehiculo.h"
#include "NexoFabricaVisual.h"
#include "NexoTerminalHackeable.h"
#include "NexoGameState.h"
#include "NexoEnemigo.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ANexoPersonaje::ANexoPersonaje()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 620.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 420.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 1800.f;
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;

	BrazoCamara = CreateDefaultSubobject<USpringArmComponent>(TEXT("BrazoCamara"));
	BrazoCamara->SetupAttachment(RootComponent);
	BrazoCamara->TargetArmLength = 360.f;
	BrazoCamara->bUsePawnControlRotation = true;
	BrazoCamara->bEnableCameraLag = true;
	BrazoCamara->CameraLagSpeed = 12.f;
	BrazoCamara->SocketOffset = FVector(0.f, 42.f, 58.f);
	BrazoCamara->bDoCollisionTest = true;

	CamaraTercera = CreateDefaultSubobject<UCameraComponent>(TEXT("CamaraTercera"));
	CamaraTercera->SetupAttachment(BrazoCamara, USpringArmComponent::SocketName);
	CamaraTercera->bUsePawnControlRotation = false;

	CamaraPrimera = CreateDefaultSubobject<UCameraComponent>(TEXT("CamaraPrimera"));
	CamaraPrimera->SetupAttachment(GetCapsuleComponent());
	CamaraPrimera->SetRelativeLocation(FVector(12.f, 0.f, 68.f));
	CamaraPrimera->bUsePawnControlRotation = true;

	CamaraNexo = CreateDefaultSubobject<UNexoCamaraComponent>(TEXT("CamaraNexo"));
	Combate = CreateDefaultSubobject<UNexoComponenteCombate>(TEXT("Combate"));
	Hackeo = CreateDefaultSubobject<UNexoComponenteHackeo>(TEXT("Hackeo"));
	Inventario = CreateDefaultSubobject<UNexoInventarioComponent>(TEXT("Inventario"));
	Implantes = CreateDefaultSubobject<UNexoImplantesComponent>(TEXT("Implantes"));
	Misiones = CreateDefaultSubobject<UNexoSistemaMisiones>(TEXT("Misiones"));
}

void ANexoPersonaje::BeginPlay()
{
	Super::BeginPlay();
	CamaraNexo->Configurar(BrazoCamara, CamaraTercera, CamaraPrimera);
	Inventario->SembrarKitInicial();
	Implantes->SembrarArbol();
	Misiones->SembrarCampana();
	ConstruirCuerpoVisual();
	AplicarImplantes();

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Dron = GetWorld()->SpawnActor<ANexoDron>(GetActorLocation() + FVector(80.f, 80.f, 140.f), FRotator::ZeroRotator, Params);
	if (Dron)
	{
		Dron->AsignarDuenio(this);
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(TEXT("Puerto Neon. NEXO en linea. WASD mover, Shift correr, Ctrl dash, V camara.")), 7.f);
	}
}

void ANexoPersonaje::ConstruirCuerpoVisual()
{
	USceneComponent* Raiz = GetCapsuleComponent();
	const FLinearColor Grafito(0.05f, 0.06f, 0.08f);
	const FLinearColor Cian(0.1f, 0.85f, 1.f);
	const FLinearColor Piel(0.45f, 0.32f, 0.28f);

	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCilindro(), FVector(0, 0, -20), FRotator::ZeroRotator, FVector(0.55f, 0.38f, 0.7f), Grafito, 0.f);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaEsfera(), FVector(0, 0, 62), FRotator::ZeroRotator, FVector(0.38f), Piel, 0.f);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCubo(), FVector(18, 0, 18), FRotator::ZeroRotator, FVector(0.12f, 0.42f, 0.18f), Cian, 4.f);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCilindro(), FVector(0, -28, -10), FRotator(0, 0, 12), FVector(0.12f, 0.12f, 0.55f), Grafito);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCilindro(), FVector(0, 28, -10), FRotator(0, 0, -12), FVector(0.12f, 0.12f, 0.55f), Grafito);
}

void ANexoPersonaje::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	EnfriamientoDash = FMath::Max(0.f, EnfriamientoDash - DeltaSeconds);
	if (bDashActivo)
	{
		TiempoDash -= DeltaSeconds;
		if (TiempoDash <= 0.f)
		{
			bDashActivo = false;
			GetCharacterMovement()->BrakingFrictionFactor = 2.f;
		}
	}

	if (!bDashActivo)
	{
		Energia = FMath::Min(EnergiaMaxima, Energia + RegeneracionEnergia * DeltaSeconds);
	}

	const bool bCombate = GetWorld()->GetGameState<ANexoGameState>() && GetWorld()->GetGameState<ANexoGameState>()->EstadoAlerta == ENexoEstadoAlerta::Combate;
	CamaraNexo->ActualizarCinematica(DeltaSeconds, bCorriendo, bCombate);
	ActualizarParkour(DeltaSeconds);
	ActualizarInteraccion();
	ActualizarProgresionMision();

	if (GetActorLocation().Z < -400.f)
	{
		SetActorLocation(FVector(0.f, 0.f, 180.f));
	}
}

void ANexoPersonaje::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoverAdelante"), this, &ANexoPersonaje::MoverAdelante);
	PlayerInputComponent->BindAxis(TEXT("MoverDerecha"), this, &ANexoPersonaje::MoverDerecha);
	PlayerInputComponent->BindAxis(TEXT("MirarYaw"), this, &ANexoPersonaje::MirarYaw);
	PlayerInputComponent->BindAxis(TEXT("MirarPitch"), this, &ANexoPersonaje::MirarPitch);
	PlayerInputComponent->BindAction(TEXT("Saltar"), IE_Pressed, this, &ANexoPersonaje::SaltarOParkour);
	PlayerInputComponent->BindAction(TEXT("Correr"), IE_Pressed, this, &ANexoPersonaje::EmpezarCorrer);
	PlayerInputComponent->BindAction(TEXT("Correr"), IE_Released, this, &ANexoPersonaje::DejarCorrer);
	PlayerInputComponent->BindAction(TEXT("Dash"), IE_Pressed, this, &ANexoPersonaje::EjecutarDash);
	PlayerInputComponent->BindAction(TEXT("Camara"), IE_Pressed, this, &ANexoPersonaje::AlternarCamara);
	PlayerInputComponent->BindAction(TEXT("Disparar"), IE_Pressed, this, &ANexoPersonaje::Disparar);
	PlayerInputComponent->BindAction(TEXT("CuerpoACuerpo"), IE_Pressed, this, &ANexoPersonaje::CuerpoACuerpo);
	PlayerInputComponent->BindAction(TEXT("Interactuar"), IE_Pressed, this, &ANexoPersonaje::Interactuar);
	PlayerInputComponent->BindAction(TEXT("Escaner"), IE_Pressed, this, &ANexoPersonaje::UsarEscaner);
	PlayerInputComponent->BindAction(TEXT("PulsoEMP"), IE_Pressed, this, &ANexoPersonaje::UsarEMP);
	PlayerInputComponent->BindAction(TEXT("EscudoFase"), IE_Pressed, this, &ANexoPersonaje::UsarEscudo);
	PlayerInputComponent->BindAction(TEXT("Sobrecarga"), IE_Pressed, this, &ANexoPersonaje::UsarSobrecarga);
	PlayerInputComponent->BindAction(TEXT("OrdenDron"), IE_Pressed, this, &ANexoPersonaje::OrdenarDron);
	PlayerInputComponent->BindAction(TEXT("Vehiculo"), IE_Pressed, this, &ANexoPersonaje::AlternarVehiculo);
	PlayerInputComponent->BindAction(TEXT("Inventario"), IE_Pressed, this, &ANexoPersonaje::AlternarInventario);
	PlayerInputComponent->BindAction(TEXT("Implantes"), IE_Pressed, this, &ANexoPersonaje::AlternarImplantes);
	PlayerInputComponent->BindAction(TEXT("Misiones"), IE_Pressed, this, &ANexoPersonaje::AlternarMisiones);
	PlayerInputComponent->BindAction(TEXT("DecisionA"), IE_Pressed, this, &ANexoPersonaje::DecisionA);
	PlayerInputComponent->BindAction(TEXT("DecisionB"), IE_Pressed, this, &ANexoPersonaje::DecisionB);
	PlayerInputComponent->BindAction(TEXT("DecisionC"), IE_Pressed, this, &ANexoPersonaje::DecisionC);
}

UCameraComponent* ANexoPersonaje::ObtenerCamaraActiva() const
{
	return CamaraNexo ? CamaraNexo->ObtenerCamaraActiva() : CamaraTercera.Get();
}

bool ANexoPersonaje::ConsumirEnergia(float Coste)
{
	if (Energia < Coste)
	{
		return false;
	}
	Energia -= Coste;
	return true;
}

void ANexoPersonaje::RestaurarEnergia(float Cantidad)
{
	Energia = FMath::Min(EnergiaMaxima, Energia + Cantidad);
}

void ANexoPersonaje::RestaurarSalud(float Cantidad)
{
	Salud = FMath::Min(SaludMaxima, Salud + Cantidad);
}

float ANexoPersonaje::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (Hackeo && Hackeo->EstaEscudoActivo())
	{
		DamageAmount *= 0.2f;
	}
	Salud = FMath::Max(0.f, Salud - DamageAmount);
	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
	}
	if (Salud <= 0.f)
	{
		Salud = SaludMaxima;
		Energia = EnergiaMaxima;
		SetActorLocation(FVector(0.f, 0.f, 180.f));
		if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
		{
			GS->MostrarMensaje(FText::FromString(TEXT("Sistemas criticos. Reinicio en la plaza de Puerto Neon.")), 4.f);
		}
	}
	return DamageAmount;
}

void ANexoPersonaje::MoverAdelante(float Valor)
{
	if (VehiculoActual || FMath::IsNearlyZero(Valor) || !Controller) return;
	const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Valor);
}

void ANexoPersonaje::MoverDerecha(float Valor)
{
	if (VehiculoActual || FMath::IsNearlyZero(Valor) || !Controller) return;
	const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Valor);
}

void ANexoPersonaje::MirarYaw(float Valor) { AddControllerYawInput(Valor); }
void ANexoPersonaje::MirarPitch(float Valor) { AddControllerPitchInput(Valor); }

void ANexoPersonaje::EmpezarCorrer()
{
	bCorriendo = true;
	GetCharacterMovement()->MaxWalkSpeed = 720.f + (Implantes ? Implantes->BonusVelocidad() : 0.f);
}

void ANexoPersonaje::DejarCorrer()
{
	bCorriendo = false;
	GetCharacterMovement()->MaxWalkSpeed = 420.f + (Implantes ? Implantes->BonusVelocidad() * 0.4f : 0.f);
}

void ANexoPersonaje::SaltarOParkour()
{
	if (VehiculoActual) return;

	FHitResult Hit;
	const FVector Inicio = GetActorLocation();
	const FVector Fin = Inicio + GetActorForwardVector() * 90.f;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(NexoParkour), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Inicio, Fin, ECC_Visibility, Params))
	{
		const float Altura = Hit.ImpactPoint.Z - (GetActorLocation().Z - 96.f);
		if (Altura > 40.f && Altura < 160.f)
		{
			LaunchCharacter(FVector(GetActorForwardVector().X * 280.f, GetActorForwardVector().Y * 280.f, 620.f), true, true);
			return;
		}
	}
	Jump();
}

void ANexoPersonaje::EjecutarDash()
{
	if (VehiculoActual || EnfriamientoDash > 0.f || !ConsumirEnergia(16.f))
	{
		return;
	}
	bDashActivo = true;
	TiempoDash = 0.18f;
	EnfriamientoDash = 1.1f;
	FVector Dir = GetLastMovementInputVector();
	if (Dir.IsNearlyZero()) Dir = GetActorForwardVector();
	Dir.Z = 0.f;
	Dir.Normalize();
	LaunchCharacter(Dir * 2400.f + FVector(0, 0, 80), true, true);
}

void ANexoPersonaje::ActualizarParkour(float DeltaSeconds)
{
	if (!bCorriendo || GetCharacterMovement()->IsFalling())
	{
		return;
	}

	FHitResult Izq, Der;
	const FVector Origen = GetActorLocation();
	FCollisionQueryParams Params(SCENE_QUERY_STAT(NexoMuro), false, this);
	const bool bMuroIzq = GetWorld()->LineTraceSingleByChannel(Izq, Origen, Origen - GetActorRightVector() * 70.f, ECC_Visibility, Params);
	const bool bMuroDer = GetWorld()->LineTraceSingleByChannel(Der, Origen, Origen + GetActorRightVector() * 70.f, ECC_Visibility, Params);
	if ((bMuroIzq || bMuroDer) && ConsumirEnergia(8.f * DeltaSeconds))
	{
		GetCharacterMovement()->Velocity.Z = FMath::Max(GetCharacterMovement()->Velocity.Z, 40.f);
		GetCharacterMovement()->GravityScale = 0.35f;
	}
	else
	{
		GetCharacterMovement()->GravityScale = 1.f;
	}
}

void ANexoPersonaje::AlternarCamara()
{
	if (CamaraNexo) CamaraNexo->AlternarVista();
}

void ANexoPersonaje::Disparar() { if (!VehiculoActual && Combate) Combate->Disparar(); }
void ANexoPersonaje::CuerpoACuerpo() { if (!VehiculoActual && Combate) Combate->GolpeCuerpoACuerpo(); }
void ANexoPersonaje::UsarEscaner() { if (Hackeo) Hackeo->ActivarEscaner(); }
void ANexoPersonaje::UsarEMP() { if (Hackeo) Hackeo->ActivarPulsoEMP(); }
void ANexoPersonaje::UsarEscudo() { if (Hackeo) Hackeo->ActivarEscudoFase(); }
void ANexoPersonaje::UsarSobrecarga() { if (Hackeo) Hackeo->ActivarSobrecarga(); }

void ANexoPersonaje::OrdenarDron()
{
	if (Dron) Dron->EjecutarOrdenContextual();
}

void ANexoPersonaje::ActualizarInteraccion()
{
	TextoInteraccion = FText::GetEmpty();
	if (AActor* A = BuscarInteractable())
	{
		if (ANexoTerminalHackeable* T = Cast<ANexoTerminalHackeable>(A))
		{
			TextoInteraccion = T->bHackeada ? FText::FromString(TEXT("Terminal comprometida")) : FText::FromString(TEXT("[E] Hackear terminal"));
		}
		else if (Cast<ANexoVehiculo>(A))
		{
			TextoInteraccion = FText::FromString(TEXT("[F] Conducir vehiculo"));
		}
	}
}

AActor* ANexoPersonaje::BuscarInteractable() const
{
	TArray<AActor*> Terminales;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoTerminalHackeable::StaticClass(), Terminales);
	AActor* Mejor = nullptr;
	float MejorDist = 280.f;
	for (AActor* A : Terminales)
	{
		const float D = FVector::Dist(GetActorLocation(), A->GetActorLocation());
		if (D < MejorDist)
		{
			MejorDist = D;
			Mejor = A;
		}
	}
	TArray<AActor*> Vehiculos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoVehiculo::StaticClass(), Vehiculos);
	for (AActor* A : Vehiculos)
	{
		const float D = FVector::Dist(GetActorLocation(), A->GetActorLocation());
		if (D < 320.f && D < MejorDist)
		{
			MejorDist = D;
			Mejor = A;
		}
	}
	return Mejor;
}

void ANexoPersonaje::Interactuar()
{
	if (AActor* A = BuscarInteractable())
	{
		if (Hackeo) Hackeo->HackearActor(A);
	}
}

void ANexoPersonaje::AlternarVehiculo()
{
	if (VehiculoActual)
	{
		SalirVehiculo();
		return;
	}
	TArray<AActor*> Vehiculos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoVehiculo::StaticClass(), Vehiculos);
	for (AActor* A : Vehiculos)
	{
		if (ANexoVehiculo* V = Cast<ANexoVehiculo>(A))
		{
			if (V->bEsJugable && FVector::Dist(GetActorLocation(), V->GetActorLocation()) < 340.f)
			{
				EntrarVehiculo(V);
				return;
			}
		}
	}
}

void ANexoPersonaje::EntrarVehiculo(ANexoVehiculo* Vehiculo)
{
	if (!Vehiculo) return;
	VehiculoActual = Vehiculo;
	Vehiculo->Ocupar(this);
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->Possess(Vehiculo);
	}
}

void ANexoPersonaje::SalirVehiculo()
{
	if (!VehiculoActual) return;
	ANexoVehiculo* V = VehiculoActual;
	VehiculoActual = nullptr;
	V->Desocupar();
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	SetActorLocation(V->GetActorLocation() + V->GetActorRightVector() * 180.f + FVector(0, 0, 80));
	if (APlayerController* PC = Cast<APlayerController>(V->GetController()))
	{
		PC->Possess(this);
	}
}

void ANexoPersonaje::AlternarInventario() { bMostrarInventario = !bMostrarInventario; }
void ANexoPersonaje::AlternarImplantes()
{
	bMostrarImplantes = !bMostrarImplantes;
	if (bMostrarImplantes && Implantes)
	{
		for (const FNexoImplante& I : Implantes->Arbol)
		{
			if (!I.bDesbloqueado && Implantes->Desbloquear(I.Id))
			{
				AplicarImplantes();
				if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
				{
					GS->MostrarMensaje(FText::FromString(FString::Printf(TEXT("Implante instalado: %s"), *I.Nombre.ToString())), 3.f);
				}
				break;
			}
		}
	}
}
void ANexoPersonaje::AlternarMisiones() { bMostrarMisiones = !bMostrarMisiones; }

void ANexoPersonaje::DecisionA() { if (Misiones) Misiones->ResolverDecision(0); }
void ANexoPersonaje::DecisionB() { if (Misiones) Misiones->ResolverDecision(1); }
void ANexoPersonaje::DecisionC() { if (Misiones) Misiones->ResolverDecision(2); }

void ANexoPersonaje::UsarConsumible()
{
	if (Inventario && Inventario->ConsumirObjeto(TEXT("estimulante")))
	{
		RestaurarSalud(40.f);
	}
}

void ANexoPersonaje::AplicarImplantes()
{
	if (!Implantes) return;
	SaludMaxima = 100.f + Implantes->BonusSalud();
	EnergiaMaxima = 100.f + Implantes->BonusEnergia();
	Salud = SaludMaxima;
	Energia = EnergiaMaxima;
	DejarCorrer();
}

void ANexoPersonaje::ActualizarProgresionMision()
{
	if (!Misiones) return;

	if (Misiones->PasoNarrativo == 0)
	{
		if (FVector::Dist(GetActorLocation(), FVector(1800.f, -900.f, 120.f)) < 420.f)
		{
			Misiones->CompletarObjetivo(TEXT("nucleo_robado"), TEXT("llegar_callejon"));
			Misiones->PasoNarrativo = 1;
			if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
			{
				GS->MostrarMensaje(FText::FromString(TEXT("Callejon localizado. Busca la terminal de mantenimiento.")), 4.f);
			}
		}
	}

	if (Misiones->PasoNarrativo == 3)
	{
		TArray<AActor*> Enemigos;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoEnemigo::StaticClass(), Enemigos);
		int32 Vivos = 0;
		for (AActor* A : Enemigos)
		{
			if (ANexoEnemigo* E = Cast<ANexoEnemigo>(A))
			{
				if (E->Salud > 0.f) ++Vivos;
			}
		}
		if (Vivos == 0)
		{
			Misiones->AvanzarTrasCombate();
		}
	}

	if (Misiones->PasoNarrativo == 4)
	{
		if (FVector::Dist2D(GetActorLocation(), FVector(-400.f, 600.f, 120.f)) < 500.f)
		{
			Misiones->AvanzarTrasExtraccion();
			if (Inventario) Inventario->AgregarCreditos(1200);
			Experiencia += 400;
			if (Experiencia >= 300)
			{
				Nivel += 1;
				if (Implantes) Implantes->PuntosDisponibles += 1;
			}
		}
	}
}
