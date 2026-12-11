#include "totp.h"
#include <openssl/hmac.h>
#include <QtGlobal>
namespace Totp {
QByteArray decodeBase32(const QString &encoded) {
    QByteArray out; int buffer = 0, bits = 0;
    for (QChar c : encoded.trimmed().toUpper()) {
        if (c == '=' || c.isSpace() || c == '-') continue;
        ushort u = c.unicode();
        int value = (u >= 'A' && u <= 'Z') ? u - 'A' : (u >= '2' && u <= '7') ? u - '2' + 26 : -1;
        if (value < 0) return {};
        buffer = (buffer << 5) | value; bits += 5;
        if (bits >= 8) { bits -= 8; out.append(char((buffer >> bits) & 255)); buffer &= (1 << bits) - 1; }
    }
    return out;
}
QString generate(const QByteArray &secret, qint64 unixSeconds, int digits, int period) {
    if (secret.isEmpty() || unixSeconds < 0 || digits < 6 || digits > 8 || period <= 0) return {};
    quint64 counter = quint64(unixSeconds / period);
    unsigned char msg[8];
    for (int i = 7; i >= 0; --i) { msg[i] = counter & 255; counter >>= 8; }
    unsigned char digest[EVP_MAX_MD_SIZE]; unsigned int length = 0;
    if (!HMAC(EVP_sha1(), secret.constData(), secret.size(), msg, 8, digest, &length) || length < 20) return {};
    int offset = digest[length - 1] & 15;
    quint32 binary = ((digest[offset] & 127u) << 24) | (digest[offset + 1] << 16) | (digest[offset + 2] << 8) | digest[offset + 3];
    quint32 mod = 1; for (int i = 0; i < digits; ++i) mod *= 10;
    return QString::number(binary % mod).rightJustified(digits, '0');
}
}
