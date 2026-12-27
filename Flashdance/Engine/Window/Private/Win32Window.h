#pragma once


#include <Window\\Public\\IWindow.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <Core\\Private\\Logger.h>


LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);



class Win32Window : public IWindow
{
	//Declare as friend so WindowPRoc can acecss private members
	friend LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
	public:
	void Initialize(const EngineCreateParams& params) override;
	bool ShouldDestroy() const override  { return false; };
	void Show() override;
	
	NativeWindowHandle GetNativeWindowHandle() const;

	virtual void OnResize(int newHeight, int newWidth);
	virtual void OnMinimized() {};
	virtual void OnMaximized() {};

	virtual void SetInputSink(IInputSink* sink) { this->inputSink = sink; };
	virtual void SetWindowListener(IWindowListener* ptr) { this->listener = ptr; };
	virtual void SetTitle(const std::wstring& txt);

	private:
	void EnableRawInput();
	void DisableRawInput();

	// Views the InputAdapter as an InputSink
	IInputSink* inputSink = nullptr;
	//Sets Engine as listener with IWindowListener functions implemented in Engine
	IWindowListener* listener = nullptr;
	HWND handle;
};

