#pragma once


#include <PlatformWin32\\Public\\IWindow.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <Core\\Public\\Logger.h>


LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);



class Win32Window : public IWindow
{
	public:
	void Initialize(const CreateParams& params) override;

	void Show() override;
	bool ShouldDestroy() const override  { return true; };
	
	NativeWindowHandle GetNativeWindowHandle() const;

	private:
	void EnableRawInput();
	void DisableRawInput();

	HWND handle;
};

void HandleRawKeyboard();
void HandleRawMouse();
void HandleRawHID();
