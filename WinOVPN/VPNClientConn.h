#pragma once

#include "WinOvpnApi.h"

class CVpnClientConn
{
public:
	CVpnClientConn();
	virtual ~CVpnClientConn();

public:
	virtual int Connect(const char *pszOVPN, BOOL bUseWinTun, const char *pszGuiVersion, OpenVpnConnCB pfnCallback, UINT_PTR param) = 0;
	virtual int Stop() = 0;
	virtual int Close();
};

CVpnClientConn *CreateVpnConn();

