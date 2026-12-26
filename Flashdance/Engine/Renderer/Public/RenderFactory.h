#pragma once

#include <Renderer\\Public\\IGraphicsBackend.h>
#include <memory>

namespace GraphicsFactory
{
std::unique_ptr<IGraphicsBackend> Create();
}

