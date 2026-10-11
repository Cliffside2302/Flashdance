#pragma once

#include <PlatformWin32\\Public\\IWindow.h>
#include <memory>

namespace WindowFactory
{
std::unique_ptr<IWindow> Create();
}