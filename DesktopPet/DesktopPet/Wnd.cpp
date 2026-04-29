#include "Wnd.h"
#include "Resource.h"

using namespace Gdiplus;

std::map<UINT, std::function<bool(HWND, WPARAM, LPARAM)>> Wnd::WndProcs;

Wnd::Wnd(HINSTANCE hInstance, int width, int height) : 
	m_hInstance(hInstance),
	m_width(width),
	m_height(height),
    m_hdcMem(nullptr),
    m_hBitmap(nullptr),
    m_hOldBitmap(nullptr)
{
	LoadStringW(hInstance, IDS_APP_TITLE, m_szTitle, 20);
	LoadStringW(hInstance, IDC_DESKTOPPET, m_szWindowClass, 20);
	
	WNDCLASSEX wcex;
	wcex.lpfnWndProc = Wnd::WndProc;
	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = m_hInstance;
	wcex.hIcon = LoadIcon(m_hInstance, MAKEINTRESOURCE(IDI_DESKTOPPET));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDI_DESKTOPPET);
	wcex.lpszClassName = m_szTitle;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
	RegisterClassEx(&wcex);

	m_hWnd = CreateWindowEx(WS_EX_APPWINDOW | WS_EX_LAYERED, m_szTitle, m_szWindowClass, WS_POPUP,
		GetSystemMetrics(SM_CXSCREEN) / 2 - m_width / 2, GetSystemMetrics(SM_CYSCREEN) / 2 - m_height / 2,
		m_width, m_height, NULL, NULL, m_hInstance, 0);

	if (!m_hWnd)
	{
		return ;
	}

	LONG style = ::GetWindowLong(m_hWnd, GWL_STYLE);
	style = style & ~WS_CAPTION &~WS_SYSMENU &~WS_SIZEBOX | SWP_NOSIZE;
	SetWindowLong(m_hWnd, GWL_STYLE, style);

	SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

	ShowWindow(m_hWnd, SW_SHOWNORMAL);
	UpdateWindow(m_hWnd);
}

Wnd::~Wnd()
{
    if (m_hdcMem)
    {
        if (m_hOldBitmap)
        {
            SelectObject(m_hdcMem, m_hOldBitmap);
        }
        DeleteDC(m_hdcMem);
    }
    if (m_hBitmap)
    {
        DeleteObject(m_hBitmap);
    }
}

const HWND & Wnd::GetHWND() const
{
	return m_hWnd;
}

const HINSTANCE & Wnd::GetHInstance() const
{
	return m_hInstance;
}

LRESULT Wnd::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (WndProcs.find(message) != WndProcs.end()&& WndProcs.at(message)(hWnd, wParam, lParam))
	{
		return 0;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}

void Wnd::RegisterWndProc(UINT message,const std::function<bool(HWND, WPARAM, LPARAM)>& wndProc)
{
	if (WndProcs.find(message) == WndProcs.end()) {
		WndProcs[message] = wndProc;
	}
	else {
		auto previous = std::move(WndProcs[message]);
		WndProcs[message] = [previous,wndProc](auto a, auto b, auto c){return previous(a, b, c)&&wndProc(a, b, c); };
	}
}

void Wnd::peekMessage()
{
	static MSG msg;
	while(PeekMessage(&msg, m_hWnd, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

void Wnd::UpdateWindowSize(int width, int height)
{
    if (width == m_width && height == m_height)
    {
        return;
    }
    
    m_width = width;
    m_height = height;
    
    RECT rect;
    GetWindowRect(m_hWnd, &rect);
    int x = rect.left;
    int y = rect.top;
    
    SetWindowPos(m_hWnd, NULL, x, y, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
}

void Wnd::DrawLayeredBitmap(Bitmap* pBitmap)
{
    if (!pBitmap || !m_hWnd)
    {
        return;
    }
    
    int width = pBitmap->GetWidth();
    int height = pBitmap->GetHeight();
    
    if (width <= 0 || height <= 0)
    {
        return;
    }
    
    UpdateWindowSize(width, height);
    
    HDC hdcScreen = GetDC(m_hWnd);
    if (!hdcScreen)
    {
        return;
    }
    
    if (!m_hdcMem)
    {
        m_hdcMem = CreateCompatibleDC(hdcScreen);
    }
    
    if (m_hBitmap)
    {
        SelectObject(m_hdcMem, m_hOldBitmap);
        DeleteObject(m_hBitmap);
        m_hBitmap = nullptr;
    }
    
    BITMAPINFOHEADER bi = {0};
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = width;
    bi.biHeight = -height;
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;
    
    void* pBits = nullptr;
    m_hBitmap = CreateDIBSection(hdcScreen, (BITMAPINFO*)&bi, DIB_RGB_COLORS, &pBits, nullptr, 0);
    if (!m_hBitmap)
    {
        ReleaseDC(m_hWnd, hdcScreen);
        return;
    }
    
    m_hOldBitmap = (HBITMAP)SelectObject(m_hdcMem, m_hBitmap);
    
    Graphics graphics(m_hdcMem);
    graphics.DrawImage(pBitmap, 0, 0, width, height);
    
    POINT ptDst = {0, 0};
    RECT rect;
    GetWindowRect(m_hWnd, &rect);
    ptDst.x = rect.left;
    ptDst.y = rect.top;
    
    SIZE sizeWnd = {width, height};
    POINT ptSrc = {0, 0};
    BLENDFUNCTION blend = {0};
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;
    
    UpdateLayeredWindow(m_hWnd, hdcScreen, &ptDst, &sizeWnd, m_hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
    
    ReleaseDC(m_hWnd, hdcScreen);
}
