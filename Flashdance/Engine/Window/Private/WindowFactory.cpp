#include <Window\\Private\\WindowFactory.h>
#include <Window\\Private\\Win32Window.h>

std::unique_ptr<IWindow> WindowFactory::Create()
{
	return std::make_unique<Win32Window>();
}
