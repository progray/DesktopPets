#pragma once
#include "header.h"
#include <functional>
#include <map>

class Wnd
{
public:
	Wnd(HINSTANCE hInstance, int width, int height);
	~Wnd();

	const HWND & GetHWND() const;
	const HINSTANCE & GetHInstance() const;
	static std::map<UINT, std::function<bool(HWND, WPARAM, LPARAM)>> WndProcs;
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	void RegisterWndProc(UINT message,const std::function<bool(HWND, WPARAM, LPARAM)> & wndProc);
	void peekMessage();
    
    void UpdateWindowSize(int width, int height);
    void DrawLayeredBitmap(Gdiplus::Bitmap* pBitmap);

private:
	HINSTANCE m_hInstance;
	TCHAR m_szTitle[20];
	TCHAR m_szWindowClass[20];
	HWND m_hWnd;

	int m_height;
	int m_width;
    
    HDC m_hdcMem;
    HBITMAP m_hBitmap;
    HBITMAP m_hOldBitmap;
};

