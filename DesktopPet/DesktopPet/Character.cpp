#include "Character.h"

using namespace Gdiplus;

PetPlayer::PetPlayer(Wnd* wnd) : 
    Character(wnd), 
    m_elapsedMs(33),
    m_pLastBitmap(nullptr)
{
}

PetPlayer::~PetPlayer()
{
}

void PetPlayer::OnPetChanged()
{
    PetAnimation* pAnimation = PetManager::Instance().GetCurrentPet();
    if (pAnimation)
    {
        pAnimation->Reset();
    }
    m_pLastBitmap = nullptr;
}

void PetPlayer::Logic()
{
    PetAnimation* pAnimation = PetManager::Instance().GetCurrentPet();
    if (pAnimation)
    {
        pAnimation->Update(m_elapsedMs);
    }
}

void PetPlayer::Draw()
{
    PetAnimation* pAnimation = PetManager::Instance().GetCurrentPet();
    if (!pAnimation)
    {
        return;
    }
    
    Bitmap* pBitmap = pAnimation->GetCurrentBitmap();
    if (!pBitmap)
    {
        return;
    }
    
    if (pBitmap != m_pLastBitmap)
    {
        wnd->DrawLayeredBitmap(pBitmap);
        m_pLastBitmap = pBitmap;
    }
}
