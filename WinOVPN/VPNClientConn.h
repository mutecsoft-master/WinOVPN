/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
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


