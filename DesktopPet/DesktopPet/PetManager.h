#pragma once
#include "PetAnimation.h"
#include <vector>
#include <string>
#include <map>

class PetManager
{
public:
    static PetManager& Instance();
    
    bool Initialize(const std::wstring& petsRootDir);
    void Shutdown();

    size_t GetPetCount() const { return m_pets.size(); }
    const std::vector<std::wstring>& GetPetNames() const { return m_petNames; }
    
    PetAnimation* GetPet(const std::wstring& name);
    PetAnimation* GetPetByIndex(size_t index);
    
    std::wstring GetCurrentPetName() const { return m_currentPetName; }
    PetAnimation* GetCurrentPet();
    bool SelectPet(const std::wstring& name);
    bool SelectPetByIndex(size_t index);

private:
    PetManager();
    ~PetManager();
    PetManager(const PetManager&) = delete;
    PetManager& operator=(const PetManager&) = delete;

    bool ScanPetsDirectory();

    std::wstring m_petsRootDir;
    std::map<std::wstring, PetAnimation*> m_pets;
    std::vector<std::wstring> m_petNames;
    std::wstring m_currentPetName;
    bool m_initialized;
};
