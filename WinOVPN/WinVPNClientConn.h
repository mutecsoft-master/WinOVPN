/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
#pragma once

#define NOMINMAX

#include "pch.h"
#include <Windows.h>
#include <process.h>
#include <winsvc.h>
#include "ovpncli.cpp"
#include "VpnClientConn.h"


using namespace openvpn;

class WinVpnClient : public ClientAPI::OpenVPNClient
{
public:
	WinVpnClient(OpenVpnConnCB pfnCallback, UINT_PTR param)
		: ClientAPI::OpenVPNClient()
	{
		m_pfnCallback = pfnCallback;
		m_param = param;
	}

	virtual ~WinVpnClient()
	{
	}

private:
	OpenVpnConnCB m_pfnCallback;
	UINT_PTR m_param;

public:
	virtual void event(const ClientAPI::Event& ev) override
	{
		if (m_pfnCallback) {
			m_pfnCallback(ev.name.c_str(), ev.info.c_str(), ev.error, ev.fatal, m_param);
		}
	}

	/*
    virtual void event(const ClientAPI::Event &ev, const ClientAPI::ConnectionInfo &ci) override
    {
		if (m_pfnCallback) {
			m_pfnCallback(ev.name.c_str(), ev.info.c_str(), ev.error, ev.fatal, m_param);
		}
	}
	*/

	void acc_event(const ClientAPI::AppCustomControlMessageEvent& acev) override
	{
		/*
		if (acev.protocol == "internal:supported_protocols")
		{
			std::cout << "Client/server common app custom control protocols: " << acev.payload << "\n";
		}
		else if (acev.protocol == certcheck_init_verb)
		{
			handle_dpc1_protocol(acev);
		}
		else
		{
			std::cout << "received unhandled app custom control message for protocol " << acev.protocol
				<< " msg payload: " << acev.payload << "\n";
		}
		*/
	}

	void log(const OPENVPN_LOG_INFO& log) {  // logging delivered here
		if (m_pfnCallback) {
			m_pfnCallback("LOG", log.text.c_str(), false, false, m_param);
		}
	}

	void external_pki_cert_request(ClientAPI::ExternalPKICertRequest& certreq) override
	{
	}

	void external_pki_sign_request(ClientAPI::ExternalPKISignRequest& signreq) override
	{
	}

	bool pause_on_connection_timeout() override
	{
		return false;
	}
};


class CWinVpnClientConn : public CVpnClientConn
{
public:
	CWinVpnClientConn();
	virtual ~CWinVpnClientConn();

protected:
	ClientAPI::Config *m_pConfig;
	WinVpnClient *m_pClient;
	HANDLE m_hThread;
	unsigned int m_uThreadID;

public:
	virtual int Connect(const char *pszOVPN, BOOL bUseWinTun, const char *pszGuiVersion, OpenVpnConnCB pfnCallback, UINT_PTR param);
	virtual int Stop();
	virtual int Close();

protected:
	static unsigned int WINAPI ThreadFunc(LPVOID pParam);
};

