#pragma once

#include <IWindow.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>


LRESULT CALLBACK WindowPrc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);



class MainWindow : public IWindow
{
	public:
	HWND Initialize(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow);



	

};


