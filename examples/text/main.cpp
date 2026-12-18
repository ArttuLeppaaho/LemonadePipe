#include "components/TextFileSource.h"
#include "components/CapitalizeTextFilter.h"
#include "components/ConcatenateTextFilter.h"
#include "components/FloatToTextFilter.h"
#include "components/TextToFloatFilter.h"
#include "components/MultiplyFloatFilter.h"
#include "components/PrintTextSink.h"

#include "lemonadepipe/Pipeline.h"
#include "lemonadepipe/scaffolding/ParallelSource.h"
#include "lemonadepipe/scaffolding/ParallelFilter.h"

#include <iostream>

int main(int argc, char* argv[])
{
    std::string executableFolderPath = std::string(argv[0]);

    while (executableFolderPath.size() > 0
        && executableFolderPath[executableFolderPath.size() - 1] != '/'
        && executableFolderPath[executableFolderPath.size() - 1] != '\\')
    {
        executableFolderPath.pop_back();
    }

    // ------------------------------------------------------------------------
    // Example 1: simple pipeline that reads from a file
    // ------------------------------------------------------------------------

    std::cout << "---------" << std::endl;
    std::cout << "Example 1" << std::endl;
    std::cout << "---------" << std::endl;

    // Construct pipeline
    TextFileSource* fileSource = new TextFileSource(executableFolderPath + "input.txt");

    Pipeline* pipeline1 = new Pipeline(
        fileSource,
        new CapitalizeTextFilter(),
        new PrintTextSink()
    );

    // Run pipeline
    while (!fileSource->EndOfFile())
    {
        pipeline1->Run();
    }

    // Destroy pipeline
    delete pipeline1;
    // Don't delete fileSource, the pipeline deletes it as it deletes its components

    // ------------------------------------------------------------------------
    // Example 2: branching pipeline with multiple data formats
    // ------------------------------------------------------------------------

    std::cout << "---------" << std::endl;
    std::cout << "Example 2" << std::endl;
    std::cout << "---------" << std::endl;

    // Construct pipeline
    TextFileSource* productsFileSource = new TextFileSource(executableFolderPath + "products.txt");
    TextFileSource* pricesFileSource = new TextFileSource(executableFolderPath + "prices.txt");

    Pipeline* pipeline2 = new Pipeline(
        new ParallelSource(
            productsFileSource,
            pricesFileSource
        ),
        new SequentialFilter(
            new ParallelFilter(
                new CapitalizeTextFilter(),
                new SequentialFilter(
                    new TextToFloatFilter(),
                    new MultiplyFloatFilter(0.5f),
                    new FloatToTextFilter())
            ),
            new ConcatenateTextFilter<2>()
        ),
        new PrintTextSink()
    );

    // Run pipeline
    while (!productsFileSource->EndOfFile() && !pricesFileSource->EndOfFile())
    {
        pipeline2->Run();
    }

    // Destroy pipeline
    delete pipeline2;
    // Don't delete the fileSources, the pipeline deletes them as it deletes its components

    // ------------------------------------------------------------------------
    // Example 3: broken pipeline with incompatible formats
    // ------------------------------------------------------------------------

    std::cout << "---------" << std::endl;
    std::cout << "Example 3" << std::endl;
    std::cout << "---------" << std::endl;

    std::cout << "This pipeline should fail to construct at runtime because of incompatible formats between the components." << std::endl;
    std::cout << "Attempting to construct pipeline..." << std::endl;

    try
    {
        Pipeline* pipeline3 = new Pipeline(
            new TextFileSource(executableFolderPath + "prices.txt"),
            new MultiplyFloatFilter(2.0f),
            new PrintTextSink()
        );
    }
    catch (std::logic_error exception)
    {
        std::cout << "Failed to construct pipeline: " << exception.what() << std::endl;
    }

    return EXIT_SUCCESS;
}
