#include "CoreMinimal.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Framework/Docking/TabManager.h"
#include "GameFramework/Actor.h"
#include "LevelCoCreateLiveTextComponent.h"
#include "Modules/ModuleManager.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SComboBox.h"
#include "Widgets/Input/SMultiLineEditableTextBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Text/STextBlock.h"
#include "WorkspaceMenuStructure.h"
#include "WorkspaceMenuStructureModule.h"

#define LOCTEXT_NAMESPACE "LevelCoCreateEditor"

namespace
{
const FName LiveTextTabId(TEXT("LevelCoCreateLiveText"));

struct FTextTarget
{
    FString Label;
    TWeakObjectPtr<ULevelCoCreateLiveTextComponent> Component;
};

using FTextTargetPtr = TSharedPtr<FTextTarget>;

class SLevelCoCreateLiveText : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SLevelCoCreateLiveText) {}
    SLATE_END_ARGS()

    void Construct(const FArguments&)
    {
        ChildSlot.Padding(12)
        [
            SNew(SVerticalBox)
            + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
            [
                SNew(STextBlock)
                .Text(LOCTEXT("Instructions", "Start PIE, refresh targets, select a Live Text Component, then apply your draft."))
            ]
            + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 8, 0)
                [
                    SNew(SButton).Text(LOCTEXT("Refresh", "Refresh Targets"))
                    .OnClicked(this, &SLevelCoCreateLiveText::RefreshTargets)
                ]
                + SHorizontalBox::Slot().FillWidth(1)
                [
                    SAssignNew(TargetPicker, SComboBox<FTextTargetPtr>)
                    .OptionsSource(&Targets)
                    .OnGenerateWidget_Lambda([](FTextTargetPtr Target)
                    {
                        return SNew(STextBlock).Text(FText::FromString(Target->Label));
                    })
                    .OnSelectionChanged(this, &SLevelCoCreateLiveText::SelectTarget)
                    [
                        SNew(STextBlock).Text_Lambda([this]
                        {
                            return Selected ? FText::FromString(Selected->Label)
                                : LOCTEXT("PickTarget", "Select a PIE text target");
                        })
                    ]
                ]
            ]
            + SVerticalBox::Slot().FillHeight(1).Padding(0, 0, 0, 8)
            [
                SAssignNew(Draft, SMultiLineEditableTextBox)
                .IsEnabled(this, &SLevelCoCreateLiveText::HasActiveTarget)
            ]
            + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 8, 0)
                [
                    SNew(SButton).Text(LOCTEXT("Apply", "Apply to PIE"))
                    .IsEnabled(this, &SLevelCoCreateLiveText::HasActiveTarget)
                    .OnClicked(this, &SLevelCoCreateLiveText::ApplyDraft)
                ]
                + SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 8, 0)
                [
                    SNew(SButton).Text(LOCTEXT("Reload", "Reload Current"))
                    .IsEnabled(this, &SLevelCoCreateLiveText::HasActiveTarget)
                    .OnClicked(this, &SLevelCoCreateLiveText::ReloadCurrent)
                ]
                + SHorizontalBox::Slot().AutoWidth()
                [
                    SNew(SButton).Text(LOCTEXT("Reset", "Reset to Initial"))
                    .IsEnabled(this, &SLevelCoCreateLiveText::HasActiveTarget)
                    .OnClicked(this, &SLevelCoCreateLiveText::ResetText)
                ]
            ]
            + SVerticalBox::Slot().AutoHeight()
            [
                SNew(STextBlock).Text_Lambda([this] { return Status; }).AutoWrapText(true)
            ]
        ];

        RefreshTargets();
    }

