#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DataComponentActor.generated.h"   // ТРЯБВА да е последният include

UCLASS(Blueprintable)
class RISCVVR_API ADatapathComponentActor : public AActor
{
    GENERATED_BODY()

public:
    ADatapathComponentActor();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Datapath")
    FName ComponentID;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Datapath")
    UStaticMeshComponent* Mesh;

    UFUNCTION(BlueprintCallable, Category = "Datapath")
    void SetActivated(bool bActivated, FLinearColor Color);

    UFUNCTION(BlueprintImplementableEvent, Category = "Datapath")
    void OnActivatedChanged(bool bActivated, FLinearColor Color);
};