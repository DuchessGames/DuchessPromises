
#include "DSPromiseAsyncTasks.h"

UDSPromiseThenAsyncAction* UDSPromiseThenAsyncAction::ThenAction(FDSPromise CurrentPromise, FDSPromise& NextPromise)
{
	UDSPromiseThenAsyncAction* Action = NewObject<UDSPromiseThenAsyncAction>();
	Action->CurrentPromise = CurrentPromise;
	NextPromise = Action->NextPromise;
	return Action;
}

void UDSPromiseThenAsyncAction::Activate()
{
	Super::Activate();
	CurrentPromise.Then(
		FDSPromiseDelegate::CreateWeakLambda(this, [this](FDSPromise NPromise)
		{
			if (OnResolved.IsBound())
			{
				OnResolved.Broadcast();
			}
			else
			{
				NextPromise.Resolve();
			}
			EndTask();
		}),
		FDSPromiseDelegate::CreateWeakLambda(this,[this](FDSPromise NPromise)
		{
			if (OnRejected.IsBound())
			{
				OnRejected.Broadcast();
			}
			else
			{
				NextPromise.Reject();
			}
			EndTask();
		})
	);
}

void UDSPromiseThenAsyncAction::EndTask()
{
	SetReadyToDestroy();
	MarkAsGarbage();
}
