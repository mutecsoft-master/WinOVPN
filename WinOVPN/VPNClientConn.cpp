#include "pch.h"
#include "VPNClientConn.h"


CVpnClientConn::CVpnClientConn()
{
}

CVpnClientConn::~CVpnClientConn()
{
	Close();
}

int CVpnClientConn::Close()
{
	return 0;
}
