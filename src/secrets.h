#pragma once
#include <QByteArray>
#include <QString>
namespace Secrets {
bool save(const QString &path, const QByteArray &plaintext);
QByteArray load(const QString &path);
}
