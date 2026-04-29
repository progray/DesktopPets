#pragma once
#include "Wnd.h"
#include "Character.h"
#include <vector>
#include <string>

class RightMenu
{
public:
	RightMenu(Wnd * wnd, Character* character);
	~RightMenu();

private:
	HMENU m_hMainMenu;
    HMENU m_hPetMenu;
	Wnd* m_wnd;
    Character* m_character;
    std::vector<std::wstring> m_petNames;
    
    void BuildPetMenu();
    void OnPetSelected(int index);
};
