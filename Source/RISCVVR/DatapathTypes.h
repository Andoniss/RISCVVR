#pragma once
#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DatapathTypes.generated.h"

UENUM(BlueprintType)
enum class EInstructionType : uint8
{
    RType   UMETA(DisplayName = "R-Type (add/sub/and/or)"),
    Load    UMETA(DisplayName = "Load (lw)"),
    Store   UMETA(DisplayName = "Store (sw)"),
    Branch  UMETA(DisplayName = "Branch (beq)"),
    Jump    UMETA(DisplayName = "Jump (jal)")
};

USTRUCT(BlueprintType)
struct FInstructionPath : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EInstructionType InstructionType;

    // ID-та на mesh компонентите, които трябва да се "повдигнат"
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FName> ActiveComponentIDs;

    // ID-та на жиците (spline mesh актьори), които светят
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FName> ActiveWireIDs;

    // Имена на контролни сигнали, само за информационен UI текст
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FString> ActiveControlSignals;

    // Цвят, специфичен за типа инструкция
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor HighlightColor;
};

// Статична топология: една жица = едно свързване между два компонента.
// Дефинира се ВЕДНЪЖ, независимо от типа инструкция (виж Фаза 1).
USTRUCT(BlueprintType)
struct FDatapathConnection : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName WireID; // ID на самия spline mesh actor за тази жица

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName FromComponentID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ToComponentID;
};