cmake_minimum_required(VERSION 3.25)

project(LemonadePipe
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(${PROJECT_NAME} STATIC)

target_sources(${PROJECT_NAME} PRIVATE
	src/Pipeline.cpp
	src/ProxyBase.cpp
	src/AsyncPipelineRunner.cpp
	
	src/components/NullSource.cpp
	src/components/NullSink.cpp
	)

source_group(src/components src/components/.*)
source_group(src src/.*)
source_group(include include/.*)

target_sources(${PROJECT_NAME} PRIVATE
	include/lemonadepipe/IPipelineComponent.h
	include/lemonadepipe/InputPin.h
	include/lemonadepipe/OutputPin.h
	include/lemonadepipe/PipelineSource.h
	include/lemonadepipe/PipelineSink.h
	include/lemonadepipe/PipelineFilter.h
	include/lemonadepipe/ProxyBase.h
	include/lemonadepipe/ProxySourceBase.h
	include/lemonadepipe/ProxySinkBase.h
	include/lemonadepipe/ProxyFilterBase.h
	include/lemonadepipe/Pipeline.h
	include/lemonadepipe/AsyncPipelineRunner.h
	include/lemonadepipe/TemplateUtility.h
	
	include/lemonadepipe/scaffolding/ParallelSource.h
	include/lemonadepipe/scaffolding/ParallelSink.h
	include/lemonadepipe/scaffolding/ParallelFilter.h
	include/lemonadepipe/scaffolding/SequentialSource.h
	include/lemonadepipe/scaffolding/SequentialSink.h
	include/lemonadepipe/scaffolding/SequentialFilter.h
	include/lemonadepipe/scaffolding/PassthroughFilter.h
	include/lemonadepipe/scaffolding/SidechainSource.h
	include/lemonadepipe/scaffolding/SpliceFilter.h
	include/lemonadepipe/scaffolding/DuplicatorFilter.h
	
	include/lemonadepipe/components/NullSource.h
	include/lemonadepipe/components/NullSink.h
	)
	
target_include_directories(${PROJECT_NAME}
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
	)

add_subdirectory(examples/text)
