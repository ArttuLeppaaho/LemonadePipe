#include "CapitalizeTextFilter.h"

CapitalizeTextFilter::CapitalizeTextFilter() : textBuffer_(nullptr)
{
    GetInputPin<0>().Initialize(this, "text");
    GetOutputPin<0>().Initialize(this, "text");

	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

CapitalizeTextFilter::~CapitalizeTextFilter()
{
    delete[] textBuffer_;
    textBuffer_ = nullptr;
}

void CapitalizeTextFilter::Process()
{
    const uint8_t* inputData = GetInputPin<0>().GetData();
	uint32_t inputSize = GetInputPin<0>().GetSize();

	if (inputData == nullptr || inputSize == 0)
	{
		GetOutputPin<0>().SetData(nullptr);
		GetOutputPin<0>().SetSize(0);

		return;
	}

    delete[] textBuffer_;
    textBuffer_ = new char[inputSize];

    for (int i = 0; i < inputSize; i++)
    {
        textBuffer_[i] = reinterpret_cast<const char*>(inputData)[i];
    }

    if (textBuffer_[0] >= 'a' && textBuffer_[0] <= 'z')
    {
        textBuffer_[0] = textBuffer_[0] - 32;
    }

    GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(textBuffer_));
	GetOutputPin<0>().SetSize(inputSize);
}
