#include "PetManager.h"

PetManager::PetManager() : m_initialized(false)
{
}

PetManager::~PetManager()
{
    Shutdown();
}

PetManager& PetManager::Instance()
{
    static PetManager instance;
    return instance;
}

bool PetManager::Initialize(const std::wstring& petsRootDir)
{
    if (m_initialized)
    {
        Shutdown();
    }

    m_petsRootDir = petsRootDir;
    m_initialized = true;

    return ScanPetsDirectory();
}

void PetManager::Shutdown()
{
    for (auto& pair : m_pets)
    {
        delete pair.second;
    }
    m_pets.clear();
    m_petNames.clear();
    m_currentPetName.clear();
    m_initialized = false;
}

bool PetManager::ScanPetsDirectory()
{
    std::wstring searchPath = m_petsRootDir + L"\\*";
    WIN32_FIND_DATAW findData;
    HANDLE hFind = FindFirstFileW(searchPath.c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    do
    {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            std::wstring dirName = findData.cFileName;
            if (dirName != L"." && dirName != L"..")
            {
                std::wstring fullPath = m_petsRootDir + L"\\" + dirName;
                PetAnimation* pAnimation = new PetAnimation();
                
                if (pAnimation->LoadFromDirectory(fullPath))
                {
                    pAnimation->SetName(dirName);
                    m_pets[dirName] = pAnimation;
                    m_petNames.push_back(dirName);
                }
                else
                {
                    delete pAnimation;
                }
            }
        }
    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);

    if (!m_petNames.empty())
    {
        m_currentPetName = m_petNames[0];
    }

    return !m_pets.empty();
}

PetAnimation* PetManager::GetPet(const std::wstring& name)
{
    auto it = m_pets.find(name);
    if (it != m_pets.end())
    {
        return it->second;
    }
    return nullptr;
}

PetAnimation* PetManager::GetPetByIndex(size_t index)
{
    if (index < m_petNames.size())
    {
        return GetPet(m_petNames[index]);
    }
    return nullptr;
}

PetAnimation* PetManager::GetCurrentPet()
{
    return GetPet(m_currentPetName);
}

bool PetManager::SelectPet(const std::wstring& name)
{
    auto it = m_pets.find(name);
    if (it != m_pets.end())
    {
        m_currentPetName = name;
        it->second->Reset();
        return true;
    }
    return false;
}

bool PetManager::SelectPetByIndex(size_t index)
{
    if (index < m_petNames.size())
    {
        return SelectPet(m_petNames[index]);
    }
    return false;
}
