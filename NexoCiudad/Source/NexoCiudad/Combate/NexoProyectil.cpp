#include "NexoProyectil.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NexoFabricaVisual.h"
#include "Kismet/GameplayStatics.h"

ANexoProyectil::ANexoProyectil()
{
	PrimaryActorTick.bCanEverTick = false;

	Colision = CreateDefaultSubobject<USphereComponent>(TEXT("Colision"));
	Colision->InitSphereRadius(12.f);
	Colision->SetCollisionProfileName(TEXT("Projectile"));
	Colision->SetNotifyRigidBodyCollision(true);
	RootComponent = Colision;

	Malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malla"));
	Malla->SetupAttachment(RootComponent);
	Malla->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Malla->SetRelativeScale3D(FVector(0.18f));

	Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
	Luz->SetupAttachment(RootComponent);
	Luz->SetIntensity(2500.f);
	Luz->SetAttenuationRadius(280.f);
	Luz->SetLightColor(FLinearColor(0.1f, 0.9f, 1.f));

	Movimiento = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movimiento"));
	Movimiento->InitialSpeed = 6200.f;
	Movimiento->MaxSpeed = 6200.f;
	Movimiento->bRotationFollowsVelocity = true;
	Movimiento->ProjectileGravityScale = 0.f;

	InitialLifeSpan = 3.5f;
}

void ANexoProyectil::BeginPlay()
{
	Super::BeginPlay();
	if (UStaticMesh* Esfera = UNexoFabricaVisual::MallaEsfera())
	{
		Malla->SetStaticMesh(Esfera);
	}
	Colision->OnComponentHit.AddDynamic(this, &ANexoProyectil::AlImpactar);
}

void ANexoProyectil::Inicializar(AActor* EnInstigador, float EnDano, const FLinearColor& Color)
{
	SetInstigator(Cast<APawn>(EnInstigador));
	SetOwner(EnInstigador);
	Dano = EnDano;
	Luz->SetLightColor(Color);
	if (UMaterialInstanceDynamic* MID = UNexoFabricaVisual::CrearDinamico(this, Color, 12.f, 0.1f, 0.2f))
	{
		Malla->SetMaterial(0, MID);
	}
	if (EnInstigador)
	{
		Colision->IgnoreActorWhenMoving(EnInstigador, true);
	}
}

void ANexoProyectil::AlImpactar(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && OtherActor != this && OtherActor != GetOwner() && OtherActor != GetInstigator())
	{
		UGameplayStatics::ApplyPointDamage(OtherActor, Dano, GetVelocity().GetSafeNormal(), Hit, GetInstigatorController(), this, nullptr);
	}
	Destroy();
}
