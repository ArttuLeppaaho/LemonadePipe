#pragma once

#include "lemonadepipe/PipelineFilter.h"

class TextToFloatFilter : public PipelineFilter<1, 1>
{
public:
    TextToFloatFilter();
    virtual ~TextToFloatFilter();

    virtual void Process() override;

private:
    float parsedFloat_;
};
