#pragma once

#include <thread>
#include <atomic>

class Pipeline;

// Runs a pipeline on a background thread until destroyed
class AsyncPipelineRunner
{
public:
	AsyncPipelineRunner(Pipeline* pipeline);
	~AsyncPipelineRunner();

protected:
	std::atomic<bool> wantsStop_;
	std::thread thread_;

	void RunPipeline(Pipeline* pipeline);
};
