#pragma once


struct Win32Params
{
	void* hInstance;
	void* prevInstance;
	void* pCmdLine;
	int nCmdShow;
};

struct LinuxParams
{

};

struct CreateParams
{
	void* pEngine;
	union
	{
		Win32Params win32;
		LinuxParams linux;
	} platform;
};

struct NativeWindowHandle
{
	void* value = nullptr;
};

class IWindow
{
	public:
	virtual ~IWindow() = default;

	virtual void Initialize(const CreateParams& params) = 0;
	virtual void Show() = 0;
	virtual bool ShouldDestroy() const = 0;

	virtual NativeWindowHandle GetNativeWindowHandle() const = 0;


};