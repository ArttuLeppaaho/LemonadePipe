#include "PrintTextSink.h"

#include <iostream>
#include <string>

PrintTextSink::PrintTextSink()
{
    GetInputPin<0>().Initialize(this, "text");
}

PrintTextSink::~PrintTextSink()
{

}

void PrintTextSink::Process()
{
    const uint8_t* inputData = GetInputPin<0>().GetData();
	uint32_t inputSize = GetInputPin<0>().GetSize();

	if (inputData == nullptr || inputSize == 0)
	{
		return;
	}

    std::cout << std::string(reinterpret_cast<const char*>(inputData), inputSize) << std::endl;
}
