#pragma once

#include "lemonadepipe/PipelineSource.h"

#include <string>
#include <fstream>

class TextFileSource : public PipelineSource<1>
{
public:
    TextFileSource(const std::string& filePath);
    virtual ~TextFileSource();

    virtual void Process() override;

    bool EndOfFile() const;

private:
    const int TEXT_BUFFER_SIZE = 256;

    std::ifstream ifstream_;
    char* textBuffer_;
};
