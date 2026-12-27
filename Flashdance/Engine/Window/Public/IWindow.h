#pragma once


#include <App\\Public\\CreateParams.h>
#include <Window\\Public\\IWindowListener.h>
#include <Input\\Public\\IInputSink.h>
#include <string>


class IWindow
{
	public:
	virtual ~IWindow() = default;

	virtual void Initialize(const EngineCreateParams& params) = 0;
	virtual void Show() = 0;
	virtual bool ShouldDestroy() const = 0;
	virtual void OnResize(int newHeight, int newWidth) = 0;
	virtual void OnMinimized() = 0;
	virtual void OnMaximized() = 0;
	virtual void SetTitle(const std::wstring& txt) = 0;

	virtual NativeWindowHandle GetNativeWindowHandle() const = 0;

	virtual void SetInputSink(IInputSink* sink) = 0;
	virtual void SetWindowListener(IWindowListener* listener) = 0;
};