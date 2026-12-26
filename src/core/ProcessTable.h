/// @file ProcessTable.h
/// Sockets of the computer and the programs that own them.
#pragma once

#include "core/Policy.h"

#include <QElapsedTimer>
#include <QHash>

namespace netguard {

/// Reads the sockets (Port). Replaced by the tests.
class IProcessTable
{
public:
    virtual ~IProcessTable() = default;
    [[nodiscard]] virtual QList<ListeningPort> listening() = 0;
    [[nodiscard]] virtual QList<Connection> connections() = 0;
    /// Program at the local end of a flow. Empty when it cannot be found.
    [[nodiscard]] virtual ProcessInfo owner(Direction direction, const Endpoints& ends) = 0;
};

/// Implementation based on /proc. Finding the owner of a socket means reading the
/// descriptors of every program, so the result is kept for a short time.
class ProcTable final : public IProcessTable
{
public:
    explicit ProcTable(QString root = {}) : m_root(std::move(root)) {}
    [[nodiscard]] QList<ListeningPort> listening() override;
    [[nodiscard]] QList<Connection> connections() override;
    [[nodiscard]] ProcessInfo owner(Direction direction, const Endpoints& ends) override;

private:
    struct Socket
    {
        Protocol protocol;
        IpFamily family;
        QHostAddress local, remote;
        int localPort, remotePort, state;
        uint uid;
        quint64 inode;
    };
    [[nodiscard]] QList<Socket> sockets() const;
    [[nodiscard]] ProcessInfo process(quint64 inode, uint uid);
    void refresh();

    QString m_root;
    QHash<quint64, qint64> m_owners; ///< Process that holds each socket.
    QElapsedTimer m_age;
};

/// Danger of a service that is reachable from other computers, with its reason.
[[nodiscard]] std::pair<Severity, QString> assessPort(const ListeningPort& port);

/// Danger of a refused flow, with its reasons.
void assessFlow(BlockedFlow& flow, bool knownAttacker);

} // namespace netguard
