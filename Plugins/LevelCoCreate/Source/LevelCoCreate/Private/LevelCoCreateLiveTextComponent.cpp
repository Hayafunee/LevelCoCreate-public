#include "LevelCoCreateLiveTextComponent.h"

#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void ULevelCoCreateLiveTextComponent::BeginPlay()
{
    Super::BeginPlay();

    LiveText = InitialText;
    Revision = 0;
    bSessionActive = GetWorld() && GetWorld()->WorldType == EWorldType::PIE;

    if (!bSessionActive)
    {
        return;
    }

    if (!TextRenderComponentName.IsNone())
    {
        TInlineComponentArray<UTextRenderComponent*> Components(GetOwner());
        for (UTextRenderComponent* Component : Components)
        {
            if (Component->GetFName() == TextRenderComponentName)
            {
                TextRender = Component;
                break;
            }
        }
    }

    RefreshTextRender();
}

void ULevelCoCreateLiveTextComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    bSessionActive = false;
    TextRender.Reset();
    Super::EndPlay(EndPlayReason);
}

FText ULevelCoCreateLiveTextComponent::GetLiveText() const
{
    return bSessionActive ? LiveText : InitialText;
}

bool ULevelCoCreateLiveTextComponent::IsSessionActive() const
{
    return bSessionActive && IsValid(GetOwner()) && GetWorld()
        && GetWorld()->WorldType == EWorldType::PIE;
}

ELevelCoCreateTextResult ULevelCoCreateLiveTextComponent::SetLiveText(
    const FText& NewText, int32 ExpectedRevision)
{
    if (!IsSessionActive())
    {
        return ELevelCoCreateTextResult::InactiveSession;
    }

    if (ExpectedRevision != Revision)
    {
        return ELevelCoCreateTextResult::RevisionConflict;
    }

    LiveText = NewText;
    ++Revision;
    RefreshTextRender();

    // A Blueprint listener can submit another edit. Keep this notification's payload stable.
    const FText Notification = LiveText;
    OnTextChanged.Broadcast(Notification);
    return ELevelCoCreateTextResult::Applied;
}

ELevelCoCreateTextResult ULevelCoCreateLiveTextComponent::ResetLiveText(int32 ExpectedRevision)
{
    return SetLiveText(InitialText, ExpectedRevision);
}

void ULevelCoCreateLiveTextComponent::RefreshTextRender() const
{
    if (UTextRenderComponent* Component = TextRender.Get())
    {
        Component->SetText(LiveText);
    }
}
