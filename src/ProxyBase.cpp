#include "lemonadepipe/ProxyBase.h"

ProxyBase::~ProxyBase()
{
	for (int i = 0; i < components_.size(); i++)
	{
		delete components_[i];
	}

	components_.clear();
}

void ProxyBase::Process()
{
	for (int i = 0; i < components_.size(); i++)
	{
		components_[i]->Process();
	}
}
