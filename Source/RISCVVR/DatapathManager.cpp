#include "DatapathManager.h"
#include "DataComponentActor.h"
#include "Kismet/GameplayStatics.h"

ADatapathManager::ADatapathManager() {}

void ADatapathManager::BeginPlay()
{
    Super::BeginPlay();

    TArray<AActor*> Found;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADatapathComponentActor::StaticClass(), Found);
    for (AActor* Actor : Found)
    {
        if (auto* Comp = Cast<ADatapathComponentActor>(Actor))
        {
            RegisteredComponents.Add(Comp->ComponentID, Comp);
        }
    }
}

void ADatapathManager::PlayInstructionPath(EInstructionType Type)
{
    if (!InstructionPathsTable) return;

    TArray<FInstructionPath*> Rows;
    InstructionPathsTable->GetAllRows<FInstructionPath>(TEXT("PlayInstructionPath"), Rows);

    for (FInstructionPath* Row : Rows)
    {
        if (Row && Row->InstructionType == Type)
        {
            TSet<FName> ActiveSet(Row->ActiveComponentIDs);

            for (const FName& ID : Row->ActiveComponentIDs)
            {
                if (auto* Comp = RegisteredComponents.FindRef(ID))
                {
                    Comp->SetActivated(true, Row->HighlightColor);
                }
            }
            // Парчета от линиите, зададени ръчно в таблицата
            for (const FName& WireID : Row->ActiveWireIDs)
            {
                if (auto* Wire = RegisteredComponents.FindRef(WireID))
                {
                    Wire->SetActivated(true, Row->HighlightColor);
                }
            }
            // Жица свети, само ако ДВАТА компонента, които свързва, са активни —
            // не се задава ръчно за всеки тип инструкция.
            if (ConnectionsTable)
            {
                TArray<FDatapathConnection*> Connections;
                ConnectionsTable->GetAllRows<FDatapathConnection>(TEXT("PlayInstructionPath"), Connections);
                for (FDatapathConnection* Conn : Connections)
                {
                    if (Conn && ActiveSet.Contains(Conn->FromComponentID) && ActiveSet.Contains(Conn->ToComponentID))
                    {
                        if (auto* WireComp = RegisteredComponents.FindRef(Conn->WireID))
                        {
                            WireComp->SetActivated(true, Row->HighlightColor);
                        }
                    }
                }
            }

            OnPathInfoReady(*Row);
            bIsPathActive = true;
            return;
        }
    }
}

void ADatapathManager::ResetDatapath()
{
    for (auto& Pair : RegisteredComponents)
    {
        Pair.Value->SetActivated(false, FLinearColor::White);
    }
    bIsPathActive = false;
}