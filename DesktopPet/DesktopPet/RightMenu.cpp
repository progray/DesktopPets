#include "RightMenu.h"
#include "resource.h"
#include "logger.h"
#include "PetManager.h"

#define ID_PET_MENU_BASE 50000

RightMenu::RightMenu(Wnd * wnd, Character* character) : 
    m_wnd(wnd), 
    m_character(character),
    m_hMainMenu(nullptr),
    m_hPetMenu(nullptr)
{
    m_petNames = PetManager::Instance().GetPetNames();
    
    m_hMainMenu = CreatePopupMenu();
    
    m_hPetMenu = CreatePopupMenu();
    BuildPetMenu();
    
    AppendMenuW(m_hMainMenu, MF_POPUP | MF_STRING, (UINT_PTR)m_hPetMenu, L"Select Pet");
    AppendMenuW(m_hMainMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m_hMainMenu, MF_STRING, ID_SETTING, L"Settings");
    AppendMenuW(m_hMainMenu, MF_STRING, ID_ABOUT, L"About");
    AppendMenuW(m_hMainMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m_hMainMenu, MF_STRING, ID_QUIT, L"Quit");

	wnd->RegisterWndProc(WM_CONTEXTMENU, [&](auto hwnd, auto wparam, auto lparam) {
		TrackPopupMenu(m_hMainMenu,
			TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
			LOWORD(lparam),
			HIWORD(lparam),
			0,
			(HWND)wparam,
			NULL
		);
		return true;
	});
	
	wnd->RegisterWndProc(WM_COMMAND, [this](auto hwnd, auto wparam, auto lparam) {
        UINT cmd = LOWORD(wparam);
        
        if (cmd >= ID_PET_MENU_BASE && cmd < ID_PET_MENU_BASE + (UINT)m_petNames.size())
        {
            OnPetSelected(cmd - ID_PET_MENU_BASE);
            return true;
        }
        
		switch (cmd)
		{
		case ID_ABOUT:
			DialogBox((HINSTANCE)GetWindowLongW(hwnd,GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_ABOUTBOX),hwnd, [](auto hDlg, auto message, auto wparam, auto lparam) {
				switch (message)
				{
				case WM_INITDIALOG:
					break;
				case WM_COMMAND:
					switch (wparam)
					{
					case IDOK:
						EndDialog(hDlg,0);
						break;
					}
					break;
				case WM_CLOSE:
					EndDialog(hDlg, 0);
					break;
				default:
					return INT_PTR(false);
				}
				return INT_PTR(true);
			});
			break;
		case ID_SETTING:
			Logger::Log(L"Settings",hwnd);
			break;
		case ID_QUIT:
			SendMessage(hwnd,WM_CLOSE,NULL,NULL);
			break;
		default:
			return false;
			break;
		}
		return true;
	});
}

void RightMenu::BuildPetMenu()
{
    std::wstring currentPet = PetManager::Instance().GetCurrentPetName();
    
    for (UINT i = 0; i < m_petNames.size(); i++)
    {
        UINT flags = MF_STRING;
        if (m_petNames[i] == currentPet)
        {
            flags |= MF_CHECKED;
        }
        AppendMenuW(m_hPetMenu, flags, ID_PET_MENU_BASE + i, m_petNames[i].c_str());
    }
}

void RightMenu::OnPetSelected(int index)
{
    if (index < 0 || index >= (int)m_petNames.size())
    {
        return;
    }
    
    if (PetManager::Instance().SelectPetByIndex((size_t)index))
    {
        if (m_character)
        {
            m_character->OnPetChanged();
        }
        
        for (UINT i = 0; i < m_petNames.size(); i++)
        {
            CheckMenuItem(m_hPetMenu, ID_PET_MENU_BASE + i, 
                (i == (UINT)index) ? MF_CHECKED : MF_UNCHECKED);
        }
    }
}

RightMenu::~RightMenu()
{
    if (m_hMainMenu)
    {
        DestroyMenu(m_hMainMenu);
    }
}
