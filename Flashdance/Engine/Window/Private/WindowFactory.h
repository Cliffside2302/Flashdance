#pragma once

#include <Window\\Public\\IWindow.h>
#include <memory>

namespace WindowFactory
{
std::unique_ptr<IWindow> Create();
}