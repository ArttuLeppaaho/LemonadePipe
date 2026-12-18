#include "FloatToTextFilter.h"

FloatToTextFilter::FloatToTextFilter()
{
    GetInputPin<0>().Initialize(this, "float");
    GetOutputPin<0>().Initialize(this, "text");

	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

FloatToTextFilter::~FloatToTextFilter()
{
	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

void FloatToTextFilter::Process()
{
    const uint8_t* inputData = GetInputPin<0>().GetData();
	uint32_t inputSize = GetInputPin<0>().GetSize();

	if (inputData == nullptr || inputSize != sizeof(float))
	{
		GetOutputPin<0>().SetData(nullptr);
		GetOutputPin<0>().SetSize(0);

		return;
	}

	text_ = std::to_string(*reinterpret_cast<const float*>(inputData));

    GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(text_.data()));
	GetOutputPin<0>().SetSize(inputSize);
}
