#pragma once

#include "Wnd.h"
#include "Character.h"
#include "RightMenu.h"
#include "PetManager.h"
#include "logger.h"
#include <time.h>

class DesktopPet
{
public:
	DesktopPet(HINSTANCE hInstance);
	~DesktopPet();
	int Run();

private:
	bool Init();
	void Loop();
	
	Wnd wnd;
	PetPlayer character;
	RightMenu* rightMenu;

	bool bCloseApp;
    
    ULONG_PTR m_gdiplusToken;
};
