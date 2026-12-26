#pragma once


#include <App\\Public\\IEngine.h>
#include <memory>

namespace EngineFactory
{
	std::unique_ptr<IEngine> Create();
}
