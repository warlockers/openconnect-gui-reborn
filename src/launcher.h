#pragma once
#include <QString>
namespace Launcher {
bool launchRdpWhenReady(const QString &host, quint16 port, int timeoutMs);
}
