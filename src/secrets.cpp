#include "secrets.h"
#include <QFile>
#include <QFileInfo>
#include <QDir>
#ifdef Q_OS_WIN
#include <windows.h>
#include <wincrypt.h>
#endif
namespace Secrets {
bool save(const QString &path, const QByteArray &plaintext) {
#ifdef Q_OS_WIN
    DATA_BLOB input{DWORD(plaintext.size()), reinterpret_cast<BYTE*>(const_cast<char*>(plaintext.data()))};
    DATA_BLOB output{};
    if (!CryptProtectData(&input, L"OpenConnect GUI TOTP", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &output)) return false;
    QByteArray encrypted(reinterpret_cast<char*>(output.pbData), int(output.cbData));
    LocalFree(output.pbData);
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    return file.write(encrypted) == encrypted.size();
#else
    Q_UNUSED(path); Q_UNUSED(plaintext); return false;
#endif
}
QByteArray load(const QString &path) {
#ifdef Q_OS_WIN
    QFile file(path); if (!file.open(QIODevice::ReadOnly)) return {};
    QByteArray encrypted = file.readAll();
    if (encrypted.isEmpty()) return {};
    DATA_BLOB input{DWORD(encrypted.size()), reinterpret_cast<BYTE*>(encrypted.data())}; DATA_BLOB output{};
    if (!CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &output)) return {};
    QByteArray result(reinterpret_cast<char*>(output.pbData), int(output.cbData));
    SecureZeroMemory(output.pbData, output.cbData); LocalFree(output.pbData);
    return result;
#else
    Q_UNUSED(path); return {};
#endif
}
}
