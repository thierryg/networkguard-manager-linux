#!/usr/bin/env bash
# Tests the engines and the detection with real packets, in containers that have no
# network at all. Nothing can reach another computer.
#
#   tests/network/run.sh [IMAGE] [TEST...]     TEST: attacks nftables iptables ufw firewalld ebpf
#
# The image comes from tests/docker/development.Dockerfile. The containers need the
# rights to create interfaces and rules, in their own network namespace.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
image=${1:-netguard-dev:debian}
shift || true
tests=("$@")
((${#tests[@]})) || tests=(attacks nftables iptables ufw ebpf)
output=$(mktemp -d)
builder="netguard-lab-$$"
trap 'docker rm -f "$builder" >/dev/null 2>&1 || true; docker rmi "$builder" >/dev/null 2>&1 || true; rm -rf "$output"' EXIT

# One build, shared by every test. The sources are sent through a pipe, because the
# Docker service cannot always read the directory of the user.
tar -C "$root" -c --exclude=.git --exclude=build . | docker run -i --name "$builder" --network none "$image" bash -c '
    mkdir -p /src /build && tar -x -C /src && cd /src &&
    cmake -S . -B /build -G Ninja -DNETGUARD_EBPF=ON -DNETGUARD_BUILD_GUI=OFF -DNETGUARD_BUILD_TESTS=OFF >/dev/null &&
    ninja -C /build >/tmp/build.log 2>&1 || { tail -30 /tmp/build.log; exit 1; }'
docker commit "$builder" "$builder" >/dev/null

pids=()
for test in "${tests[@]}"; do
    engine=$test
    [[ $test == attacks ]] && engine=
    docker run --rm --network none --sysctl net.ipv6.conf.all.disable_ipv6=0 --sysctl net.ipv6.conf.default.disable_ipv6=0 --cap-add NET_ADMIN --cap-add NET_RAW --cap-add SYS_ADMIN --cap-add SYSLOG \
        --cap-add BPF --cap-add PERFMON --cap-add SYS_PTRACE --security-opt apparmor=unconfined --security-opt seccomp=unconfined "$builder" \
        dbus-run-session -- timeout 150 python3 /src/tests/network/lab.py /build $engine >"$output/$test" 2>&1 &
    pids+=($!)
done
status=0
for i in "${!pids[@]}"; do
    wait "${pids[$i]}" || status=1
    cat "$output/${tests[$i]}"
done
exit $status
