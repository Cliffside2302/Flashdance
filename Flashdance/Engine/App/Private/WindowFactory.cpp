#include <App\\Private\\WindowFactory.h>
#include <PlatformWin32\\Private\\Win32Window.h>

std::unique_ptr<IWindow> WindowFactory::Create()
{
	return std::make_unique<Win32Window>();
}
