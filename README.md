# OpenConnect GUI Extended: initial Windows modules

This is an **independent integration prototype**, not a fork of OpenConnect GUI. The upstream repository could not be cloned in the build sandbox. No SAML/WebView2 or VPN integration is claimed yet.

## Included
- RFC 6238 SHA-1 TOTP with RFC test vector.
- Windows user-bound DPAPI storage in Qt AppLocalDataLocation.
- RDP launcher with TCP readiness check.
- GitHub Actions Windows x64 build, smoke test, portable artifact.

## Commands
- `ocgui-extension.exe selftest`
- `ocgui-extension.exe store-totp BASE32SECRET` (warning: CLI arguments can be visible to other local processes; replace with masked GUI input before production)
- `ocgui-extension.exe totp` (development only; don't print MFA codes in production)
- `ocgui-extension.exe rdp jump.example.internal 3389`

## Next integration steps
1. Fork current GitLab OpenConnect GUI upstream and map its Qt and libopenconnect interfaces.
2. Add WebView2 SAML session controller and Cisco gateway cookie extraction, using real test environment.
3. Wire cookie into libopenconnect authentication, avoid logging tokens.
4. Replace CLI secret entry with masked Qt settings UI, enforce ACL and secure buffer handling.
5. Trigger RDP only after verified VPN tunnel and route readiness, not merely TCP reachability.
6. Test Qt deployment and OpenSSL runtime on clean Windows VM.

No passwords, secrets or MFA values are committed. Do not automate around tenant security controls.
