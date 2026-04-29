#pragma once
#include "header.h"
#include <vector>
#include <string>

class PetFrame
{
public:
    PetFrame();
    ~PetFrame();
    bool Load(const std::wstring& filePath);
    Gdiplus::Bitmap* GetBitmap() const { return m_pBitmap; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    int GetDelay() const { return m_delay; }
    void SetDelay(int delay) { m_delay = delay; }

private:
    Gdiplus::Bitmap* m_pBitmap;
    int m_width;
    int m_height;
    int m_delay;
};

class PetAnimation
{
public:
    PetAnimation();
    ~PetAnimation();

    bool LoadFromDirectory(const std::wstring& dirPath);
    void Unload();

    void Update(int elapsedMs);
    void Reset();

    Gdiplus::Bitmap* GetCurrentBitmap() const;
    int GetCurrentWidth() const;
    int GetCurrentHeight() const;
    int GetFrameCount() const { return (int)m_frames.size(); }
    const std::wstring& GetName() const { return m_name; }
    void SetName(const std::wstring& name) { m_name = name; }

    bool IsValid() const { return !m_frames.empty(); }

private:
    std::vector<PetFrame*> m_frames;
    int m_currentFrame;
    int m_elapsedTime;
    std::wstring m_name;

    int ParseDelayFromFilename(const std::wstring& filename);
    static bool CompareFrameNames(const std::wstring& a, const std::wstring& b);
};
