#pragma once

#include "lemonadepipe/PipelineFilter.h"

#include <string>

class FloatToTextFilter : public PipelineFilter<1, 1>
{
public:
    FloatToTextFilter();
    virtual ~FloatToTextFilter();

    virtual void Process() override;

private:
    std::string text_;
};
