# Environment with every dependency, to build and test on another distribution:
#
#   tar -c scripts tests/docker | docker build -t netguard-dev -f tests/docker/development.Dockerfile \
#     --build-arg IMAGE=fedora:latest -
#
# The tools of the last line attack the program in an isolated network.
ARG IMAGE=debian:12
FROM ${IMAGE}
COPY scripts /tmp/scripts
RUN bash /tmp/scripts/install.sh --deps-only --ebpf yes --yes && rm -rf /tmp/scripts \
    && useradd --create-home developer && useradd --system networkguard
RUN if command -v apt-get; then DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        python3-scapy tcpdump iptables ufw openssh-server shellcheck netcat-openbsd iputils-ping; \
    else dnf install -y --setopt=install_weak_deps=False python3-scapy tcpdump iptables-nft firewalld openssh-server ShellCheck nmap-ncat iputils dbus-daemon; fi
WORKDIR /work
CMD ["bash"]
