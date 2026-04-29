#include "PetAnimation.h"
#include <shlwapi.h>
#include <algorithm>
#pragma comment(lib, "shlwapi.lib")

using namespace Gdiplus;

PetFrame::PetFrame() : 
    m_pBitmap(nullptr), 
    m_width(0), 
    m_height(0), 
    m_delay(125)
{
}

PetFrame::~PetFrame()
{
    if (m_pBitmap)
    {
        delete m_pBitmap;
        m_pBitmap = nullptr;
    }
}

bool PetFrame::Load(const std::wstring& filePath)
{
    if (m_pBitmap)
    {
        delete m_pBitmap;
        m_pBitmap = nullptr;
    }

    m_pBitmap = new Bitmap(filePath.c_str());
    if (m_pBitmap->GetLastStatus() != Ok)
    {
        delete m_pBitmap;
        m_pBitmap = nullptr;
        return false;
    }

    m_width = m_pBitmap->GetWidth();
    m_height = m_pBitmap->GetHeight();
    return true;
}

PetAnimation::PetAnimation() : 
    m_currentFrame(0), 
    m_elapsedTime(0)
{
}

PetAnimation::~PetAnimation()
{
    Unload();
}

void PetAnimation::Unload()
{
    for (auto frame : m_frames)
    {
        delete frame;
    }
    m_frames.clear();
    m_currentFrame = 0;
    m_elapsedTime = 0;
}

int PetAnimation::ParseDelayFromFilename(const std::wstring& filename)
{
    size_t lastUnderscore = filename.rfind(L'_');
    size_t dotPos = filename.rfind(L'.');
    
    if (lastUnderscore != std::wstring::npos && dotPos != std::wstring::npos && lastUnderscore < dotPos)
    {
        std::wstring delayStr = filename.substr(lastUnderscore + 1, dotPos - lastUnderscore - 1);
        try
        {
            return std::stoi(delayStr);
        }
        catch (...)
        {
        }
    }
    return 125;
}

bool PetAnimation::CompareFrameNames(const std::wstring& a, const std::wstring& b)
{
    return StrCmpLogicalW(a.c_str(), b.c_str()) < 0;
}

bool PetAnimation::LoadFromDirectory(const std::wstring& dirPath)
{
    Unload();

    std::wstring searchPath = dirPath + L"\\*.*";
    WIN32_FIND_DATAW findData;
    HANDLE hFind = FindFirstFileW(searchPath.c_str(), &findData);
    
    if (hFind == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    std::vector<std::wstring> imageFiles;

    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            std::wstring fileName = findData.cFileName;
            std::wstring ext;
            size_t dotPos = fileName.rfind(L'.');
            if (dotPos != std::wstring::npos)
            {
                ext = fileName.substr(dotPos);
                for (auto& c : ext) c = towlower(c);
            }
            
            if (ext == L".png" || ext == L".bmp" || ext == L".jpg" || ext == L".jpeg" || ext == L".gif" || ext == L".tiff")
            {
                imageFiles.push_back(fileName);
            }
        }
    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);

    std::sort(imageFiles.begin(), imageFiles.end(), CompareFrameNames);

    for (const auto& fileName : imageFiles)
    {
        std::wstring fullPath = dirPath + L"\\" + fileName;
        PetFrame* pFrame = new PetFrame();
        
        if (pFrame->Load(fullPath))
        {
            int delay = ParseDelayFromFilename(fileName);
            pFrame->SetDelay(delay);
            m_frames.push_back(pFrame);
        }
        else
        {
            delete pFrame;
        }
    }

    return !m_frames.empty();
}

void PetAnimation::Update(int elapsedMs)
{
    if (m_frames.empty()) return;

    m_elapsedTime += elapsedMs;
    
    while (m_elapsedTime >= m_frames[m_currentFrame]->GetDelay())
    {
        m_elapsedTime -= m_frames[m_currentFrame]->GetDelay();
        m_currentFrame = (m_currentFrame + 1) % (int)m_frames.size();
    }
}

void PetAnimation::Reset()
{
    m_currentFrame = 0;
    m_elapsedTime = 0;
}

Bitmap* PetAnimation::GetCurrentBitmap() const
{
    if (m_frames.empty() || m_currentFrame >= (int)m_frames.size())
    {
        return nullptr;
    }
    return m_frames[m_currentFrame]->GetBitmap();
}

int PetAnimation::GetCurrentWidth() const
{
    Bitmap* pBmp = GetCurrentBitmap();
    return pBmp ? pBmp->GetWidth() : 0;
}

int PetAnimation::GetCurrentHeight() const
{
    Bitmap* pBmp = GetCurrentBitmap();
    return pBmp ? pBmp->GetHeight() : 0;
}
