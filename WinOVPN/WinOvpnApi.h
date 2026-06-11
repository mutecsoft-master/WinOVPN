/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef int (WINAPI *OpenVpnConnCB)(const char *, const char *, BOOL, BOOL, UINT_PTR);

__declspec(dllexport) int WINAPI OpenVpnConnConnect(const char *pszOVPN, BOOL bUseWinTun, const char *pszGuiVersion, OpenVpnConnCB pfnCallback, UINT_PTR param);
__declspec(dllexport) int WINAPI OpenVpnConnStop();
__declspec(dllexport) int WINAPI OpenVpnConnClose();

#ifdef __cplusplus
}
#endif


