#pragma once
#include "Wnd.h"
#include "PetManager.h"

class Character
{
public:
	Character(Wnd * wnd) :wnd(wnd) {}
	virtual ~Character() {};
	virtual void Logic() = 0;
	virtual void Draw() = 0;
    virtual void OnPetChanged() {}
protected:
	Wnd * wnd;
};

class PetPlayer : public Character
{
public:
    PetPlayer(Wnd* wnd);
    ~PetPlayer() override;
    
    void Logic() override;
    void Draw() override;
    void OnPetChanged() override;
    
    void SetElapsedMs(int elapsedMs) { m_elapsedMs = elapsedMs; }

private:
    int m_elapsedMs;
    Gdiplus::Bitmap* m_pLastBitmap;
};
