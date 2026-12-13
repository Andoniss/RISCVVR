#include "DataComponentActor.h"

ADatapathComponentActor::ADatapathComponentActor()
{
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
    Mesh->SetMobility(EComponentMobility::Movable);
}

void ADatapathComponentActor::SetActivated(bool bActivated, FLinearColor Color)
{
    OnActivatedChanged(bActivated, Color); // делегира на Blueprint визуалния ефект
}