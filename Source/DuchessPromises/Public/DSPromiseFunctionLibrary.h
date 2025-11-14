#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "DSPromise.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "DSPromiseFunctionLibrary.generated.h"

DECLARE_DYNAMIC_DELEGATE_OneParam(FOnDSPromiseDynamicDelegate, FDSPromise, NextPromise);

UCLASS()
class DUCHESSPROMISES_API UDSPromiseFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (AutoCreateRefTerm="Exec"), Category = "DSPromise")
	[[nodiscard]] static FDSPromise Promise(const FOnDSPromiseDynamicDelegate& Exec);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	static void ResolvePromise(FDSPromise Promise, UObject* NewReturnObject = nullptr);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	static void RejectPromise(FDSPromise Promise, FString NewErrorString = "");

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DSPromise")
	[[nodiscard]] static bool IsSettled(const FDSPromise& Promise);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "DSPromise")
	[[nodiscard]] static bool IsResolved(const FDSPromise& Promise);

	UFUNCTION(BlueprintCallable, meta=(AutoCreateRefTerm="OnRejected"), Category = "DSPromise")
	static FDSPromise Then(FDSPromise Promise, const FOnDSPromiseDynamicDelegate& OnResolved, const FOnDSPromiseDynamicDelegate& OnRejected);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	static FDSPromise Catch(FDSPromise Promise, const FOnDSPromiseDynamicDelegate& OnRejected) { return Then(Promise, FOnDSPromiseDynamicDelegate(), OnRejected); }

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	static FDSPromise Finally(FDSPromise Promise, const FOnDSPromiseDynamicDelegate& OnFinally) { return Then(Promise, OnFinally, OnFinally); }
	

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	static FDSPromise Chain( FDSPromise CurrentPromise, FDSPromise NextPromise);
	
	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static  FInstancedStruct GetReturnObject(const FDSPromise& Promise);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static  FString GetErrorString(const FDSPromise& Promise);

// promises factory
	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseAll(TArray<FDSPromise> Promises);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseAny(TArray<FDSPromise> Promises);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseRace(TArray<FDSPromise> Promises);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseAllSettled(TArray<FDSPromise> Promises);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject"), Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseDelay(float Duration, const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject"), Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseDelayNextTick(const UObject* WorldContextObject);
	
	[[nodiscard]] static FDSPromise PromiseRetry(const FDSPromiseDelegate& Exec, int32 MaxAttempts);

	UFUNCTION(BlueprintCallable, Category = "DSPromise")
	[[nodiscard]] static FDSPromise PromiseRetry(const FOnDSPromiseDynamicDelegate& Exec, int32 MaxAttempts);

};
