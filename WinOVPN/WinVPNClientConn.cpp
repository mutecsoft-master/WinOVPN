/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
#include "WinVpnClientConn.h"


CWinVpnClientConn::CWinVpnClientConn()
	: CVpnClientConn()
{
	m_pConfig = NULL;
	m_pClient = NULL;
	m_hThread = NULL;
	m_uThreadID = 0;
}

CWinVpnClientConn::~CWinVpnClientConn()
{
	Close();
}

int CWinVpnClientConn::Connect(const char *pszOVPN, BOOL bUseWinTun, const char *pszGuiVersion, OpenVpnConnCB pfnCallback, UINT_PTR param)
{
	if (m_pClient) {
		return -1;
	}

	m_pClient = new WinVpnClient(pfnCallback, param);
	// ProtoContext::ProtoConfig xconfig;
	m_pConfig = new ClientAPI::Config();

	m_pConfig->content = pszOVPN;
	m_pConfig->wintun = bUseWinTun;
	m_pConfig->guiVersion = pszGuiVersion;

	// m_pConfig->guiLogEvents = true;
	// NRPT 관련 기능을 코드 레벨에서 차단
	// m_pConfig->external_pki_cert_request = nullptr; // 관련 없는 듯 하지만 구조체 초기화 확인용
	//m_pConfig->tunPersist = true;

	// 만약 Config 구조체에 아래와 같은 필드가 있다면 false로 설정
	// (버전에 따라 변수명이 다를 수 있으니 'dns'나 'nrpt' 키워드로 찾아보세요)
	//m_pConfig->googleDnsFallback = false;

	ClientAPI::EvalConfig eval = m_pClient->eval_config(*m_pConfig);

	if (eval.error) {
		return -1;
	}

	m_hThread = (HANDLE)_beginthreadex(
		NULL,
		0,
		ThreadFunc,
		(LPVOID) m_pClient,
		0,
		&m_uThreadID
    );

    if (m_hThread == NULL) {
		return -1;
    }

	return 0;
}

int CWinVpnClientConn::Stop()
{
	if (!m_pClient)
		return -1;

	m_pClient->stop();

	return 0;
}

int CWinVpnClientConn::Close()
{
	if (Stop() != 0)
		return -1;

	if (m_hThread != NULL)  {
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}

	delete m_pClient;
	m_pClient = NULL;

	delete m_pConfig;
	m_pConfig = NULL;

	return 0;
}

unsigned int WINAPI CWinVpnClientConn::ThreadFunc(LPVOID pParam)
{
	WinVpnClient *pClient = reinterpret_cast<WinVpnClient*>(pParam);
	pClient->connect();

	return 0;
}


CVpnClientConn *CreateVpnConn()
{
	CVpnClientConn *pConn = new CWinVpnClientConn();
	return pConn;
}

