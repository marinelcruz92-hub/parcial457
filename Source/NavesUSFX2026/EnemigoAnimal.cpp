// Fill ut your copyright notice in the Description page of Project Settings.


#include "EnemigoAnimal.h"
#include "Engine/StaticMesh.h"
#include "Bonus.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h" 
#include "ArmaNormalEnemigo.h"
#include "DecoradorArmaTriple.h"
#include "NavesUSFX2026Projectile.h"
#include "DecoradorProyectilFuego.h"
#include "Engine/Engine.h" 

AEnemigoAnimal::AEnemigoAnimal()
{
    PrimaryActorTick.bCanEverTick = true;

    UStaticMeshComponent* MallaTemporal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaTemporal"));
    MallaTemporal->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CuboMesh(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (CuboMesh.Succeeded())
    {
        MallaTemporal->SetStaticMesh(CuboMesh.Object);
        MallaTemporal->SetWorldScale3D(FVector(2.0f, 2.0f, 2.0f));
    }
}

void AEnemigoAnimal::MoverBonus()
{
    ABonus* Bonus = ABonus::GetInstancia(GetWorld());
    if (Bonus)
    {
        Bonus->SetActorLocation(FVector(0.0f, 0.0f, 250.0f));
    }
}

void AEnemigoAnimal::BeginPlay()
{
    Super::BeginPlay();

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AEnemigoAnimal::MoverBonus, 5.0f, false);

    UWorld* World = GetWorld();
    if (World)
    {
        AArmaNormalEnemigo* ArmaBase = World->SpawnActor<AArmaNormalEnemigo>(AArmaNormalEnemigo::StaticClass());
        ADecoradorArmaTriple* ArmaTriple = World->SpawnActor<ADecoradorArmaTriple>(ADecoradorArmaTriple::StaticClass());

        if (ArmaTriple && ArmaBase)
        {
            ArmaTriple->SetArmaOriginal(ArmaBase);
            ArmaActual = ArmaTriple;
        }

        FTimerHandle TimerDisparo;
        GetWorldTimerManager().SetTimer(TimerDisparo, this, &AEnemigoAnimal::Atacar, 3.0f, true);
    }
}

void AEnemigoAnimal::Atacar()
{
    if (ArmaActual)
    {
      
        FVector PosicionDisparo = GetActorLocation() + (GetActorForwardVector() * 250.0f) + FVector(0.f, 0.f, 150.f);
        FRotator RotacionDisparo = GetActorRotation();

        ArmaActual->Disparar(PosicionDisparo, RotacionDisparo);

        
        FVector PosicionFuego = GetActorLocation() + (GetActorForwardVector() * 250.0f) + FVector(0.f, 0.f, 250.f);
        ANavesUSFX2026Projectile* ProyectilFuego = GetWorld()->SpawnActor<ANavesUSFX2026Projectile>(ANavesUSFX2026Projectile::StaticClass(), PosicionFuego, RotacionDisparo);

        if (ProyectilFuego)
        {
            ADecoradorProyectilFuego* DecoradorFuego = GetWorld()->SpawnActor<ADecoradorProyectilFuego>(ADecoradorProyectilFuego::StaticClass());
            if (DecoradorFuego)
            {
                DecoradorFuego->SetProyectilOriginal(ProyectilFuego);
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("Requisito 34: Proyectil envuelto en FUEGO"));
                }
            }
        }
    }
}

void AEnemigoAnimal::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AEnemigoAnimal::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

