#pragma once
#include <QByteArray>
#include <QString>
namespace Totp {
QByteArray decodeBase32(const QString &encoded);
QString generate(const QByteArray &secret, qint64 unixSeconds, int digits = 6, int period = 30);
}
