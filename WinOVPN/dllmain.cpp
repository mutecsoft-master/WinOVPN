#include "pch.h"

#include "VpnClientConn.h"

CVpnClientConn *g_pConn = NULL;

BOOL APIENTRY DllMain( HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
		g_pConn = CreateVpnConn();
        break;

    case DLL_THREAD_ATTACH:
        break;

    case DLL_THREAD_DETACH:
        break;

    case DLL_PROCESS_DETACH:
		delete g_pConn;
        break;
    }

    return TRUE;
}

