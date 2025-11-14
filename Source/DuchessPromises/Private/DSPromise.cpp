#include "DSPromise.h"

struct FDSPromiseChainEntry
{
	FDSPromise NextPromise;
	FDSPromiseDelegate ThenCallback;
	FDSPromiseDelegate CatchCallback;
};

class FDSPromise_Impl
{
public:
	bool bIsSettled = false;
	bool bIsResolved = false;

	TArray<FDSPromiseChainEntry> PromiseChains;

	FInstancedStruct ReturnValue;
	FString ErrorString;

	static FDSPromiseDelegate CreateSimpleThenCallback()
	{
		return FDSPromiseDelegate::CreateLambda([](FDSPromise Promise)
		{
			Promise.Resolve();
		});
	}

	static FDSPromiseDelegate CreateSimpleCatchCallback()
	{
		return FDSPromiseDelegate::CreateLambda([](FDSPromise Promise)
		{
			Promise.Reject();
		});
	}

	void Resolve(const FInstancedStruct& InReturnValue)
	{
		if (bIsSettled)
		{
			return;
		}

		ReturnValue = InReturnValue;
		bIsSettled = true;
		bIsResolved = true;

		for (const FDSPromiseChainEntry& Chain : PromiseChains)
		{
			Chain.ThenCallback.Execute(Chain.NextPromise);
		}
		PromiseChains.Empty();
	}

	void Reject(const FString& InErrorString)
	{
		if (bIsSettled)
		{
			return;
		}

		ErrorString = InErrorString;
		bIsSettled = true;
		bIsResolved = false;

		for (const FDSPromiseChainEntry& Chain : PromiseChains)
		{
			Chain.CatchCallback.Execute(Chain.NextPromise);
		}
		PromiseChains.Empty();
	}
};

FDSPromise::FDSPromise()
{
	Impl = MakeShared<FDSPromise_Impl>();
}

FDSPromise FDSPromise::Promise(const FDSPromiseDelegate& Exec)
{
	FDSPromise NewPromise;
	if (Exec.IsBound())
	{
		Exec.Execute(NewPromise);
	}
	return NewPromise;
}

FDSPromise FDSPromise::Promise(TFunction<void(FDSPromise)> Function)
{
	FDSPromiseDelegate Delegate = FDSPromiseDelegate::CreateLambda(Function);
	return Promise(Delegate);
}

FDSPromise FDSPromise::Chain(FDSPromise NextPromise)
{
	if (Impl->bIsSettled)
	{
		if (Impl->bIsResolved)
		{
			NextPromise.Resolve();
		}
		else
		{
			NextPromise.Reject();
		}
	}
	else
	{
		FDSPromiseChainEntry ChainEntry;
		ChainEntry.NextPromise = NextPromise;
		ChainEntry.ThenCallback = FDSPromise_Impl::CreateSimpleThenCallback();
		ChainEntry.CatchCallback = FDSPromise_Impl::CreateSimpleCatchCallback();
		Impl->PromiseChains.Add(ChainEntry);
	}

	return NextPromise;
}

void FDSPromise::Resolve(const FInstancedStruct& ReturnValue) { Impl->Resolve(ReturnValue); }

void FDSPromise::Reject(const FString& ErrorString) { Impl->Reject(ErrorString); }

bool FDSPromise::IsSettled() const { return Impl->bIsSettled; }

bool FDSPromise::IsResolved() const { return Impl->bIsResolved; }

FInstancedStruct FDSPromise::GetReturnValue() const { return Impl->ReturnValue; }

FString FDSPromise::GetErrorString() const { return Impl->ErrorString; }

FDSPromise FDSPromise::Then(const FDSPromiseDelegate& OnResolved, const FDSPromiseDelegate& OnRejected)
{
	FDSPromise NextPromise;

	if (IsSettled())
	{
		if (IsResolved())
		{
			if (OnResolved.IsBound())
			{
				OnResolved.Execute(NextPromise);
			}
			else
			{
				NextPromise.Resolve();
			}
		}
		else
		{
			if (OnRejected.IsBound())
			{
				OnRejected.Execute(NextPromise);
			}
			else
			{
				NextPromise.Reject();
			}
		}
	}
	else
	{
		FDSPromiseChainEntry ChainEntry;
		ChainEntry.NextPromise = NextPromise;
		ChainEntry.ThenCallback = OnResolved.IsBound() ? OnResolved : FDSPromise_Impl::CreateSimpleThenCallback();
		ChainEntry.CatchCallback = OnRejected.IsBound() ? OnRejected : FDSPromise_Impl::CreateSimpleCatchCallback();

		Impl->PromiseChains.Add(ChainEntry);
	}

	return NextPromise;
}

FDSPromise FDSPromise::Then(TFunction<void(FDSPromise)> ResolvedFunction, TFunction<void(FDSPromise)> RejectedFunction)
{
	FDSPromiseDelegate ResolvedDelegate = FDSPromiseDelegate::CreateLambda(ResolvedFunction);

	FDSPromiseDelegate RejectedDelegate = FDSPromiseDelegate::CreateLambda(RejectedFunction);

	return Then(ResolvedDelegate, RejectedDelegate);
}
