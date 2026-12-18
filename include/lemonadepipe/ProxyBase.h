#pragma once

#include "lemonadepipe/IPipelineComponent.h"

#include <vector>

// Base class for scaffolding components that store other components inside themselves
class ProxyBase : public virtual IPipelineComponent
{
public:
	virtual ~ProxyBase();

	virtual void Process() override;

protected:
	ProxyBase() { }

	std::vector<IPipelineComponent*> components_;
};
