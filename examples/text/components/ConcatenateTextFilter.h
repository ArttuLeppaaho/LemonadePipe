#pragma once

#include "lemonadepipe/PipelineFilter.h"
#include "lemonadepipe/TemplateUtility.h"

#include <string>

template <uint8_t NInputs>
class ConcatenateTextFilter : public PipelineFilter<NInputs, 1>
{
	// Template implementation must be in the header file

public:
    ConcatenateTextFilter()
	{
		LemonadePipe::TemplateUtility::For<NInputs>([&, this]<uint8_t i>()
		{
			this->template GetInputPin<i>().Initialize(this, "text");
		});

		this->template GetOutputPin<0>().Initialize(this, "text");

		this->template GetOutputPin<0>().SetData(nullptr);
		this->template GetOutputPin<0>().SetSize(0);
	}

	~ConcatenateTextFilter()
	{
		this->template GetOutputPin<0>().SetData(nullptr);
		this->template GetOutputPin<0>().SetSize(0);
	}

	virtual void Process() override
	{
		bool missingInput = false;
		concatenatedText_ = "";

		LemonadePipe::TemplateUtility::For<NInputs>([&, this]<uint8_t i>()
		{
			const uint8_t* inputData = this->template GetInputPin<i>().GetData();
			uint32_t inputSize = this->template GetInputPin<i>().GetSize();

			if (!inputData)
			{
				missingInput = true;

				return;
			}

			if (concatenatedText_.size() != 0)
			{
				concatenatedText_ += " ";
			}

			concatenatedText_ += std::string(reinterpret_cast<const char*>(inputData), inputSize);
		});

		if (missingInput)
		{
			this->template GetOutputPin<0>().SetData(nullptr);
			this->template GetOutputPin<0>().SetSize(0);
		}
		else
		{
			this->template GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(concatenatedText_.data()));
			this->template GetOutputPin<0>().SetSize(concatenatedText_.size());
		}
	}

private:
    std::string concatenatedText_;
};
