#include "launcher.h"
#include <QTcpSocket>
#include <QElapsedTimer>
#include <QProcess>
#include <QThread>
namespace Launcher {
bool launchRdpWhenReady(const QString &host, quint16 port, int timeoutMs) {
    if (host.isEmpty() || port == 0 || timeoutMs <= 0) return false;
    QElapsedTimer elapsed; elapsed.start();
    while (elapsed.elapsed() < timeoutMs) {
        QTcpSocket socket; socket.connectToHost(host, port);
        if (socket.waitForConnected(qMin(1500, timeoutMs - int(elapsed.elapsed())))) {
#ifdef Q_OS_WIN
            return QProcess::startDetached("mstsc.exe", {"/v:" + host + (port == 3389 ? QString() : ":" + QString::number(port))});
#else
            return false;
#endif
        }
        QThread::msleep(250);
    }
    return false;
}
}
