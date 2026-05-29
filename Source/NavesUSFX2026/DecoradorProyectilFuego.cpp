// Fill out your copyright notice in the Description page of Project Settings.


#include "DecoradorProyectilFuego.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"

ADecoradorProyectilFuego::ADecoradorProyectilFuego()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADecoradorProyectilFuego::BeginPlay()
{
	Super::BeginPlay();
}

void ADecoradorProyectilFuego::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
	if (ProyectilOriginal && IsValid(ProyectilOriginal))
	{
		SetActorLocation(ProyectilOriginal->GetActorLocation());
	}
}

void ADecoradorProyectilFuego::SetProyectilOriginal(ANavesUSFX2026Projectile* Proyectil)
{
	ProyectilOriginal = Proyectil;

	
	if (ProyectilOriginal && ProyectilOriginal->GetProjectileMesh())
	{
		ProyectilOriginal->GetProjectileMesh()->OnComponentHit.AddDynamic(this, &ADecoradorProyectilFuego::AplicarDanioPorFuego);
	}
}

void ADecoradorProyectilFuego::AplicarDanioPorFuego(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherActor != ProyectilOriginal))
	{

		if (GEngine)
		{
			FString Mensaje = FString::Printf(TEXT("¡34: %s recibio DANIO POR FUEGO!"), *OtherActor->GetName());
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, Mensaje);
		}
	}
}
