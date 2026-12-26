#pragma once


#include <Window\\Public\\IWindow.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <Core\\Private\\Logger.h>


LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);



class Win32Window : public IWindow
{
	public:
	void Initialize(const EngineCreateParams& params) override;

	void Show() override;
	bool ShouldDestroy() const override  { return false; };
	
	NativeWindowHandle GetNativeWindowHandle() const;

	virtual void OnResize(int newHeight, int newWidth);
	virtual void OnMinimized() {};
	virtual void OnMaximized() {};

	virtual void SetInputSink(IInputSink* sink) { this->inputSink = sink; };
	virtual void SetTitle(const std::wstring& txt);

	private:
	void EnableRawInput();
	void DisableRawInput();

	// Views the InputAdapter as an InputSink
	IInputSink* inputSink = nullptr;
	HWND handle;
};

