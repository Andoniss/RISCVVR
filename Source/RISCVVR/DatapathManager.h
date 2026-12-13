#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DatapathTypes.h"
#include "DataComponentActor.h"
#include "DatapathManager.generated.h"

UCLASS(Blueprintable)
class RISCVVR_API ADatapathManager : public AActor
{
    GENERATED_BODY()

public:
    ADatapathManager();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Datapath")
    UDataTable* InstructionPathsTable;

    // Статичната топология (FDatapathConnection редове) — попълва се веднъж
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Datapath")
    UDataTable* ConnectionsTable;

    // Регистрирани компоненти в сцената (попълва се в BeginPlay чрез tag search)
    UPROPERTY(BlueprintReadOnly)
    TMap<FName, ADatapathComponentActor*> RegisteredComponents;

    UFUNCTION(BlueprintCallable, Category="Datapath")
    void PlayInstructionPath(EInstructionType Type);

    UFUNCTION(BlueprintCallable, Category="Datapath")
    void ResetDatapath();

    // Blueprint hook: извиква се след като данните за пътя са готови,
    // за да покаже допълнителен UI (напр. текст с активните сигнали)
    UFUNCTION(BlueprintImplementableEvent, Category="Datapath")
    void OnPathInfoReady(const FInstructionPath& PathData);

protected:
    virtual void BeginPlay() override;

private:
    bool bIsPathActive = false;
};