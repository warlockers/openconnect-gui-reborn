#include "totp.h"
#include "secrets.h"
#include "launcher.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QTextStream>
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    QTextStream out(stdout), err(stderr);
    QStringList args = app.arguments();
    if (args.size() < 2) {
        out << "Commands: selftest | store-totp BASE32 | totp | rdp HOST [PORT]\n";
        return 0;
    }
    const QString vault = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/totp.dpapi";
    if (args[1] == "selftest") {
        const QString got = Totp::generate(QByteArray("12345678901234567890"), 59, 8);
        out << "RFC6238 SHA1 test: " << (got == "94287082" ? "PASS" : "FAIL") << "\n";
        return got == "94287082" ? 0 : 1;
    }
    if (args[1] == "store-totp" && args.size() == 3) {
        QByteArray secret = Totp::decodeBase32(args[2]);
        if (secret.size() < 10 || !Secrets::save(vault, secret)) { err << "Invalid secret or secure storage unavailable\n"; return 1; }
        out << "Secret stored in Windows DPAPI vault\n"; return 0;
    }
    if (args[1] == "totp") {
        QByteArray secret = Secrets::load(vault);
        if (secret.isEmpty()) { err << "No accessible TOTP secret\n"; return 1; }
        out << Totp::generate(secret, QDateTime::currentSecsSinceEpoch()) << "\n"; return 0;
    }
    if (args[1] == "rdp" && (args.size() == 3 || args.size() == 4)) {
        bool ok = true; int port = args.size() == 4 ? args[3].toInt(&ok) : 3389;
        if (!ok || port < 1 || port > 65535) return 2;
        return Launcher::launchRdpWhenReady(args[2], quint16(port), 30000) ? 0 : 1;
    }
    err << "Invalid arguments\n"; return 2;
}
