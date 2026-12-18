#pragma once

#include "lemonadepipe/PipelineFilter.h"

class CapitalizeTextFilter : public PipelineFilter<1, 1>
{
public:
    CapitalizeTextFilter();
    virtual ~CapitalizeTextFilter();

    virtual void Process() override;

private:
    char* textBuffer_;
};
