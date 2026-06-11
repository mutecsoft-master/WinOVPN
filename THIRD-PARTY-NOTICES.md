# Third-Party Notices

This document summarizes third-party software referenced by the WinOVPN build.
It is provided for license notice convenience and is not a substitute for the
upstream license files.

## OpenVPN 3

- Project: OpenVPN 3
- Repository: https://github.com/OpenVPN/openvpn3
- License: GNU AGPL v3 or Mozilla Public License Version 2.0
- Upstream license notice: https://github.com/OpenVPN/openvpn3/blob/master/LICENSE.md
- Commit/tag used for this release: TO_BE_FILLED_BEFORE_RELEASE

WinOVPN uses OpenVPN 3 client API code and builds against the OpenVPN 3 source
and build tree. WinOVPN is distributed under MPL-2.0.

If the OpenVPN 3 source tree is modified for a release, publish the modified
source or patch set together with the WinOVPN source disclosure.

## OpenSSL

- Project: OpenSSL
- Website: https://www.openssl.org/
- License: Apache License 2.0 for OpenSSL 3.x; OpenSSL/SSLeay license for older releases

The Visual Studio project links against `libssl.lib` and `libcrypto.lib` from
the OpenVPN 3 dependency tree. Confirm the exact OpenSSL version used in your
release package and include the matching upstream license notice when
distributing binaries.

## LZ4

- Project: LZ4
- Repository: https://github.com/lz4/lz4
- License: BSD 2-Clause license for the library

The Visual Studio project links against `lz4.lib` or `lz4d.lib`.

## fmt

- Project: fmt
- Repository: https://github.com/fmtlib/fmt
- License: MIT license

The Visual Studio project links against `fmt.lib` or `fmtd.lib`.

## Asio

- Project: Asio
- Website: https://think-async.com/Asio/
- License: Boost Software License 1.0

The Visual Studio project uses standalone Asio through the OpenVPN 3 dependency
tree (`ASIO_STANDALONE`, `USE_ASIO`).

## Microsoft Windows SDK and Visual C++ Runtime

- Provider: Microsoft
- Components: Windows SDK libraries, Visual C++ build tools/runtime

Distribution terms depend on the installed Microsoft SDK/toolset and runtime
redistribution package. Review the applicable Microsoft license terms for any
binary release.
