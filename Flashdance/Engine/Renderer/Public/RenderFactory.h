#pragma once

#include <Renderer\\Public\\IRenderer.h>
#include <memory>

namespace RendererFactory
{
std::unique_ptr<IRenderer> Create();
}

