
#pragma once

#include "CoreMinimal.h"
#include "DSPromise.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "DSPromiseAsyncTasks.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDSPromiseAsyncActionDelegate);

UCLASS(BlueprintType)
class DUCHESSPROMISES_API UDSPromiseThenAsyncAction : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FDSPromiseAsyncActionDelegate OnResolved;

	UPROPERTY(BlueprintAssignable)
	FDSPromiseAsyncActionDelegate OnRejected;

	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"), Category = "DSPromise")
	static UDSPromiseThenAsyncAction* ThenAction(FDSPromise CurrentPromise, FDSPromise& NextPromise);

	virtual void Activate() override;

private:
	virtual void EndTask();

	FDSPromise CurrentPromise;
	FDSPromise NextPromise;
};
