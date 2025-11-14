#include "DSPromiseFunctionLibrary.h"


FDSPromise UDSPromiseFunctionLibrary::Promise(const FOnDSPromiseDynamicDelegate& Exec)
{
	FDSPromise NewPromise;
	if (Exec.IsBound())
	{
		Exec.Execute(NewPromise);
	}
	return NewPromise;
}

void UDSPromiseFunctionLibrary::ResolvePromise(FDSPromise Promise, UObject* NewReturnObject)
{
	Promise.Resolve();
}

void UDSPromiseFunctionLibrary::RejectPromise(FDSPromise Promise, FString NewErrorString)
{
	Promise.Reject(NewErrorString);
}

bool UDSPromiseFunctionLibrary::IsSettled(const FDSPromise& Promise)
{
	return Promise.IsSettled();
}

bool UDSPromiseFunctionLibrary::IsResolved(const FDSPromise& Promise)
{
	return Promise.IsResolved();
}

FDSPromise UDSPromiseFunctionLibrary::Then(FDSPromise Promise, const FOnDSPromiseDynamicDelegate& OnResolved, const FOnDSPromiseDynamicDelegate& OnRejected)
{
	FDSPromiseDelegate OnResolvedWrapper;
	if (OnResolved.IsBound())
	{
		OnResolvedWrapper.BindLambda([OnResolved](FDSPromise Promise)
		{
			OnResolved.Execute(Promise);
		});
	}

	FDSPromiseDelegate OnRejectedWrapper;
	if (OnRejected.IsBound())
	{
		OnRejectedWrapper.BindLambda([OnRejected](FDSPromise Promise)
		{
			OnRejected.Execute(Promise);
		});
	}

	return Promise.Then(OnResolvedWrapper, OnRejectedWrapper);
}

FDSPromise UDSPromiseFunctionLibrary::Chain(FDSPromise CurrentPromise, FDSPromise NextPromise)
{
	return CurrentPromise.Chain(NextPromise);
}

FInstancedStruct UDSPromiseFunctionLibrary::GetReturnObject(const FDSPromise& Promise)
{
	return Promise.GetReturnValue();
}

FString UDSPromiseFunctionLibrary::GetErrorString(const FDSPromise& Promise)
{
	return Promise.GetErrorString();
}

