#pragma once


#include <App\\Public\\CreateParams.h>

class IWindow
{
	public:
	virtual ~IWindow() = default;

	virtual void Initialize(const CreateParams& params) = 0;
	virtual void Show() = 0;
	virtual bool ShouldDestroy() const = 0;

	virtual NativeWindowHandle GetNativeWindowHandle() const = 0;

	virtual void HandleRawInput(WPARAM wParam, LPARAM lParam) const = 0;


};