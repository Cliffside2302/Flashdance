#include <PlatformWin32\\Public\\WindowFactory.h>
#include "Win32Window.h"

std::unique_ptr<IWindow> WindowFactory::Create()
{
	return std::make_unique<Win32Window>();
}
