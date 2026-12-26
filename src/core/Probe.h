/// @file Probe.h
/// Measure of the open ports from the outside.
#pragma once

#include "core/ProcessRunner.h"
#include "core/Types.h"

#include <memory>

namespace netguard {

/// One port to try, then its state.
struct ProbeTarget
{
    QString address{};
    Protocol protocol{Protocol::Tcp};
    int port{0};
    PortState state{PortState::Unknown};

    static void describe(auto&& v, auto& s)
    {
        v("address", s.address);
        v("protocol", s.protocol);
        v("port", s.port);
        v("state", s.state);
    }
};

/// Tries to connect to each port, with ordinary sockets and without any privilege.
/// UDP has no connection: without an answer its state stays "filtered".
void probePorts(QList<ProbeTarget>& targets, std::chrono::milliseconds timeout);

/// Reads "22,80,8000-8010" as a list of ports.
[[nodiscard]] Result<QList<int>> expandPorts(const QString& text);

/// Runs the probe from another network stack of this computer.
class IExposureProbe
{
public:
    virtual ~IExposureProbe() = default;
    /// Blocking. Called from a worker thread.
    [[nodiscard]] virtual Result<QList<ProbeTarget>> run(const QList<ProbeTarget>& targets) = 0;
};

/// Creates a temporary network namespace, linked by a virtual cable. The packets of the
/// probe cross the firewall like those of another computer of the network.
class NamespaceProbe final : public IExposureProbe
{
public:
    /// `program` is the command line client, whose command "probe" does the measure.
    NamespaceProbe(std::shared_ptr<const IProcessRunner> runner, QString program)
        : m_runner(std::move(runner)), m_program(std::move(program))
    {
    }
    [[nodiscard]] Result<QList<ProbeTarget>> run(const QList<ProbeTarget>& targets) override;
    void cleanUp() const;

    // Range reserved for measures (RFC 2544), so it is not used by a real network.
    static constexpr auto kHostV4 = "198.18.213.1";
    static constexpr auto kPeerV4 = "198.18.213.2";
    static constexpr auto kHostV6 = "fd6e:6775:6172:6400::1";
    static constexpr auto kPeerV6 = "fd6e:6775:6172:6400::2";
    [[nodiscard]] static bool isProbeAddress(const QString& address);

private:
    std::shared_ptr<const IProcessRunner> m_runner;
    QString m_program;
};

} // namespace netguard
