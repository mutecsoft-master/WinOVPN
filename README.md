# WinOVPN

WinOVPN is a Windows DLL wrapper around the OpenVPN 3 client API. It exports a small C ABI for connecting, stopping, and closing an OpenVPN session from a host application.

## License

This project is licensed under the Mozilla Public License Version 2.0 (MPL-2.0). See [LICENSE](LICENSE).

WinOVPN uses OpenVPN 3. OpenVPN 3 is distributed under GNU AGPL v3 or Mozilla Public License Version 2.0, and this repository is published under MPL-2.0 to satisfy the source-code disclosure and license notice obligations for the OpenVPN 3 based DLL.

OpenVPN 3 source repository:

- https://github.com/OpenVPN/openvpn3

OpenVPN 3 license notice:

- https://github.com/OpenVPN/openvpn3/blob/master/LICENSE.md

Additional notices for third-party components are listed in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

## OpenVPN 3 Source Identification

This project is built against an external OpenVPN 3 source/build tree. For each public release of `WinOVPN.dll`, record the exact OpenVPN 3 source revision used to build the binary.

Current project setting:

```text
OVPN3_HOME_PATH = D:\OpenVPN3\openvpn3
```

Before publishing a release, run these commands in the OpenVPN 3 source directory and update this section:

```powershell
git -C D:\OpenVPN3\openvpn3 rev-parse HEAD
git -C D:\OpenVPN3\openvpn3 describe --tags --always --dirty
git -C D:\OpenVPN3\openvpn3 remote -v
```

Release source revision:

```text
OpenVPN 3 repository: https://github.com/OpenVPN/openvpn3
OpenVPN 3 commit/tag: TO_BE_FILLED_BEFORE_RELEASE
OpenVPN 3 local modifications: none, unless separately documented
```

If the OpenVPN 3 source tree is modified, publish the modified OpenVPN 3 source or provide a patch set together with this repository.

## Project Layout

- `WinOVPN.sln` - Visual Studio solution.
- `WinOVPN/WinOVPN.vcxproj` - C++ DLL project.
- `WinOVPN/WinOvpnApi.h` - exported C API declarations.
- `WinOVPN/WinOvpnApi.cpp` - exported C API implementation.
- `WinOVPN/WinVPNClientConn.*` - OpenVPN 3 client wrapper implementation.
- `WinOVPN/VPNClientConn.*` - connection interface and factory.

## Build Requirements

- Windows 10 SDK
- Visual Studio with C++ toolset v143
- C++20 compiler support
- OpenVPN 3 source/build tree
- OpenVPN 3 build dependencies used by this project, including OpenSSL, LZ4, fmt, Asio standalone, and xkey

The Visual Studio project currently expects OpenVPN 3 at:

```text
D:\OpenVPN3\openvpn3
```

If OpenVPN 3 is installed elsewhere, update `OVPN3_HOME_PATH` in `WinOVPN/WinOVPN.vcxproj`.

The project links against OpenVPN 3 build outputs and vcpkg-installed libraries under the OpenVPN 3 build directory:

```text
$(OVPN3_BUILD_PATH)\test\ovpncli\$(Configuration)
$(OVPN3_BUILD_PATH)\vcpkg_installed\<triplet>
```

## Exported API

```cpp
typedef int (WINAPI *OpenVpnConnCB)(const char *, const char *, BOOL, BOOL, UINT_PTR);

int WINAPI OpenVpnConnConnect(
    const char *pszOVPN,
    BOOL bUseWinTun,
    const char *pszGuiVersion,
    OpenVpnConnCB pfnCallback,
    UINT_PTR param);

int WINAPI OpenVpnConnStop();
int WINAPI OpenVpnConnClose();
```

`OpenVpnConnConnect` receives the `.ovpn` profile content as a string, configures OpenVPN 3, and starts the connection on a worker thread. Events and logs are delivered through the callback.

## Source Disclosure Notice

If you distribute `WinOVPN.dll` or a product containing it, provide recipients with the corresponding source code for this MPL-2.0 covered project and keep the license and third-party notices with the distribution.

This repository is intended to be the public source location for that disclosure.

Recommended binary distribution notice:

```text
WinOVPN.dll uses OpenVPN 3.
WinOVPN source code and license notices are available at:
<PUBLIC_GITHUB_REPOSITORY_URL>

OpenVPN 3 source code is available at:
https://github.com/OpenVPN/openvpn3
```

Replace `<PUBLIC_GITHUB_REPOSITORY_URL>` with the public GitHub repository URL before distributing binaries.

## Release Compliance Checklist

- Confirm that this repository contains the source code corresponding to the distributed `WinOVPN.dll`.
- Fill in the OpenVPN 3 commit/tag in `OpenVPN 3 Source Identification`.
- If OpenVPN 3 was modified, publish the modified OpenVPN 3 source or patch set.
- Include `LICENSE`, `NOTICE`, and `THIRD-PARTY-NOTICES.md` with any source or binary distribution.
- Include the public GitHub repository URL in any binary package, product notice, or license/about screen.
- Confirm exact versions and license files for OpenSSL, LZ4, fmt, Asio, and any other libraries bundled with the binary release.

## Trademark Notice

OpenVPN is a trademark of OpenVPN Inc. This project is not affiliated with, endorsed by, or sponsored by OpenVPN Inc.
