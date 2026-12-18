#pragma once

#include "lemonadepipe/PipelineFilter.h"

class MultiplyFloatFilter : public PipelineFilter<1, 1>
{
public:
    MultiplyFloatFilter(const float& coefficient);
    virtual ~MultiplyFloatFilter();

    virtual void Process() override;

private:
    float coefficient_;
    float result_;
};
