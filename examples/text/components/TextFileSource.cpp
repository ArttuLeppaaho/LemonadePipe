#include "TextFileSource.h"

#include <cstring>

TextFileSource::TextFileSource(const std::string& filePath) : textBuffer_(nullptr)
{
    ifstream_.open(filePath);
    textBuffer_ = new char[TEXT_BUFFER_SIZE];

    GetOutputPin<0>().Initialize(this, "text");

	GetOutputPin<0>().SetData(nullptr);
	GetOutputPin<0>().SetSize(0);
}

TextFileSource::~TextFileSource()
{
    ifstream_.close();

    delete[] textBuffer_;
    textBuffer_ = nullptr;

    GetOutputPin<0>().SetData(nullptr);
    GetOutputPin<0>().SetSize(0);
}

void TextFileSource::Process()
{
    if (EndOfFile())
    {
        GetOutputPin<0>().SetData(nullptr);
	    GetOutputPin<0>().SetSize(0);

        return;
    }

    ifstream_.getline(textBuffer_, TEXT_BUFFER_SIZE);

    if (ifstream_.fail() && !ifstream_.eof())
    {
        ifstream_.clear();
    }

    GetOutputPin<0>().SetData(reinterpret_cast<const uint8_t*>(textBuffer_));
	GetOutputPin<0>().SetSize(strlen(textBuffer_));
}

bool TextFileSource::EndOfFile() const
{
    return !ifstream_.is_open() || ifstream_.eof();
}
