#pragma once

#include <App\\Public\\IWindow.h>
#include <memory>

namespace WindowFactory
{
std::unique_ptr<IWindow> Create();
}