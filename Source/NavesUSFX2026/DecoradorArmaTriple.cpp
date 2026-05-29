// Fill out your copyright notice in the Description page of Project Settings.


#include "DecoradorArmaTriple.h"
#include "Engine/Engine.h" 

ADecoradorArmaTriple::ADecoradorArmaTriple()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADecoradorArmaTriple::BeginPlay()
{
	Super::BeginPlay();
}

void ADecoradorArmaTriple::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADecoradorArmaTriple::SetArmaOriginal(IArmaEnemigo* Arma)
{
	ArmaOriginal = Arma;
}

void ADecoradorArmaTriple::Disparar(FVector Posicion, FRotator Rotacion)
{
	if (ArmaOriginal)
	{
		ArmaOriginal->Disparar(Posicion, Rotacion);

		FVector DireccionDerecha = FRotationMatrix(Rotacion).GetScaledAxis(EAxis::Y);

		FVector PosIzquierda = Posicion - (DireccionDerecha * 100.0f); // 100 unidades a la izquierda
		FVector PosDerecha = Posicion + (DireccionDerecha * 100.0f);  // 100 unidades a la derecha

		FRotator RotacionIzquierda = Rotacion + FRotator(0.f, -15.f, 0.f);
		FRotator RotacionDerecha = Rotacion + FRotator(0.f, 15.f, 0.f);

		ArmaOriginal->Disparar(PosIzquierda, RotacionIzquierda);
		ArmaOriginal->Disparar(PosDerecha, RotacionDerecha);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, TEXT("11: ¡Decorador Disparo Triple Activado!"));
		}
	}
}

