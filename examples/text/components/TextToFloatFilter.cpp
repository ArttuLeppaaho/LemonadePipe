#include "TextToFloatFilter.h"

TextToFloatFilter::TextToFloatFilter() : parsedFloat_(0.0f)
{
    GetInputPin<0>().Initialize(this, "text");
    GetOutputPin<0>().Initialize(this, "float");

	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

TextToFloatFilter::~TextToFloatFilter()
{
	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

void TextToFloatFilter::Process()
{
    const uint8_t* inputData = GetInputPin<0>().GetData();
	uint32_t inputSize = GetInputPin<0>().GetSize();

	if (inputData == nullptr || inputSize == 0)
	{
		GetOutputPin<0>().SetData(nullptr);
		GetOutputPin<0>().SetSize(0);

		return;
	}

	parsedFloat_ = std::stof(std::string(reinterpret_cast<const char*>(inputData), inputSize));

    GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(&parsedFloat_));
	GetOutputPin<0>().SetSize(inputSize);
}
