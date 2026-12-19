#include <Windows.h>
#include <cstdio>
#include <cstdlib>

int bEnableMod = 1;
int bDisableEnemyAI = 1;
int bBlindEnemies = 1;
int bDeafEnemies = 1;
int bDisableEnemyAttack = 1;
int iToggleKey = 0x75;

void LoadConfig()
{
    const char* iniPath = ".\\MH2DisableAI.ini";

    bEnableMod = GetPrivateProfileIntA("General", "bEnableMod", 1, iniPath);
    bDisableEnemyAI = GetPrivateProfileIntA("AI", "bDisableEnemyAI", 1, iniPath);
    bBlindEnemies = GetPrivateProfileIntA("AI", "bBlindEnemies", 1, iniPath);
    bDeafEnemies = GetPrivateProfileIntA("AI", "bDeafEnemies", 1, iniPath);
    bDisableEnemyAttack = GetPrivateProfileIntA("AI", "bDisableEnemyAttack", 1, iniPath);

    char keyBuffer[16];
    GetPrivateProfileStringA("Controls", "iToggleKey", "0x75", keyBuffer, sizeof(keyBuffer), iniPath);
    iToggleKey = static_cast<int>(strtol(keyBuffer, nullptr, 0));
}

void Init()
{
    LoadConfig();

    if (bEnableMod == 0)
        return;

    Sleep(2000);

    bool isAIDisabled = (bDisableEnemyAI == 1);

    while (true)
    {
        if (GetAsyncKeyState(iToggleKey) & 1)
        {
            isAIDisabled = !isAIDisabled;
            Sleep(200);
        }

        if (isAIDisabled)
        {
            // Area Memory Patching AI (Ganti 0x00000000 dengan alamat memori asli AI Manhunt2.exe)
        }

        Sleep(10);
    }
}

BOOL WINAPI DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)Init, nullptr, 0, nullptr);
    }
    return TRUE;
}
