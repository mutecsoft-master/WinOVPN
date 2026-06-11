#include "pch.h"

#include "WinOvpnApi.h"
#include "VPNClientConn.h"


extern CVpnClientConn *g_pConn;

extern "C" {

__declspec(dllexport) int WINAPI OpenVpnConnConnect(const char *pszOVPN, BOOL bUseWinTun, const char *pszGuiVersion, OpenVpnConnCB pfnCallback, UINT_PTR param)
{
	return g_pConn->Connect(pszOVPN, bUseWinTun, pszGuiVersion, pfnCallback, param);
}

__declspec(dllexport) int WINAPI OpenVpnConnStop()
{
	return g_pConn->Stop();
}

__declspec(dllexport) int WINAPI OpenVpnConnClose()
{
	return g_pConn->Close();
}

}

