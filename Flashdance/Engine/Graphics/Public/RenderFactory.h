#pragma once

#include <Graphics\\Public\\IGraphicsBackend.h>
#include <memory>

namespace GraphicsFactory
{
std::unique_ptr<IGraphicsBackend> Create();
}