private:
    FReply RefreshTargets()
    {
        TargetPicker->ClearSelection();
        Targets.Reset();

        if (GEngine)
        {
            for (const FWorldContext& Context : GEngine->GetWorldContexts())
            {
                UWorld* World = Context.World();
                if (!World || Context.WorldType != EWorldType::PIE)
                {
                    continue;
                }

                for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
                {
                    TInlineComponentArray<ULevelCoCreateLiveTextComponent*> Components(*Actor);
                    for (ULevelCoCreateLiveTextComponent* Component : Components)
                    {
                        if (Component->IsSessionActive())
                        {
                            auto Target = MakeShared<FTextTarget>();
                            Target->Label = FString::Printf(TEXT("PIE %d | %s"),
                                Context.PIEInstance, *Component->GetPathName(World));
                            Target->Component = Component;
                            Targets.Add(Target);
                        }
                    }
                }
            }
        }

        Targets.Sort([](const FTextTargetPtr& A, const FTextTargetPtr& B) { return A->Label < B->Label; });
        TargetPicker->RefreshOptions();
        Status = Targets.IsEmpty() ? LOCTEXT("NoTargets", "No active Live Text Components found in PIE.")
            : FText::Format(LOCTEXT("FoundTargets", "Found {0} text target(s)."), FText::AsNumber(Targets.Num()));
        return FReply::Handled();
    }

    ULevelCoCreateLiveTextComponent* GetActiveTarget() const
    {
        ULevelCoCreateLiveTextComponent* Component = Selected ? Selected->Component.Get() : nullptr;
        return Component && Component->IsSessionActive() ? Component : nullptr;
    }

    bool HasActiveTarget() const { return GetActiveTarget() != nullptr; }

    void SelectTarget(FTextTargetPtr Target, ESelectInfo::Type)
    {
        Selected = Target;
        if (ULevelCoCreateLiveTextComponent* Component = GetActiveTarget())
        {
            LoadText(*Component);
            Status = LOCTEXT("Loaded", "Loaded current PIE text.");
        }
        else
        {
            Draft->SetText(FText::GetEmpty());
        }
    }

    void LoadText(const ULevelCoCreateLiveTextComponent& Component)
    {
        ExpectedRevision = Component.GetRevision();
        Draft->SetText(Component.GetLiveText());
    }

    FReply ReloadCurrent()
    {
        if (ULevelCoCreateLiveTextComponent* Component = GetActiveTarget())
        {
            LoadText(*Component);
            Status = LOCTEXT("Reloaded", "Reloaded current PIE text.");
        }
        return FReply::Handled();
    }

    FReply ApplyDraft() { return EditText(false); }
    FReply ResetText() { return EditText(true); }

    FReply EditText(bool bReset)
    {
        ULevelCoCreateLiveTextComponent* Component = GetActiveTarget();
        if (!Component)
        {
            Status = LOCTEXT("SessionEnded", "The PIE target is no longer active. Refresh targets.");
            return FReply::Handled();
        }

        const ELevelCoCreateTextResult Result = bReset
            ? Component->ResetLiveText(ExpectedRevision)
            : Component->SetLiveText(FText::AsCultureInvariant(Draft->GetText().ToString()), ExpectedRevision);

        if (Result == ELevelCoCreateTextResult::Applied)
        {
            if (const ULevelCoCreateLiveTextComponent* Current = GetActiveTarget())
            {
                LoadText(*Current);
            }
            Status = LOCTEXT("Applied", "Updated the PIE instance.");
        }
        else if (Result == ELevelCoCreateTextResult::RevisionConflict)
        {
            Status = LOCTEXT("Conflict", "The text changed elsewhere. Copy your draft if needed, then reload current text.");
        }
        else
        {
            Status = LOCTEXT("SessionEnded", "The PIE target is no longer active. Refresh targets.");
        }
        return FReply::Handled();
    }

    TArray<FTextTargetPtr> Targets;
    TSharedPtr<SComboBox<FTextTargetPtr>> TargetPicker;
    TSharedPtr<SMultiLineEditableTextBox> Draft;
    FTextTargetPtr Selected;
    int32 ExpectedRevision = 0;
    FText Status;
};
}

class FLevelCoCreateEditorModule : public IModuleInterface
{
public:
    void StartupModule() override
    {
        FGlobalTabmanager::Get()->RegisterNomadTabSpawner(LiveTextTabId,
            FOnSpawnTab::CreateLambda([](const FSpawnTabArgs&)
            {
                return SNew(SDockTab).TabRole(ETabRole::NomadTab)
                [
                    SNew(SLevelCoCreateLiveText)
                ];
            }))
            .SetDisplayName(LOCTEXT("TabTitle", "LevelCoCreate Live Text"))
            .SetGroup(WorkspaceMenu::GetMenuStructure().GetLevelEditorCategory());
    }

    void ShutdownModule() override
    {
        auto Manager = FGlobalTabmanager::Get();
        if (TSharedPtr<SDockTab> Tab = Manager->FindExistingLiveTab(FTabId(LiveTextTabId)))
        {
            Tab->RequestCloseTab();
        }
        Manager->UnregisterNomadTabSpawner(LiveTextTabId);
    }
};

IMPLEMENT_MODULE(FLevelCoCreateEditorModule, LevelCoCreateEditor)

#undef LOCTEXT_NAMESPACE
