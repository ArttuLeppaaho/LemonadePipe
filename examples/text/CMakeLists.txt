project(LemonadePipe_examples_text)

add_executable(text)

target_sources(text PRIVATE
    main.cpp
    components/TextFileSource.cpp
	components/CapitalizeTextFilter.cpp
	components/TextToFloatFilter.cpp
	components/FloatToTextFilter.cpp
	components/MultiplyFloatFilter.cpp
    components/PrintTextSink.cpp
	
	components/TextFileSource.h
    components/ConcatenateTextFilter.h
	components/CapitalizeTextFilter.h
	components/TextToFloatFilter.h
	components/FloatToTextFilter.h
	components/MultiplyFloatFilter.h
    components/PrintTextSink.h)

target_link_libraries(text PRIVATE LemonadePipe)

add_custom_command(
    TARGET text POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_SOURCE_DIR}/examples/text/inputs/input.txt
			${CMAKE_SOURCE_DIR}/examples/text/inputs/products.txt
			${CMAKE_SOURCE_DIR}/examples/text/inputs/prices.txt
            $<TARGET_FILE_DIR:text>/)
