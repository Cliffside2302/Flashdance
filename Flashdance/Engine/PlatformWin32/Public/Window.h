#pragma once

#include <windows.h>

LRESULT CALLBACK WindowPrc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);


class MainWindow
{
	public:
	HWND Initialize(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow);

};


