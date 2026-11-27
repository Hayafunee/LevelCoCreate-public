#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LevelCoCreateLiveTextComponent.generated.h"

class UTextRenderComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLevelCoCreateTextChanged, const FText&, Text);

UENUM(BlueprintType)
enum class ELevelCoCreateTextResult : uint8
{
    Applied,
    RevisionConflict,
    InactiveSession
};

UCLASS(ClassGroup=(LevelCoCreate), meta=(BlueprintSpawnableComponent))
class LEVELCOCREATE_API ULevelCoCreateLiveTextComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Live Text")
    FText InitialText;

    // Optional name of a Text Render component on the same actor.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Live Text")
    FName TextRenderComponentName;

    UPROPERTY(BlueprintAssignable, Category="Live Text")
    FLevelCoCreateTextChanged OnTextChanged;

    UFUNCTION(BlueprintPure, Category="Live Text")
    FText GetLiveText() const;

    UFUNCTION(BlueprintPure, Category="Live Text")
    int32 GetRevision() const { return Revision; }

    UFUNCTION(BlueprintPure, Category="Live Text")
    bool IsSessionActive() const;

    UFUNCTION(BlueprintCallable, Category="Live Text")
    ELevelCoCreateTextResult SetLiveText(const FText& NewText, int32 ExpectedRevision);

    UFUNCTION(BlueprintCallable, Category="Live Text")
    ELevelCoCreateTextResult ResetLiveText(int32 ExpectedRevision);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    void RefreshTextRender() const;

    UPROPERTY(Transient)
    FText LiveText;

    int32 Revision = 0;
    bool bSessionActive = false;
    TWeakObjectPtr<UTextRenderComponent> TextRender;
};
