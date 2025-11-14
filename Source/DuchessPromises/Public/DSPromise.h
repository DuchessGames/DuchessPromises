#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "DSPromise.generated.h"

struct FDSPromise;
class FDSPromise_Impl;

DECLARE_DELEGATE_OneParam(FDSPromiseDelegate, FDSPromise Promise);

USTRUCT(BlueprintType)
struct DUCHESSPROMISES_API FDSPromise
{
	GENERATED_BODY()

public:
	FDSPromise();

	static FDSPromise Promise(const FDSPromiseDelegate& Exec = FDSPromiseDelegate());
	static FDSPromise Promise(TFunction<void(FDSPromise)> Function);
	template <typename UserClass, typename MethodClass>
	static FDSPromise Promise(UserClass* ExecObject, void (MethodClass::*ExecFunc)(FDSPromise));

	FDSPromise Chain(FDSPromise NextPromise);

	void Resolve(const FInstancedStruct& ReturnValue = FInstancedStruct());
	template <typename T>
	void Resolve(const T& ReturnValue);

	void Reject(const FString& ErrorString = "");

	[[nodiscard]] bool IsSettled() const;
	[[nodiscard]] bool IsResolved() const;

	[[nodiscard]] FInstancedStruct GetReturnValue() const;
	[[nodiscard]] FString GetErrorString() const;


	FDSPromise Then(const FDSPromiseDelegate& OnResolved, const FDSPromiseDelegate& OnRejected = FDSPromiseDelegate());
	FDSPromise Then(TFunction<void(FDSPromise)> ResolvedFunction, TFunction<void(FDSPromise)> RejectedFunction = TFunction<void(FDSPromise)>());
	template <typename UserClass, typename MethodClass>
	FDSPromise Then(UserClass* ResolveObject, void (MethodClass::*ResolvedFunc)(FDSPromise), UserClass* RejectObject = nullptr, void (MethodClass::*RejectedFunc)(FDSPromise) = nullptr);

	FDSPromise Catch(const FDSPromiseDelegate& OnRejected) { return Then(FDSPromiseDelegate(), OnRejected); }
	FDSPromise Catch(TFunction<void(FDSPromise)> RejectedFunction) { return Then(TFunction<void(FDSPromise)>(), RejectedFunction); }
	template <typename UserClass, typename MethodClass>
	FDSPromise Catch(UserClass* RejectObject, void (MethodClass::*RejectedFunc)(FDSPromise*));

	FDSPromise Finally(const FDSPromiseDelegate& OnFinally) { return Then(OnFinally, OnFinally); }
	FDSPromise Finally(TFunction<void(FDSPromise)> FinallyFunction) { return Then(FinallyFunction, FinallyFunction); }
	template <typename UserClass, typename MethodClass>
	FDSPromise Finally(UserClass* FinallyObject, void (MethodClass::*FinallyFunc)(FDSPromise*));

	bool operator==(const FDSPromise& Other) const { return Impl == Other.Impl; }
	bool operator!=(const FDSPromise& Other) const { return !operator==(Other); }

	friend FORCEINLINE uint32 GetTypeHash(FDSPromise Handle)
	{
		return PointerHash(Handle.Impl.Get());
	}

private:
	TSharedPtr<FDSPromise_Impl> Impl;
};

template <typename UserClass, typename MethodClass>
FDSPromise FDSPromise::Promise(UserClass* ExecObject, void (MethodClass::*ExecFunc)(FDSPromise))
{
	FDSPromiseDelegate WrapperDelegate;
	if (ExecObject && ExecFunc)
	{
		WrapperDelegate.BindUObject(ExecObject, ExecFunc);
	}

	return Promise(WrapperDelegate);
}

template <typename T>
void FDSPromise::Resolve(const T& ReturnValue)
{
	FInstancedStruct BaseData = FInstancedStruct::Make(ReturnValue);
	Resolve(BaseData);
}

template <typename UserClass, typename MethodClass>
FDSPromise FDSPromise::Then(UserClass* ResolveObject, void (MethodClass::*ResolvedFunc)(FDSPromise), UserClass* RejectObject, void (MethodClass::*RejectedFunc)(FDSPromise))
{
	FDSPromiseDelegate ResolvedDelegate;
	if (ResolveObject && ResolvedFunc)
	{
		ResolvedDelegate.BindUObject(ResolveObject, ResolvedFunc);
	}

	FDSPromiseDelegate RejectedDelegate;
	if (RejectObject && RejectedFunc)
	{
		RejectedDelegate.BindUObject(RejectObject, RejectedFunc);
	}

	return Then(ResolvedDelegate, RejectedDelegate);
}

template <typename UserClass, typename MethodClass>
FDSPromise FDSPromise::Catch(UserClass* RejectObject, void (MethodClass::*RejectedFunc)(FDSPromise*))
{
	FDSPromiseDelegate RejectedDelegate;
	if (RejectObject && RejectedFunc)
	{
		RejectedDelegate.BindUObject(RejectObject, RejectedFunc);
	}

	return Catch(RejectedDelegate);
}

template <typename UserClass, typename MethodClass>
FDSPromise FDSPromise::Finally(UserClass* FinallyObject, void (MethodClass::*FinallyFunc)(FDSPromise*))
{
	FDSPromiseDelegate FinallyDelegate;
	if (FinallyObject && FinallyFunc)
	{
		FinallyDelegate.BindUObject(FinallyObject, FinallyFunc);
	}

	return Finally(FinallyDelegate);
}

template <>
struct TStructOpsTypeTraits<FDSPromise> : public TStructOpsTypeTraitsBase2<FDSPromise>
{
	enum
	{
		WithCopy = true, // This ensures the opaque type is copied correctly in BPs
		WithIdenticalViaEquality = true,
	};
};
