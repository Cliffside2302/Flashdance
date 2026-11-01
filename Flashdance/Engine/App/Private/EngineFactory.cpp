#include <App\\Public\\EngineFactory.h>
#include "Engine.h"


std::unique_ptr<IEngine> EngineFactory::Create()
{
    std::unique_ptr<IEngine> p = std::make_unique<Flashdance>();
    return p;
}