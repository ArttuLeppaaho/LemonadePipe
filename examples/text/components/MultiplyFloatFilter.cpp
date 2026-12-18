#include "MultiplyFloatFilter.h"

MultiplyFloatFilter::MultiplyFloatFilter(const float& coefficient) : coefficient_(coefficient), result_(0.0)
{
    GetInputPin<0>().Initialize(this, "float");
    GetOutputPin<0>().Initialize(this, "float");

	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

MultiplyFloatFilter::~MultiplyFloatFilter()
{
	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

void MultiplyFloatFilter::Process()
{
    const uint8_t* inputData = GetInputPin<0>().GetData();
	uint32_t inputSize = GetInputPin<0>().GetSize();

	if (inputData == nullptr || inputSize != sizeof(float))
	{
		GetOutputPin<0>().SetData(nullptr);
		GetOutputPin<0>().SetSize(0);

		return;
	}

	result_ = *reinterpret_cast<const float*>(inputData) * coefficient_;

    GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(&result_));
	GetOutputPin<0>().SetSize(sizeof(float));
}