FDSPromise UDSPromiseFunctionLibrary::PromiseAll(TArray<FDSPromise> Promises)
{
	FDSPromise ResultPromise;

	if (Promises.Num() == 0)
	{
		ResultPromise.Resolve();
		return ResultPromise;
	}

	int32 PromisesCount = Promises.Num();
	TSharedRef<int32> SharedResolvedCount = MakeShared<int32>(0);

	auto LambdaResolved = [ResultPromise, PromisesCount, SharedResolvedCount](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}

		(*SharedResolvedCount)++;
		
		if (SharedResolvedCount.Get() >= PromisesCount)
		{
			ResultPromise.Resolve();
		}
	};

	auto LambdaRejected = [ResultPromise](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}
		
		ResultPromise.Reject();
	};

	for (FDSPromise Promise : Promises)
	{
		Promise.Then(LambdaResolved, LambdaRejected);
	}

	return ResultPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseAny(TArray<FDSPromise> Promises)
{
	FDSPromise ResultPromise;

	if (Promises.Num() == 0)
	{
		ResultPromise.Resolve();
		return ResultPromise;
	}

	int32 PromisesCount = Promises.Num();
	TSharedRef<int32> SharedRejectedCount = MakeShared<int32>(0);

	auto LambdaResolved = [ResultPromise](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}
		
		ResultPromise.Resolve();
	};

	auto LambdaRejected = [ResultPromise, PromisesCount, SharedRejectedCount](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}

		(*SharedRejectedCount)++;
		
		if (SharedRejectedCount.Get() >= PromisesCount)
		{
			ResultPromise.Reject();
		}
	};

	for (FDSPromise Promise : Promises)
	{
		Promise.Then(LambdaResolved, LambdaRejected);
	}

	return ResultPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseRace(TArray<FDSPromise> Promises)
{
	FDSPromise ResultPromise;

	if (Promises.Num() == 0)
	{
		ResultPromise.Resolve();
		return ResultPromise;
	}

	auto LambdaResolved = [ResultPromise](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}
		ResultPromise.Resolve();
	};

	auto LambdaRejected = [ResultPromise](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}
		ResultPromise.Reject();
	};

	for (FDSPromise Promise : Promises)
	{
		Promise.Then(LambdaResolved, LambdaRejected);
	}

	return ResultPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseAllSettled(TArray<FDSPromise> Promises)
{
	FDSPromise ResultPromise;

	if (Promises.Num() == 0)
	{
		ResultPromise.Resolve();
		return ResultPromise;
	}

	int32 PromisesCount = Promises.Num();
	TSharedRef<int32> SharedFinishedCount = MakeShared<int32>(0);

	auto Lambda = [ResultPromise, PromisesCount, SharedFinishedCount](FDSPromise Promise) mutable
	{
		if (ResultPromise.IsSettled())
		{
			return;
		}

		(*SharedFinishedCount)++;
		if (SharedFinishedCount.Get() >= PromisesCount)
		{
			ResultPromise.Resolve();
		}
	};

	for (FDSPromise Promise : Promises)
	{
		Promise.Finally(Lambda);
	}

	return ResultPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseDelay(float Duration, const UObject* WorldContextObject)
{
	FDSPromise OutPromise;

	if (!IsValid(WorldContextObject) || !WorldContextObject->GetWorld() || Duration <= 0.f)
	{
		OutPromise.Reject();
		return OutPromise;
	}

	UWorld* World = WorldContextObject->GetWorld();

	FTimerHandle Handle;
	World->GetTimerManager().SetTimer(
		Handle,
		[OutPromise]() mutable { OutPromise.Resolve(); },
		Duration,
		false
	);

	return OutPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseDelayNextTick(const UObject* WorldContextObject)
{
	FDSPromise OutPromise;
	if (!IsValid(WorldContextObject) || !WorldContextObject->GetWorld())
	{
		OutPromise.Reject();
		return OutPromise;
	}

	UWorld* World = WorldContextObject->GetWorld();

	World->GetTimerManager().SetTimerForNextTick(
		[OutPromise]() mutable { OutPromise.Resolve(); }
	);

	return OutPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseRetry(const FDSPromiseDelegate& Exec, int32 MaxAttempts)
{
	FDSPromise OutPromise;

	int32 MaxAllowedAttempts = FMath::Max(MaxAttempts, 1);
	
	TSharedRef<int32> AttemptCount = MakeShared<int32>(0);
	TSharedRef<TFunction<void()>> ExecuteAttempt = MakeShared<TFunction<void()>>();
	
	*ExecuteAttempt = [OutPromise, MaxAllowedAttempts, AttemptCount, Exec, ExecuteAttempt]() mutable
	{
		if (OutPromise.IsSettled())
		{
			return;
		}

		(*AttemptCount)++;

		FDSPromise::Promise(Exec).Then(
			[OutPromise](FDSPromise) mutable { OutPromise.Resolve(); },
			[OutPromise, ExecuteAttempt, AttemptCount, MaxAllowedAttempts](FDSPromise) mutable
			{
				if (AttemptCount.Get() >= MaxAllowedAttempts)
				{
					OutPromise.Reject();
				}
				else
				{
					(*ExecuteAttempt)();
				}
			}
		);
	};
	
	(*ExecuteAttempt)();

	return OutPromise;
}

FDSPromise UDSPromiseFunctionLibrary::PromiseRetry(const FOnDSPromiseDynamicDelegate& Exec, int32 MaxAttempts)
{
	FDSPromiseDelegate ExecProxy;
	if (Exec.IsBound())
	{
		ExecProxy.BindLambda([Exec](FDSPromise Promise)
		{
			Exec.Execute(Promise);
		});
	}
	return PromiseRetry(ExecProxy, MaxAttempts);
}
