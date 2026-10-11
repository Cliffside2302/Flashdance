#include <Renderer\\Public\\RenderFactory.h>
#include ".\\D3D12Renderer.h"

std::unique_ptr<IRenderer> RendererFactory::Create()
{
    std::unique_ptr<IRenderer> p = std::make_unique<D3D12Renderer>();
    return p;
}
