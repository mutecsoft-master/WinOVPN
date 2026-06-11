# Release Compliance Notes

This file is a release-time checklist for publishing `WinOVPN.dll` and the
corresponding source code.

It is not legal advice. It is intended to make the OpenVPN 3 and MPL-2.0
disclosure steps explicit and repeatable.

## Required Before Public Release

1. Publish this repository on GitHub.
2. Replace every `TO_BE_FILLED_BEFORE_RELEASE` marker in:
   - `README.md`
   - `NOTICE`
   - `THIRD-PARTY-NOTICES.md`
3. Record the exact OpenVPN 3 source revision used for the build:

   ```powershell
   git -C D:\OpenVPN3\openvpn3 rev-parse HEAD
   git -C D:\OpenVPN3\openvpn3 describe --tags --always --dirty
   git -C D:\OpenVPN3\openvpn3 remote -v
   git -C D:\OpenVPN3\openvpn3 status --short
   ```

4. If `git status --short` in the OpenVPN 3 tree shows local changes, publish
   those changes as source or patches with the release.
5. Confirm that the published source can reasonably be used to rebuild the
   distributed `WinOVPN.dll`.
6. Include these files with source and binary distributions:
   - `LICENSE`
   - `NOTICE`
   - `THIRD-PARTY-NOTICES.md`
7. Include the public source repository URL in any binary package, installer,
   product notice, license screen, or about screen that accompanies
   `WinOVPN.dll`.

## Suggested Binary Notice Text

```text
WinOVPN.dll uses OpenVPN 3.

WinOVPN is distributed under Mozilla Public License Version 2.0.
Source code and license notices are available at:
<PUBLIC_GITHUB_REPOSITORY_URL>

OpenVPN 3 source code is available at:
https://github.com/OpenVPN/openvpn3
```

## Third-Party Version Check

Before shipping binaries, record the exact versions and include the applicable
license files for any third-party components bundled or redistributed with the
release, including:

- OpenVPN 3
- OpenSSL
- LZ4
- fmt
- Asio
- Microsoft Visual C++ Runtime, if redistributed
