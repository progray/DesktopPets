#include "DesktopPet.h"

DesktopPet::DesktopPet(HINSTANCE hInstance) :
	bCloseApp(false),
	wnd(hInstance, 100, 100),
	character(&wnd),
    m_gdiplusToken(0),
    rightMenu(nullptr)
{
}

DesktopPet::~DesktopPet()
{
	delete rightMenu;
    PetManager::Instance().Shutdown();
    if (m_gdiplusToken != 0)
    {
        GdiplusShutdown(m_gdiplusToken);
    }
}

int DesktopPet::Run()
{
	if (!Init()) {
		return 0;
	}
	Loop();
	return 0;
}

bool DesktopPet::Init()
{
    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

    std::wstring petsDir = L"e:\\WorkSpace\\Projects\\Meetchances\\SoloCoder\\0426\\datas\\8748\\DesktopPets\\DesktopPet\\DesktopPet\\pets";
    if (!PetManager::Instance().Initialize(petsDir))
    {
        Logger::Log(L"无法加载宠物素材，请检查目录是否存在");
        return false;
    }

	auto flag = CreateMutex(NULL, TRUE, L"DesktopPet");
	auto err = GetLastError();
	if (err == ERROR_ALREADY_EXISTS)
	{
		Logger::Log(TEXT("已存在一个实例"));
		return false;
	}
	if (flag)
	{
		ReleaseMutex(flag);
	}

	wnd.RegisterWndProc(WM_DESTROY, [this](auto hwnd, auto, auto) {
		bCloseApp = true;
		return true;
	});

	wnd.RegisterWndProc(WM_PAINT, [this](auto hwnd, auto, auto) {
		character.Draw();
		return true;
	});

	wnd.RegisterWndProc(WM_LBUTTONDOWN, [](auto hwnd, auto, auto) {
		SendMessage(hwnd, WM_SYSCOMMAND, SC_MOVE | HTCAPTION, 0);
		return true;
	});

    rightMenu = new RightMenu(&wnd, &character);
    
    PetAnimation* pAnimation = PetManager::Instance().GetCurrentPet();
    if (pAnimation && pAnimation->GetFrameCount() > 0)
    {
        character.OnPetChanged();
    }

	return true;
}

void DesktopPet::Loop()
{
	clock_t previous = clock();
	clock_t lag = 0;
	clock_t delay = 33;
	while (!bCloseApp)
	{
		wnd.peekMessage();
		clock_t current = clock();
		clock_t elapsed = current - previous;
		previous = current;
		lag += elapsed;
        
        character.SetElapsedMs((int)delay);
        
		while (lag >= delay) {
			character.Logic();
			lag -= delay;
		}
		character.Draw();
		Sleep(1);
	}
}
