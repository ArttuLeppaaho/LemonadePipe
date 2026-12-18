#pragma once

#include "lemonadepipe/PipelineSink.h"

class PrintTextSink : public PipelineSink<1>
{
public:
    PrintTextSink();
    virtual ~PrintTextSink();

    virtual void Process() override;
};
