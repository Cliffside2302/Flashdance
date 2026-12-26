#include <Renderer\\Public\\RenderFactory.h>
#include ".\\D3D12Backend.h"


//TODO: Make this a template so i can create different renderers for testing 
std::unique_ptr<IGraphicsBackend> GraphicsFactory::Create()
{
    std::unique_ptr<IGraphicsBackend> p = std::make_unique<D3D12Backend>();
    return p;
}
