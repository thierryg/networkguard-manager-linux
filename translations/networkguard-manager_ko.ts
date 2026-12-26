<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ko" sourcelanguage="en">
<context>
    <name>QObject</name>
    <message>
        <source>%1/s</source>
        <translation>%1/s</translation>
    </message>
    <message>
        <source>NetworkGuard Manager</source>
        <translation>NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Today</source>
        <translation>오늘</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>어제</translation>
    </message>
    <message>
        <source>never</source>
        <translation>없음</translation>
    </message>
</context>
<context>
    <name>netguard::AboutDialog</name>
    <message>
        <source>About NetworkGuard Manager</source>
        <translation>NetworkGuard Manager 정보</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>버전 %1</translation>
    </message>
    <message>
        <source>Filters and observes the incoming and outgoing traffic of a Linux computer, detects attacks and hardens the system.</source>
        <translation>Linux 컴퓨터의 수신 및 발신 트래픽을 필터링하고 관찰하며, 공격을 탐지하고 시스템 보안을 강화합니다.</translation>
    </message>
    <message>
        <source>This program uses nftables, iptables, UFW, firewalld and eBPF. It is not affiliated with these projects.</source>
        <translation>이 프로그램은 nftables, iptables, UFW, firewalld 및 eBPF를 사용하지만 해당 프로젝트와 제휴 관계가 없습니다.</translation>
    </message>
    <message>
        <source>MIT license</source>
        <translation>MIT 라이선스</translation>
    </message>
</context>
<context>
    <name>netguard::Catalog</name>
    <message>
        <source>Malformed packet</source>
        <translation>잘못된 형식의 패킷</translation>
    </message>
    <message>
        <source>The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks.</source>
        <translation>헤더의 길이나 옵션이 서로 맞지 않습니다. 이러한 패킷은 네트워크 스택의 오류를 찾기 위한 것입니다.</translation>
    </message>
    <message>
        <source>LAND attack</source>
        <translation>LAND 공격</translation>
    </message>
    <message>
        <source>The source and the destination are identical, which made old systems answer to themselves.</source>
        <translation>출발지와 목적지가 동일하여 오래된 시스템이 자기 자신에게 응답하게 만들던 공격입니다.</translation>
    </message>
    <message>
        <source>Impossible source address</source>
        <translation>있을 수 없는 출발지 주소</translation>
    </message>
    <message>
        <source>The source is a loopback or multicast address: the packet was forged.</source>
        <translation>출발지가 루프백 또는 멀티캐스트 주소입니다. 위조된 패킷입니다.</translation>
    </message>
    <message>
        <source>Source routing</source>
        <translation>소스 라우팅</translation>
    </message>
    <message>
        <source>The sender chooses the path of the packet to go around a firewall.</source>
        <translation>발신자가 방화벽을 우회하기 위해 패킷의 경로를 직접 선택합니다.</translation>
    </message>
    <message>
        <source>Oversized fragments</source>
        <translation>크기를 초과한 단편</translation>
    </message>
    <message>
        <source>The fragments exceed 65535 bytes once joined.</source>
        <translation>단편을 재조합하면 65535바이트를 초과합니다.</translation>
    </message>
    <message>
        <source>Tiny fragment</source>
        <translation>초소형 단편</translation>
    </message>
    <message>
        <source>The TCP header is cut to hide the ports from a simple filter.</source>
        <translation>단순한 필터가 포트를 볼 수 없도록 TCP 헤더를 나눕니다.</translation>
    </message>
    <message>
        <source>Teardrop attack</source>
        <translation>Teardrop 공격</translation>
    </message>
    <message>
        <source>The fragments overlap, which corrupted the memory of old systems.</source>
        <translation>단편이 서로 겹쳐 오래된 시스템의 메모리를 손상시키던 공격입니다.</translation>
    </message>
    <message>
        <source>IPv6 routing header type 0</source>
        <translation>IPv6 라우팅 헤더 유형 0</translation>
    </message>
    <message>
        <source>This obsolete header multiplies the traffic between two routers.</source>
        <translation>더 이상 사용되지 않는 이 헤더는 두 라우터 사이의 트래픽을 증폭시킵니다.</translation>
    </message>
    <message>
        <source>Ping of death</source>
        <translation>죽음의 핑(Ping of Death)</translation>
    </message>
    <message>
        <source>A ping larger than 65535 bytes once joined.</source>
        <translation>재조합하면 65535바이트를 초과하는 ping입니다.</translation>
    </message>
    <message>
        <source>Smurf attack</source>
        <translation>Smurf 공격</translation>
    </message>
    <message>
        <source>A ping is sent to a whole network with the address of the victim as source.</source>
        <translation>피해자의 주소를 출발지로 하여 전체 네트워크에 ping을 보냅니다.</translation>
    </message>
    <message>
        <source>ICMP redirect</source>
        <translation>ICMP 리디렉션</translation>
    </message>
    <message>
        <source>A computer asks to send the traffic through another router.</source>
        <translation>어떤 컴퓨터가 트래픽을 다른 라우터를 거쳐 보내도록 요청합니다.</translation>
    </message>
    <message>
        <source>ICMP flood</source>
        <translation>ICMP 플러드</translation>
    </message>
    <message>
        <source>A large quantity of pings saturates the computer or its connection.</source>
        <translation>대량의 ping이 컴퓨터나 그 회선을 포화시킵니다.</translation>
    </message>
    <message>
        <source>Bad Neighbor</source>
        <translation>Bad Neighbor</translation>
    </message>
    <message>
        <source>A router advertisement with a malformed list of DNS servers, aimed at Windows.</source>
        <translation>잘못된 형식의 DNS 서버 목록이 담긴 라우터 광고로, Windows를 노립니다.</translation>
    </message>
    <message>
        <source>Unexpected IPv6 router</source>
        <translation>예기치 않은 IPv6 라우터</translation>
    </message>
    <message>
        <source>A second computer announces itself as the router of the network.</source>
        <translation>또 다른 컴퓨터가 자신을 네트워크의 라우터라고 알립니다.</translation>
    </message>
    <message>
        <source>Router advertisement flood</source>
        <translation>라우터 광고 플러드</translation>
    </message>
    <message>
        <source>Thousands of router advertisements exhaust the systems of the network.</source>
        <translation>수천 개의 라우터 광고가 네트워크에 있는 시스템의 자원을 고갈시킵니다.</translation>
    </message>
    <message>
        <source>IPv6 neighbor spoofing</source>
        <translation>IPv6 이웃 스푸핑</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv6 address.</source>
        <translation>두 컴퓨터가 같은 IPv6 주소를 자신의 것이라고 주장합니다.</translation>
    </message>
    <message>
        <source>ARP spoofing</source>
        <translation>ARP 스푸핑</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv4 address. One of them may be reading the traffic.</source>
        <translation>두 컴퓨터가 같은 IPv4 주소를 자신의 것이라고 주장합니다. 그중 하나가 트래픽을 엿보고 있을 수 있습니다.</translation>
    </message>
    <message>
        <source>ARP flood</source>
        <translation>ARP 플러드</translation>
    </message>
    <message>
        <source>A large quantity of ARP messages, to fill the tables of the network.</source>
        <translation>대량의 ARP 메시지로 네트워크의 테이블을 가득 채웁니다.</translation>
    </message>
    <message>
        <source>Unexpected DHCP server</source>
        <translation>예기치 않은 DHCP 서버</translation>
    </message>
    <message>
        <source>A second DHCP server answers on the network. It can redirect the traffic.</source>
        <translation>네트워크에서 또 다른 DHCP 서버가 응답합니다. 이 서버는 트래픽을 다른 곳으로 돌릴 수 있습니다.</translation>
    </message>
    <message>
        <source>SYN flood</source>
        <translation>SYN 플러드</translation>
    </message>
    <message>
        <source>Many connections are opened and never completed, to exhaust the server.</source>
        <translation>많은 연결을 시작만 하고 완료하지 않아 서버의 자원을 고갈시킵니다.</translation>
    </message>
    <message>
        <source>Impossible TCP flags</source>
        <translation>있을 수 없는 TCP 플래그</translation>
    </message>
    <message>
        <source>The packet opens and closes a connection at the same time.</source>
        <translation>패킷이 연결을 여는 동시에 닫습니다.</translation>
    </message>
    <message>
        <source>WinNuke</source>
        <translation>WinNuke</translation>
    </message>
    <message>
        <source>Urgent data sent to NetBIOS, which stopped old Windows systems.</source>
        <translation>NetBIOS로 보내는 긴급 데이터로, 오래된 Windows 시스템을 멈추게 하던 공격입니다.</translation>
    </message>
    <message>
        <source>SACK Panic</source>
        <translation>SACK Panic</translation>
    </message>
    <message>
        <source>A very small segment size with selective acknowledgments, which can stop Linux.</source>
        <translation>매우 작은 세그먼트 크기와 선택적 확인 응답을 함께 사용하여 Linux를 멈추게 할 수 있습니다.</translation>
    </message>
    <message>
        <source>UDP flood</source>
        <translation>UDP 플러드</translation>
    </message>
    <message>
        <source>A large quantity of unexpected datagrams saturates the computer.</source>
        <translation>예기치 않은 대량의 데이터그램이 컴퓨터를 포화시킵니다.</translation>
    </message>
    <message>
        <source>Fraggle or echo loop</source>
        <translation>Fraggle 또는 echo 루프</translation>
    </message>
    <message>
        <source>The obsolete services echo and chargen answer to each other without end.</source>
        <translation>더 이상 쓰이지 않는 echo와 chargen 서비스가 서로 끝없이 응답합니다.</translation>
    </message>
    <message>
        <source>Reflected flood</source>
        <translation>반사 플러드</translation>
    </message>
    <message>
        <source>Servers send large answers to questions that this computer did not ask.</source>
        <translation>이 컴퓨터가 보내지 않은 질의에 대해 서버들이 큰 응답을 보냅니다.</translation>
    </message>
    <message>
        <source>TCP port scan</source>
        <translation>TCP 포트 스캔</translation>
    </message>
    <message>
        <source>One computer tries many ports to find a service to attack.</source>
        <translation>한 컴퓨터가 공격할 서비스를 찾기 위해 여러 포트를 시도합니다.</translation>
    </message>
    <message>
        <source>NULL scan</source>
        <translation>NULL 스캔</translation>
    </message>
    <message>
        <source>Packets without any flag, to recognize the open ports discreetly.</source>
        <translation>플래그가 전혀 없는 패킷으로 열린 포트를 은밀하게 알아냅니다.</translation>
    </message>
    <message>
        <source>FIN scan</source>
        <translation>FIN 스캔</translation>
    </message>
    <message>
        <source>Packets that close a connection that does not exist, to recognize the open ports.</source>
        <translation>존재하지 않는 연결을 닫는 패킷으로 열린 포트를 알아냅니다.</translation>
    </message>
    <message>
        <source>XMAS scan</source>
        <translation>XMAS 스캔</translation>
    </message>
    <message>
        <source>Packets with an impossible combination of flags, to recognize the open ports.</source>
        <translation>있을 수 없는 플래그 조합의 패킷으로 열린 포트를 알아냅니다.</translation>
    </message>
    <message>
        <source>UDP port scan</source>
        <translation>UDP 포트 스캔</translation>
    </message>
    <message>
        <source>One computer tries many UDP ports to find a service to attack.</source>
        <translation>한 컴퓨터가 공격할 서비스를 찾기 위해 여러 UDP 포트를 시도합니다.</translation>
    </message>
    <message>
        <source>Scan started by this computer</source>
        <translation>이 컴퓨터가 시작한 스캔</translation>
    </message>
    <message>
        <source>This computer contacts many others on a port that worms use. It may be infected.</source>
        <translation>이 컴퓨터가 웜이 사용하는 포트로 다른 여러 컴퓨터에 접속하고 있습니다. 감염되었을 수 있습니다.</translation>
    </message>
    <message>
        <source>Repeated SSH logins</source>
        <translation>반복된 SSH 로그인</translation>
    </message>
    <message>
        <source>One computer connects again and again, as when it tries passwords.</source>
        <translation>한 컴퓨터가 비밀번호를 시도할 때처럼 계속해서 접속합니다.</translation>
    </message>
    <message>
        <source>Repeated FTP logins</source>
        <translation>반복된 FTP 로그인</translation>
    </message>
    <message>
        <source>Repeated Telnet logins</source>
        <translation>반복된 Telnet 로그인</translation>
    </message>
    <message>
        <source>Repeated RDP logins</source>
        <translation>반복된 RDP 로그인</translation>
    </message>
    <message>
        <source>Repeated VNC logins</source>
        <translation>반복된 VNC 로그인</translation>
    </message>
    <message>
        <source>NTP monlist amplification</source>
        <translation>NTP monlist 증폭</translation>
    </message>
    <message>
        <source>A small request that makes an old NTP server send a large answer to a victim.</source>
        <translation>작은 요청으로 오래된 NTP 서버가 피해자에게 큰 응답을 보내게 합니다.</translation>
    </message>
    <message>
        <source>memcached amplification</source>
        <translation>memcached 증폭</translation>
    </message>
    <message>
        <source>A request to memcached over UDP, which can multiply a traffic by 50000.</source>
        <translation>UDP를 통한 memcached 요청으로, 트래픽을 50000배까지 증폭할 수 있습니다.</translation>
    </message>
    <message>
        <source>DNS amplification</source>
        <translation>DNS 증폭</translation>
    </message>
    <message>
        <source>A request of type ANY, used to send a large answer to a victim.</source>
        <translation>피해자에게 큰 응답을 보내는 데 사용되는 ANY 유형의 질의입니다.</translation>
    </message>
    <message>
        <source>DNS tunnel</source>
        <translation>DNS 터널</translation>
    </message>
    <message>
        <source>This computer sends many very long names to one domain. Data may be leaving hidden in DNS.</source>
        <translation>이 컴퓨터가 한 도메인으로 매우 긴 이름을 많이 보내고 있습니다. 데이터가 DNS에 숨겨져 유출되고 있을 수 있습니다.</translation>
    </message>
    <message>
        <source>Heartbleed</source>
        <translation>Heartbleed</translation>
    </message>
    <message>
        <source>A TLS message asks for more bytes than it sent, to read the memory of the server.</source>
        <translation>TLS 메시지가 보낸 것보다 많은 바이트를 요청하여 서버의 메모리를 읽으려고 합니다.</translation>
    </message>
    <message>
        <source>Log4Shell</source>
        <translation>Log4Shell</translation>
    </message>
    <message>
        <source>A text that makes Log4j load a program from the attacker.</source>
        <translation>Log4j가 공격자의 프로그램을 로드하게 만드는 문자열입니다.</translation>
    </message>
    <message>
        <source>Shellshock</source>
        <translation>Shellshock</translation>
    </message>
    <message>
        <source>A function definition in a header, which old versions of Bash execute.</source>
        <translation>헤더에 담긴 함수 정의로, 오래된 버전의 Bash가 이를 실행합니다.</translation>
    </message>
    <message>
        <source>Spring4Shell</source>
        <translation>Spring4Shell</translation>
    </message>
    <message>
        <source>A parameter that changes the class loader of Spring.</source>
        <translation>Spring의 클래스 로더를 변경하는 매개변수입니다.</translation>
    </message>
    <message>
        <source>Spring Cloud Function</source>
        <translation>Spring Cloud Function</translation>
    </message>
    <message>
        <source>A routing expression that Spring executes.</source>
        <translation>Spring이 실행하는 라우팅 표현식입니다.</translation>
    </message>
    <message>
        <source>Apache Struts</source>
        <translation>Apache Struts</translation>
    </message>
    <message>
        <source>An OGNL expression in a header or in an address.</source>
        <translation>헤더 또는 URL에 포함된 OGNL 표현식입니다.</translation>
    </message>
    <message>
        <source>Apache path traversal</source>
        <translation>Apache 경로 탐색</translation>
    </message>
    <message>
        <source>An encoded path that leaves the directory of the site.</source>
        <translation>사이트의 디렉터리를 벗어나는 인코딩된 경로입니다.</translation>
    </message>
    <message>
        <source>PHP-CGI argument injection</source>
        <translation>PHP-CGI 인수 주입</translation>
    </message>
    <message>
        <source>Options given to PHP through the address.</source>
        <translation>URL을 통해 PHP에 전달되는 옵션입니다.</translation>
    </message>
    <message>
        <source>PHPUnit</source>
        <translation>PHPUnit</translation>
    </message>
    <message>
        <source>A development tool left on a server, which executes the code that it receives.</source>
        <translation>서버에 남아 있는 개발 도구로, 전달받은 코드를 실행합니다.</translation>
    </message>
    <message>
        <source>Atlassian Confluence</source>
        <translation>Atlassian Confluence</translation>
    </message>
    <message>
        <source>An OGNL expression, or the creation of an administrator.</source>
        <translation>OGNL 표현식 또는 관리자 계정 생성입니다.</translation>
    </message>
    <message>
        <source>Citrix ADC</source>
        <translation>Citrix ADC</translation>
    </message>
    <message>
        <source>A path traversal on a gateway.</source>
        <translation>게이트웨이에 대한 경로 탐색입니다.</translation>
    </message>
    <message>
        <source>F5 BIG-IP</source>
        <translation>F5 BIG-IP</translation>
    </message>
    <message>
        <source>Access to the administration without a password.</source>
        <translation>비밀번호 없이 관리 기능에 접근합니다.</translation>
    </message>
    <message>
        <source>Fortinet VPN file reading</source>
        <translation>Fortinet VPN 파일 읽기</translation>
    </message>
    <message>
        <source>Reads the sessions of a VPN gateway.</source>
        <translation>VPN 게이트웨이의 세션을 읽습니다.</translation>
    </message>
    <message>
        <source>Pulse Secure file reading</source>
        <translation>Pulse Secure 파일 읽기</translation>
    </message>
    <message>
        <source>Reads any file of a VPN gateway.</source>
        <translation>VPN 게이트웨이의 임의 파일을 읽습니다.</translation>
    </message>
    <message>
        <source>ProxyShell</source>
        <translation>ProxyShell</translation>
    </message>
    <message>
        <source>Access to the internal services of Microsoft Exchange.</source>
        <translation>Microsoft Exchange의 내부 서비스에 접근합니다.</translation>
    </message>
    <message>
        <source>VMware vCenter upload</source>
        <translation>VMware vCenter 업로드</translation>
    </message>
    <message>
        <source>Sends a program to the server.</source>
        <translation>서버로 프로그램을 보냅니다.</translation>
    </message>
    <message>
        <source>Oracle WebLogic</source>
        <translation>Oracle WebLogic</translation>
    </message>
    <message>
        <source>Reaches the administration console without a password.</source>
        <translation>비밀번호 없이 관리 콘솔에 접근합니다.</translation>
    </message>
    <message>
        <source>Drupalgeddon 2</source>
        <translation>Drupalgeddon 2</translation>
    </message>
    <message>
        <source>A form field that Drupal executes.</source>
        <translation>Drupal이 실행하는 양식 필드입니다.</translation>
    </message>
    <message>
        <source>ThinkPHP</source>
        <translation>ThinkPHP</translation>
    </message>
    <message>
        <source>Calls a function of PHP through the address.</source>
        <translation>URL을 통해 PHP 함수를 호출합니다.</translation>
    </message>
    <message>
        <source>GPON router</source>
        <translation>GPON 라우터</translation>
    </message>
    <message>
        <source>Commands sent to a home router.</source>
        <translation>가정용 라우터로 전송되는 명령입니다.</translation>
    </message>
    <message>
        <source>D-Link HNAP</source>
        <translation>D-Link HNAP</translation>
    </message>
    <message>
        <source>Realtek SDK</source>
        <translation>Realtek SDK</translation>
    </message>
    <message>
        <source>Commands sent to a router through UPnP.</source>
        <translation>UPnP를 통해 라우터로 전송되는 명령입니다.</translation>
    </message>
    <message>
        <source>Huawei HG532</source>
        <translation>Huawei HG532</translation>
    </message>
    <message>
        <source>Commands sent to a router through its update service.</source>
        <translation>업데이트 서비스를 통해 라우터로 전송되는 명령입니다.</translation>
    </message>
    <message>
        <source>Elasticsearch script</source>
        <translation>Elasticsearch 스크립트</translation>
    </message>
    <message>
        <source>A script that leaves its sandbox.</source>
        <translation>샌드박스를 벗어나는 스크립트입니다.</translation>
    </message>
    <message>
        <source>Jenkins file reading</source>
        <translation>Jenkins 파일 읽기</translation>
    </message>
    <message>
        <source>Reads the files of the server through the command line interface.</source>
        <translation>명령줄 인터페이스를 통해 서버의 파일을 읽습니다.</translation>
    </message>
    <message>
        <source>TeamCity authentication bypass</source>
        <translation>TeamCity 인증 우회</translation>
    </message>
    <message>
        <source>Creates an administrator without a password.</source>
        <translation>비밀번호 없이 관리자를 생성합니다.</translation>
    </message>
    <message>
        <source>ScreenConnect setup</source>
        <translation>ScreenConnect 초기 설정</translation>
    </message>
    <message>
        <source>Starts the first configuration again to create an administrator.</source>
        <translation>초기 구성을 다시 시작하여 관리자를 생성합니다.</translation>
    </message>
    <message>
        <source>PAN-OS GlobalProtect</source>
        <translation>PAN-OS GlobalProtect</translation>
    </message>
    <message>
        <source>A session name that becomes a command.</source>
        <translation>명령으로 실행되는 세션 이름입니다.</translation>
    </message>
    <message>
        <source>Apache ActiveMQ</source>
        <translation>Apache ActiveMQ</translation>
    </message>
    <message>
        <source>A message that loads a configuration from the attacker.</source>
        <translation>공격자의 구성을 로드하게 하는 메시지입니다.</translation>
    </message>
    <message>
        <source>MOVEit Transfer</source>
        <translation>MOVEit Transfer</translation>
    </message>
    <message>
        <source>A forged header that reaches the database.</source>
        <translation>데이터베이스까지 도달하는 위조된 헤더입니다.</translation>
    </message>
    <message>
        <source>Command in an address</source>
        <translation>URL에 포함된 명령</translation>
    </message>
    <message>
        <source>A shell command hidden in the address of a page.</source>
        <translation>페이지 URL에 숨겨진 셸 명령입니다.</translation>
    </message>
    <message>
        <source>Path traversal</source>
        <translation>경로 탐색</translation>
    </message>
    <message>
        <source>An address that tries to leave the directory of the site.</source>
        <translation>사이트의 디렉터리를 벗어나려는 URL입니다.</translation>
    </message>
    <message>
        <source>SQL injection</source>
        <translation>SQL 주입</translation>
    </message>
    <message>
        <source>A database request hidden in the address of a page.</source>
        <translation>페이지 URL에 숨겨진 데이터베이스 쿼리입니다.</translation>
    </message>
    <message>
        <source>EternalBlue</source>
        <translation>EternalBlue</translation>
    </message>
    <message>
        <source>An obsolete SMBv1 transaction, as used by WannaCry.</source>
        <translation>WannaCry가 사용한 것과 같은 구식 SMBv1 트랜잭션입니다.</translation>
    </message>
    <message>
        <source>SMBv1 transaction session setup</source>
        <translation>SMBv1 트랜잭션 세션 설정</translation>
    </message>
    <message>
        <source>The message by which the DoublePulsar implant is contacted.</source>
        <translation>DoublePulsar 임플란트와 통신하는 데 사용되는 메시지입니다.</translation>
    </message>
    <message>
        <source>SMBGhost</source>
        <translation>SMBGhost</translation>
    </message>
    <message>
        <source>A compressed SMB message, which can overflow the memory of Windows 10.</source>
        <translation>압축된 SMB 메시지로, Windows 10의 메모리 오버플로를 일으킬 수 있습니다.</translation>
    </message>
    <message>
        <source>BlueKeep</source>
        <translation>BlueKeep</translation>
    </message>
    <message>
        <source>A reserved channel opened too early in a remote desktop session.</source>
        <translation>원격 데스크톱 세션에서 예약된 채널이 너무 일찍 열렸습니다.</translation>
    </message>
    <message>
        <source>SQL Slammer</source>
        <translation>SQL Slammer</translation>
    </message>
    <message>
        <source>The worm that spreads through SQL Server Resolution.</source>
        <translation>SQL Server Resolution을 통해 확산되는 웜입니다.</translation>
    </message>
    <message>
        <source>Redis takeover</source>
        <translation>Redis 장악</translation>
    </message>
    <message>
        <source>Changes the files of Redis to write a program on the computer.</source>
        <translation>Redis의 파일을 변경하여 컴퓨터에 프로그램을 기록합니다.</translation>
    </message>
    <message>
        <source>vsftpd back door</source>
        <translation>vsftpd 백도어</translation>
    </message>
    <message>
        <source>The user name that opens a hidden access in a modified version of vsftpd.</source>
        <translation>변조된 버전의 vsftpd에서 숨겨진 접근 경로를 여는 사용자 이름입니다.</translation>
    </message>
    <message>
        <source>ProFTPD copy</source>
        <translation>ProFTPD 복사</translation>
    </message>
    <message>
        <source>Copies files without a password.</source>
        <translation>비밀번호 없이 파일을 복사합니다.</translation>
    </message>
    <message>
        <source>libssh authentication bypass</source>
        <translation>libssh 인증 우회</translation>
    </message>
    <message>
        <source>The client announces that it is already authenticated.</source>
        <translation>클라이언트가 이미 인증되었다고 알립니다.</translation>
    </message>
    <message>
        <source>Docker without a password</source>
        <translation>비밀번호 없는 Docker</translation>
    </message>
    <message>
        <source>Creates a container through the unprotected interface of Docker.</source>
        <translation>보호되지 않은 Docker 인터페이스를 통해 컨테이너를 생성합니다.</translation>
    </message>
</context>
<context>
    <name>netguard::ComputerPage</name>
    <message>
        <source>Computer</source>
        <translation>컴퓨터</translation>
    </message>
    <message>
        <source>Resistance of the system to attacks by the network and by USB. Every correction can be undone.</source>
        <translation>네트워크 및 USB를 통한 공격에 대한 시스템의 방어력입니다. 모든 수정은 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>다시 검사</translation>
    </message>
    <message>
        <source>Network</source>
        <translation>네트워크</translation>
    </message>
    <message>
        <source>USB</source>
        <translation>USB</translation>
    </message>
    <message>
        <source>%1 of %2 controls succeed</source>
        <translation>검사 %2개 중 %1개 통과</translation>
    </message>
    <message>
        <source>Current state: %1</source>
        <translation>현재 상태: %1</translation>
    </message>
    <message>
        <source>Correction: %1</source>
        <translation>수정 내용: %1</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>되돌리기</translation>
    </message>
    <message>
        <source>Correct…</source>
        <translation>수정…</translation>
    </message>
    <message>
        <source>Correct</source>
        <translation>수정</translation>
    </message>
    <message>
        <source>This file will be created: %1</source>
        <translation>다음 파일이 생성됩니다: %1</translation>
    </message>
</context>
<context>
    <name>netguard::DashboardPage</name>
    <message>
        <source>Dashboard</source>
        <translation>대시보드</translation>
    </message>
    <message>
        <source>Protection and traffic of this computer in real time.</source>
        <translation>이 컴퓨터의 보호 상태와 트래픽을 실시간으로 보여 줍니다.</translation>
    </message>
    <message>
        <source>Reachable ports</source>
        <translation>접근 가능한 포트</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>차단된 통신</translation>
    </message>
    <message>
        <source>Attacks in 24 hours</source>
        <translation>24시간 내 공격</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>취약점</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>트래픽</translation>
    </message>
    <message>
        <source>Latest blocked flows</source>
        <translation>최근 차단된 통신</translation>
    </message>
    <message>
        <source>Open a flow to accept it, to refuse it or to examine it.</source>
        <translation>통신을 열어 허용하거나 거부하거나 자세히 살펴보세요.</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>세부 정보</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>방화벽 비활성화</translation>
    </message>
    <message>
        <source>Activate the firewall</source>
        <translation>방화벽 활성화</translation>
    </message>
    <message>
        <source>%1 deserve your attention</source>
        <translation>%1개 주의 필요</translation>
    </message>
    <message>
        <source>No sensitive service</source>
        <translation>민감한 서비스 없음</translation>
    </message>
    <message>
        <source>%1 incoming, %2 outgoing</source>
        <translation>수신 %1, 발신 %2</translation>
    </message>
    <message>
        <source>See the details</source>
        <translation>세부 정보 보기</translation>
    </message>
    <message>
        <source>Nothing suspicious</source>
        <translation>의심스러운 항목 없음</translation>
    </message>
    <message>
        <source>Not updated yet</source>
        <translation>아직 업데이트되지 않음</translation>
    </message>
    <message>
        <source>%1 used by attackers</source>
        <translation>%1개가 공격에 악용됨</translation>
    </message>
    <message>
        <source>%1 can be corrected now</source>
        <translation>%1개 지금 수정 가능</translation>
    </message>
    <message>
        <source>Not protected</source>
        <translation>보호되지 않음</translation>
    </message>
    <message>
        <source>The service is not running.</source>
        <translation>서비스가 실행되고 있지 않습니다.</translation>
    </message>
    <message>
        <source>Reading the state…</source>
        <translation>상태를 읽는 중…</translation>
    </message>
    <message>
        <source>The traffic is not observed</source>
        <translation>트래픽이 관찰되지 않습니다</translation>
    </message>
    <message>
        <source>The firewall is not active</source>
        <translation>방화벽이 활성화되어 있지 않습니다</translation>
    </message>
    <message>
        <source>The traffic is observed, but nothing is blocked.</source>
        <translation>트래픽은 관찰되지만 아무것도 차단되지 않습니다.</translation>
    </message>
    <message>
        <source>Attacks were detected today</source>
        <translation>오늘 공격이 감지되었습니다</translation>
    </message>
    <message>
        <source>Read the page &quot;Threats&quot;.</source>
        <translation>&quot;위협&quot; 페이지를 확인하십시오.</translation>
    </message>
    <message>
        <source>Blocked flows wait for your decision</source>
        <translation>차단된 연결이 결정을 기다리고 있습니다</translation>
    </message>
    <message>
        <source>Protected by another configuration</source>
        <translation>다른 구성으로 보호됨</translation>
    </message>
    <message>
        <source>%1 already filters on this computer. Its own rules apply.</source>
        <translation>이 컴퓨터에서는 이미 %1이(가) 필터링하고 있습니다. 해당 규칙이 적용됩니다.</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>감사 모드</translation>
    </message>
    <message>
        <source>The refused flows are recorded, but accepted.</source>
        <translation>거부 대상 연결은 기록되지만 허용됩니다.</translation>
    </message>
    <message>
        <source>The network is protected</source>
        <translation>네트워크가 보호되고 있습니다</translation>
    </message>
    <message>
        <source>The firewall is active, with %1.</source>
        <translation>방화벽이 %1(으)로 활성화되어 있습니다.</translation>
    </message>
</context>
<context>
    <name>netguard::FirewallDialog</name>
    <message>
        <source>Activate the firewall</source>
        <translation>방화벽 활성화</translation>
    </message>
    <message>
        <source>The connections that other computers start will be refused, except those of the services that you keep below. What you start yourself continues to work.</source>
        <translation>다른 컴퓨터가 시작하는 연결은 아래에서 유지하도록 선택한 서비스를 제외하고 거부됩니다. 직접 시작하는 연결은 계속 작동합니다.</translation>
    </message>
    <message>
        <source>Services that stay reachable</source>
        <translation>계속 접근을 허용할 서비스</translation>
    </message>
    <message>
        <source>Reading the ports…</source>
        <translation>포트 읽는 중…</translation>
    </message>
    <message>
        <source>Engine: %1. You will have %2 seconds to confirm that everything works. Without an answer, the firewall is undone.</source>
        <translation>엔진: %1. %2초 안에 모든 것이 정상적으로 작동하는지 확인해야 합니다. 응답이 없으면 방화벽이 이전 상태로 되돌아갑니다.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>활성화</translation>
    </message>
    <message>
        <source>No program waits for connections from the network.</source>
        <translation>네트워크 연결을 기다리는 프로그램이 없습니다.</translation>
    </message>
</context>
<context>
    <name>netguard::FlowDialog</name>
    <message>
        <source>Blocked flow</source>
        <translation>차단된 통신</translation>
    </message>
    <message>
        <source>%1 wants to reach %2 on this computer</source>
        <translation>%1에서 이 컴퓨터의 %2에 연결하려고 합니다</translation>
    </message>
    <message>
        <source>This computer wants to reach %2 on %1</source>
        <translation>이 컴퓨터에서 %1의 %2에 연결하려고 합니다</translation>
    </message>
    <message>
        <source>%3 wants to reach %2 on %1</source>
        <translation>%3에서 %1의 %2에 연결하려고 합니다</translation>
    </message>
    <message>
        <source>Risk: %1</source>
        <translation>위험도: %1</translation>
    </message>
    <message>
        <source>Your decision applies to</source>
        <translation>결정 적용 대상</translation>
    </message>
    <message>
        <source>only this remote computer (%1)</source>
        <translation>이 원격 컴퓨터만 (%1)</translation>
    </message>
    <message>
        <source>only this service (%1)</source>
        <translation>이 서비스만 (%1)</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>항상</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>서비스를 다시 시작할 때까지</translation>
    </message>
    <message>
        <source>For 10 minutes</source>
        <translation>10분 동안</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1시간 동안</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>하루 동안</translation>
    </message>
    <message>
        <source>Refuse and block</source>
        <translation>거부 및 차단</translation>
    </message>
    <message>
        <source>OK, I accept it</source>
        <translation>허용합니다</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Highest layer</source>
        <translation>최상위 계층</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>출발지</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>목적지</translation>
    </message>
    <message>
        <source>Name of the remote computer</source>
        <translation>원격 컴퓨터 이름</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>알 수 없음</translation>
    </message>
    <message>
        <source>System of the remote computer</source>
        <translation>원격 컴퓨터의 시스템</translation>
    </message>
    <message>
        <source>probably %1 (%2)</source>
        <translation>%1(으)로 추정 (%2)</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>프로그램</translation>
    </message>
    <message>
        <source>unknown, it already ended</source>
        <translation>알 수 없음, 이미 종료됨</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>계정</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>인터페이스</translation>
    </message>
    <message>
        <source>Attempts</source>
        <translation>시도 횟수</translation>
    </message>
    <message>
        <source>%1, the last one at %2</source>
        <translation>%1회, 마지막 시도: %2</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>감사 모드</translation>
    </message>
    <message>
        <source>this flow was recorded, but not blocked</source>
        <translation>이 통신은 기록되었지만 차단되지 않았습니다</translation>
    </message>
    <message>
        <source>This engine only gives the header of the packet.</source>
        <translation>이 엔진은 패킷의 헤더만 제공합니다.</translation>
    </message>
    <message>
        <source>Less information</source>
        <translation>간단히 보기</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>자세히 보기</translation>
    </message>
</context>
<context>
    <name>netguard::FlowTable</name>
    <message>
        <source>Direction</source>
        <translation>방향</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>원격 컴퓨터</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>이름</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>서비스</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>프로그램</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>횟수</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>위험도</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>마지막 시간</translation>
    </message>
    <message>
        <source>Decision</source>
        <translation>판정</translation>
    </message>
    <message>
        <source>No blocked flow.</source>
        <translation>차단된 통신이 없습니다.</translation>
    </message>
</context>
<context>
    <name>netguard::HistoryPage</name>
    <message>
        <source>History</source>
        <translation>내역</translation>
    </message>
    <message>
        <source>Every change of the protection, with its author.</source>
        <translation>보호 설정의 모든 변경 사항과 변경한 사용자입니다.</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>검색</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>시간</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>이벤트</translation>
    </message>
    <message>
        <source>Subject</source>
        <translation>대상</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>변경한 사용자</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>세부 정보</translation>
    </message>
    <message>
        <source>Nothing happened yet.</source>
        <translation>아직 내역이 없습니다.</translation>
    </message>
    <message>
        <source>Older events</source>
        <translation>이전 이벤트</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>서비스</translation>
    </message>
</context>
<context>
    <name>netguard::KnockDialog</name>
    <message>
        <source>Enabled</source>
        <translation>사용</translation>
    </message>
    <message>
        <source>Edit the sequence</source>
        <translation>시퀀스 편집</translation>
    </message>
    <message>
        <source>Add a sequence</source>
        <translation>시퀀스 추가</translation>
    </message>
    <message>
        <source>Recognition</source>
        <translation>인식 방법</translation>
    </message>
    <message>
        <source>Sequence of ports</source>
        <translation>포트 시퀀스</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>서명된 패킷</translation>
    </message>
    <message>
        <source>Random</source>
        <translation>임의 생성</translation>
    </message>
    <message>
        <source> seconds</source>
        <translation> 초</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>이름</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>방식</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>단계</translation>
    </message>
    <message>
        <source>Maximum duration</source>
        <translation>최대 시간</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>키</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>동작</translation>
    </message>
    <message>
        <source>None</source>
        <translation>없음</translation>
    </message>
    <message>
        <source>None. For example /usr/local/sbin/my-script</source>
        <translation>없음. 예: /usr/local/sbin/my-script</translation>
    </message>
    <message>
        <source>Port to open for the sender</source>
        <translation>발신자에게 열어 줄 포트</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Open during</source>
        <translation>열어 두는 시간</translation>
    </message>
    <message>
        <source>Program to start</source>
        <translation>시작할 프로그램</translation>
    </message>
    <message>
        <source>Arguments</source>
        <translation>인수</translation>
    </message>
    <message>
        <source>With the account</source>
        <translation>실행 계정</translation>
    </message>
    <message>
        <source>The program and its directories must belong to root. It starts without a shell, and receives the address of the sender in the variable KNOCK_SOURCE.</source>
        <translation>프로그램과 해당 디렉터리는 root 소유여야 합니다. 프로그램은 셸 없이 시작되며, KNOCK_SOURCE 변수로 발신자의 주소를 전달받습니다.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <source>One UDP port. Copy the key in a private file of the other computer, then run: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. Both clocks must agree.</source>
        <translation>UDP 포트 하나를 사용합니다. 키를 다른 컴퓨터의 비공개 파일에 복사한 후 다음을 실행하세요: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. 두 컴퓨터의 시계가 일치해야 합니다.</translation>
    </message>
    <message>
        <source>Between 3 and 10 ports, not in order. From the other computer: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</source>
        <translation>순서대로 나열되지 않은 포트 3~10개를 사용합니다. 다른 컴퓨터에서 실행: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</translation>
    </message>
</context>
<context>
    <name>netguard::KnockPage</name>
    <message>
        <source>Port knocking</source>
        <translation>포트 노킹</translation>
    </message>
    <message>
        <source>A secret sequence of packets opens a port for its sender, or starts a program. Somebody who observes the network can repeat a sequence. A signed packet has no such weakness. In both cases, keep the usual authentication of the service.</source>
        <translation>비밀 패킷 시퀀스로 발신자에게 포트를 열어 주거나 프로그램을 시작합니다. 네트워크를 엿보는 사람은 시퀀스를 그대로 재현할 수 있지만, 서명된 패킷에는 이러한 약점이 없습니다. 어느 경우든 서비스의 기존 인증은 유지하세요.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>이름</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>방식</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>단계</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>동작</translation>
    </message>
    <message>
        <source>Last use</source>
        <translation>마지막 사용</translation>
    </message>
    <message>
        <source>State</source>
        <translation>상태</translation>
    </message>
    <message>
        <source>No sequence. Reading them needs the rights of an administrator.</source>
        <translation>시퀀스가 없습니다. 시퀀스를 읽으려면 관리자 권한이 필요합니다.</translation>
    </message>
    <message>
        <source>Show the sequences</source>
        <translation>시퀀스 표시</translation>
    </message>
    <message>
        <source>Add a sequence…</source>
        <translation>시퀀스 추가…</translation>
    </message>
    <message>
        <source>Edit…</source>
        <translation>편집…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>삭제</translation>
    </message>
    <message>
        <source>Opens %1 %2 for %3 seconds</source>
        <translation>%1 %2을(를) %3초 동안 열기</translation>
    </message>
    <message>
        <source>Starts %1</source>
        <translation>%1 시작</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>서명된 패킷</translation>
    </message>
    <message>
        <source>Sequence</source>
        <translation>시퀀스</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>사용</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>사용 안 함</translation>
    </message>
</context>
<context>
    <name>netguard::MainWindow</name>
    <message>
        <source>NetworkGuard Manager</source>
        <translation>NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Dashboard</source>
        <translation>대시보드</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>트래픽</translation>
    </message>
    <message>
        <source>Ports</source>
        <translation>포트</translation>
    </message>
    <message>
        <source>Rules</source>
        <translation>규칙</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>위협</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>포트 노킹</translation>
    </message>
    <message>
        <source>Computer</source>
        <translation>컴퓨터</translation>
    </message>
    <message>
        <source>History</source>
        <translation>내역</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>설정</translation>
    </message>
    <message>
        <source>Navigation</source>
        <translation>탐색</translation>
    </message>
    <message>
        <source>About</source>
        <translation>정보</translation>
    </message>
    <message>
        <source>Version, license and project page</source>
        <translation>버전, 라이선스 및 프로젝트 페이지</translation>
    </message>
    <message>
        <source>The service is not running: the traffic is not observed, and nothing can be changed.</source>
        <translation>서비스가 실행되고 있지 않습니다. 트래픽이 관찰되지 않으며 아무것도 변경할 수 없습니다.</translation>
    </message>
    <message>
        <source>Start the service</source>
        <translation>서비스 시작</translation>
    </message>
    <message>
        <source>Keep the firewall</source>
        <translation>방화벽 유지</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>방화벽 비활성화</translation>
    </message>
    <message>
        <source>Every service of this computer will be reachable from the network, and the blacklist will have no effect. Disable the firewall?</source>
        <translation>이 컴퓨터의 모든 서비스에 네트워크에서 접근할 수 있게 되며 블랙리스트도 적용되지 않습니다. 방화벽을 비활성화하시겠습니까?</translation>
    </message>
    <message>
        <source>The firewall is active. Verify that your connections still work. Without a confirmation, it is undone in %1 seconds.</source>
        <translation>방화벽이 활성화되었습니다. 연결이 계속 작동하는지 확인하세요. 확인하지 않으면 %1초 후에 이전 상태로 되돌아갑니다.</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>서비스를 시작할 수 없습니다.</translation>
    </message>
</context>
<context>
    <name>netguard::PortsPage</name>
    <message>
        <source>Ports</source>
        <translation>포트</translation>
    </message>
    <message>
        <source>Programs that wait for connections, and what another computer can reach. The measure connects to each port from an isolated network of this computer, through the firewall. It cannot see what your router blocks.</source>
        <translation>연결을 기다리는 프로그램과 다른 컴퓨터에서 접근할 수 있는 항목입니다. 측정 시 이 컴퓨터의 격리된 네트워크에서 방화벽을 거쳐 각 포트에 연결합니다. 라우터가 차단하는 항목은 확인할 수 없습니다.</translation>
    </message>
    <message>
        <source>Measure from outside</source>
        <translation>외부에서 측정</translation>
    </message>
    <message>
        <source>Also show the ports of this computer only</source>
        <translation>이 컴퓨터 전용 포트도 표시</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>포트</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>서비스</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>주소</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>프로그램</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>계정</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>방화벽</translation>
    </message>
    <message>
        <source>Seen from outside</source>
        <translation>외부에서 본 상태</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>위험도</translation>
    </message>
    <message>
        <source>Advice</source>
        <translation>권장 사항</translation>
    </message>
    <message>
        <source>No port waits for connections from the network.</source>
        <translation>네트워크 연결을 기다리는 포트가 없습니다.</translation>
    </message>
    <message>
        <source>Measuring…</source>
        <translation>측정 중…</translation>
    </message>
    <message>
        <source>Last measure: %1</source>
        <translation>마지막 측정: %1</translation>
    </message>
    <message>
        <source>Not measured since the service started</source>
        <translation>서비스 시작 후 측정하지 않음</translation>
    </message>
</context>
<context>
    <name>netguard::RuleDialog</name>
    <message>
        <source>Add a rule</source>
        <translation>규칙 추가</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>항상</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>서비스를 다시 시작할 때까지</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1시간 동안</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>하루 동안</translation>
    </message>
    <message>
        <source>Any. For example 192.0.2.0/24 or 2001:db8::1</source>
        <translation>모두. 예: 192.0.2.0/24 또는 2001:db8::1</translation>
    </message>
    <message>
        <source>Any. For example 443 or 8000-8010</source>
        <translation>모두. 예: 443 또는 8000-8010</translation>
    </message>
    <message>
        <source>Any. For example eth0</source>
        <translation>모두. 예: eth0</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>모두</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>동작</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>방향</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>원격 컴퓨터</translation>
    </message>
    <message>
        <source>Destination port</source>
        <translation>목적지 포트</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>인터페이스</translation>
    </message>
    <message>
        <source>Local account</source>
        <translation>로컬 계정</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>유효 기간</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>설명</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>추가</translation>
    </message>
</context>
<context>
    <name>netguard::RulesPage</name>
    <message>
        <source>Rules</source>
        <translation>규칙</translation>
    </message>
    <message>
        <source>What the firewall accepts and refuses. The blacklist has priority over the whitelist.</source>
        <translation>방화벽이 허용하고 거부하는 항목입니다. 블랙리스트가 화이트리스트보다 우선합니다.</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>방화벽</translation>
    </message>
    <message>
        <source>Incoming flows without a rule</source>
        <translation>규칙이 없는 수신 통신</translation>
    </message>
    <message>
        <source>Outgoing flows without a rule</source>
        <translation>규칙이 없는 발신 통신</translation>
    </message>
    <message>
        <source>Block the refused flows</source>
        <translation>거부된 통신 차단</translation>
    </message>
    <message>
        <source>Audit: record them without blocking</source>
        <translation>감사: 차단하지 않고 기록</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>모드</translation>
    </message>
    <message>
        <source>Answer to ping</source>
        <translation>ping에 응답</translation>
    </message>
    <message>
        <source>Discover printers and devices of the local network (mDNS, SSDP)</source>
        <translation>로컬 네트워크의 프린터 및 장치 검색(mDNS, SSDP)</translation>
    </message>
    <message>
        <source>Filtering engine</source>
        <translation>필터링 엔진</translation>
    </message>
    <message>
        <source>Technique that applies the rules. A missing engine is installed when you choose it. The rules move to the new engine without any unprotected moment.</source>
        <translation>규칙을 적용하는 기술입니다. 설치되지 않은 엔진은 선택하면 설치됩니다. 규칙은 보호가 중단되는 순간 없이 새 엔진으로 옮겨집니다.</translation>
    </message>
    <message>
        <source>Show the generated configuration</source>
        <translation>생성된 구성 표시</translation>
    </message>
    <message>
        <source>Generated configuration</source>
        <translation>생성된 구성</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>방향</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>원격 컴퓨터</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>포트</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>유효 기간</translation>
    </message>
    <message>
        <source>Origin</source>
        <translation>생성 경로</translation>
    </message>
    <message>
        <source>State</source>
        <translation>상태</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>설명</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>화이트리스트</translation>
    </message>
    <message>
        <source>No rule. The connections that you start yourself always work.</source>
        <translation>규칙이 없습니다. 직접 시작하는 연결은 항상 작동합니다.</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>블랙리스트</translation>
    </message>
    <message>
        <source>Nothing is explicitly refused.</source>
        <translation>명시적으로 거부된 항목이 없습니다.</translation>
    </message>
    <message>
        <source>Add a rule…</source>
        <translation>규칙 추가…</translation>
    </message>
    <message>
        <source>Enable or disable</source>
        <translation>사용 또는 사용 안 함</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>삭제</translation>
    </message>
    <message>
        <source>The firewall is active.</source>
        <translation>방화벽이 활성화되어 있습니다.</translation>
    </message>
    <message>
        <source>The firewall is not active. The rules are ready, but they have no effect.</source>
        <translation>방화벽이 활성화되어 있지 않습니다. 규칙은 준비되어 있지만 적용되지 않습니다.</translation>
    </message>
    <message>
        <source>Disable</source>
        <translation>비활성화</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>활성화</translation>
    </message>
    <message>
        <source>recommended here</source>
        <translation>이 시스템에 권장</translation>
    </message>
    <message>
        <source>already active</source>
        <translation>이미 사용 중</translation>
    </message>
    <message>
        <source>installing…</source>
        <translation>설치 중…</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>설치됨</translation>
    </message>
    <message>
        <source>installed when you choose it</source>
        <translation>선택하면 설치됨</translation>
    </message>
    <message>
        <source>not available</source>
        <translation>사용할 수 없음</translation>
    </message>
    <message>
        <source>Install %1</source>
        <translation>%1 설치</translation>
    </message>
    <message>
        <source>%1 is not installed. Install its package now with the package manager of the system?</source>
        <translation>%1이(가) 설치되어 있지 않습니다. 지금 시스템의 패키지 관리자로 해당 패키지를 설치하시겠습니까?</translation>
    </message>
    <message>
        <source>Until %1</source>
        <translation>%1까지</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>모두</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>사용</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>사용 안 함</translation>
    </message>
</context>
<context>
    <name>netguard::SettingsPage</name>
    <message>
        <source>Settings</source>
        <translation>설정</translation>
    </message>
    <message>
        <source>Observation, updates, SSH notice and appearance.</source>
        <translation>관찰, 업데이트, SSH 안내문 및 모양을 설정합니다.</translation>
    </message>
    <message>
        <source>Some settings were changed.</source>
        <translation>변경된 설정이 있습니다.</translation>
    </message>
    <message>
        <source>Cancel the changes</source>
        <translation>변경 취소</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <source>Observation and defense</source>
        <translation>관찰 및 방어</translation>
    </message>
    <message>
        <source>Examine the content of the unencrypted connections</source>
        <translation>암호화되지 않은 연결의 내용 검사</translation>
    </message>
    <message>
        <source>Recognizes the attacks against web servers and other services. Nothing is recorded except the attacks.</source>
        <translation>웹 서버 및 기타 서비스에 대한 공격을 인식합니다. 공격 외에는 아무것도 기록하지 않습니다.</translation>
    </message>
    <message>
        <source>Look up the names of the remote computers</source>
        <translation>원격 컴퓨터의 이름 조회</translation>
    </message>
    <message>
        <source>The name server of the network receives these questions</source>
        <translation>이 질의는 네트워크의 네임 서버로 전송됩니다</translation>
    </message>
    <message>
        <source>Record the accesses in both directions</source>
        <translation>양방향 접근 기록</translation>
    </message>
    <message>
        <source>Also written in /var/log/networkguard-manager/access.log</source>
        <translation>/var/log/networkguard-manager/access.log에도 기록됩니다</translation>
    </message>
    <message>
        <source>Keep the history during</source>
        <translation>내역 보관 기간</translation>
    </message>
    <message>
        <source> days</source>
        <translation> 일</translation>
    </message>
    <message>
        <source>Block the source of a serious attack during</source>
        <translation>심각한 공격의 출발지 차단 시간</translation>
    </message>
    <message>
        <source> minutes</source>
        <translation> 분</translation>
    </message>
    <message>
        <source>Never</source>
        <translation>없음</translation>
    </message>
    <message>
        <source>Only an address that completed a connection is blocked, because the others can be forged. The router and the name servers are never blocked.</source>
        <translation>연결을 완료한 주소만 차단됩니다. 그 외의 주소는 위조되었을 수 있기 때문입니다. 라우터와 네임 서버는 절대 차단되지 않습니다.</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>취약점</translation>
    </message>
    <message>
        <source>Sources: CISA for the attacks in progress, FIRST for the probabilities, and OSV or the package manager for your packages.</source>
        <translation>출처: 진행 중인 공격은 CISA, 확률은 FIRST, 패키지 정보는 OSV 또는 패키지 관리자에서 가져옵니다.</translation>
    </message>
    <message>
        <source>Update every</source>
        <translation>업데이트 주기</translation>
    </message>
    <message>
        <source> hours</source>
        <translation> 시간</translation>
    </message>
    <message>
        <source>Compare the installed packages with the vulnerabilities</source>
        <translation>설치된 패키지를 취약점 정보와 비교</translation>
    </message>
    <message>
        <source>On Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the network packages are sent to osv.dev</source>
        <translation>Debian, Ubuntu, Mint, Rocky 및 Alma에서는 네트워크 패키지의 이름과 버전이 osv.dev로 전송됩니다</translation>
    </message>
    <message>
        <source>SSH notice</source>
        <translation>SSH 안내문</translation>
    </message>
    <message>
        <source>Tells the people who connect that this computer is monitored and protected in real time. The notice disappears when the service stops, so it stays true.</source>
        <translation>이 컴퓨터가 실시간으로 관찰되고 보호된다는 사실을 접속하는 사람에게 알립니다. 서비스가 중지되면 안내문도 사라지므로 내용은 항상 사실과 일치합니다.</translation>
    </message>
    <message>
        <source>Show the notice</source>
        <translation>안내문 표시</translation>
    </message>
    <message>
        <source>Before the login</source>
        <translation>로그인 전</translation>
    </message>
    <message>
        <source>After the login</source>
        <translation>로그인 후</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>언어</translation>
    </message>
    <message>
        <source>Like the system</source>
        <translation>시스템 설정 사용</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>밝게</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>어둡게</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>테마</translation>
    </message>
    <message>
        <source>Notify me of the events</source>
        <translation>이벤트 알림 받기</translation>
    </message>
    <message>
        <source>Open a window for each new blocked flow</source>
        <translation>새로운 통신이 차단될 때마다 창 열기</translation>
    </message>
    <message>
        <source>Keep running in the tray when the window is closed</source>
        <translation>창을 닫아도 트레이에서 계속 실행</translation>
    </message>
    <message>
        <source>Start the tray icon when I log in</source>
        <translation>로그인할 때 트레이 아이콘 시작</translation>
    </message>
    <message>
        <source>Without it, nobody asks you about a blocked flow until you open this window. It stays blocked.</source>
        <translation>이 옵션을 끄면 이 창을 열 때까지 차단된 통신에 대해 묻지 않습니다. 해당 통신은 차단된 상태로 유지됩니다.</translation>
    </message>
    <message>
        <source>The settings are saved.</source>
        <translation>설정이 저장되었습니다.</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>모양</translation>
    </message>
</context>
<context>
    <name>netguard::Texts</name>
    <message>
        <source>Information</source>
        <translation>정보</translation>
    </message>
    <message>
        <source>Low</source>
        <translation>낮음</translation>
    </message>
    <message>
        <source>Medium</source>
        <translation>보통</translation>
    </message>
    <message>
        <source>High</source>
        <translation>높음</translation>
    </message>
    <message>
        <source>Critical</source>
        <translation>심각</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>알 수 없음</translation>
    </message>
    <message>
        <source>low confidence</source>
        <translation>신뢰도 낮음</translation>
    </message>
    <message>
        <source>medium confidence</source>
        <translation>신뢰도 보통</translation>
    </message>
    <message>
        <source>high confidence</source>
        <translation>신뢰도 높음</translation>
    </message>
    <message>
        <source>To decide</source>
        <translation>결정 대기</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>화이트리스트</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>블랙리스트</translation>
    </message>
    <message>
        <source>Allow</source>
        <translation>허용</translation>
    </message>
    <message>
        <source>Block silently</source>
        <translation>응답 없이 차단</translation>
    </message>
    <message>
        <source>Refuse with an answer</source>
        <translation>응답 후 거부</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>수신</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>발신</translation>
    </message>
    <message>
        <source>Permanent</source>
        <translation>영구</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>서비스를 다시 시작할 때까지</translation>
    </message>
    <message>
        <source>Temporary</source>
        <translation>임시</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>열림</translation>
    </message>
    <message>
        <source>Closed</source>
        <translation>닫힘</translation>
    </message>
    <message>
        <source>Filtered</source>
        <translation>필터링됨</translation>
    </message>
    <message>
        <source>Not measured</source>
        <translation>측정 안 됨</translation>
    </message>
    <message>
        <source>Protected</source>
        <translation>보호됨</translation>
    </message>
    <message>
        <source>To improve</source>
        <translation>개선 필요</translation>
    </message>
    <message>
        <source>Vulnerable</source>
        <translation>취약함</translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation>알 수 없음</translation>
    </message>
    <message>
        <source>Not concerned</source>
        <translation>해당 없음</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>모두</translation>
    </message>
    <message>
        <source>Other</source>
        <translation>기타</translation>
    </message>
    <message>
        <source>IPv4 and IPv6</source>
        <translation>IPv4 및 IPv6</translation>
    </message>
    <message>
        <source>Established</source>
        <translation>연결됨</translation>
    </message>
    <message>
        <source>Connecting</source>
        <translation>연결 중</translation>
    </message>
    <message>
        <source>Closing</source>
        <translation>종료 중</translation>
    </message>
    <message>
        <source>Layer 1, physical</source>
        <translation>1계층, 물리</translation>
    </message>
    <message>
        <source>Layer 2, data link</source>
        <translation>2계층, 데이터 링크</translation>
    </message>
    <message>
        <source>Layer 3, network</source>
        <translation>3계층, 네트워크</translation>
    </message>
    <message>
        <source>Layer 4, transport</source>
        <translation>4계층, 전송</translation>
    </message>
    <message>
        <source>Layer 5, session</source>
        <translation>5계층, 세션</translation>
    </message>
    <message>
        <source>Layer 6, presentation</source>
        <translation>6계층, 표현</translation>
    </message>
    <message>
        <source>Layer 7, application</source>
        <translation>7계층, 응용</translation>
    </message>
    <message>
        <source>Decision about a flow</source>
        <translation>통신에 대한 결정</translation>
    </message>
    <message>
        <source>Activation of the firewall</source>
        <translation>방화벽 활성화</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>포트 노킹</translation>
    </message>
    <message>
        <source>Automatic defense</source>
        <translation>자동 방어</translation>
    </message>
    <message>
        <source>Added by hand</source>
        <translation>직접 추가함</translation>
    </message>
    <message>
        <source>Active firewall</source>
        <translation>방화벽 활성화됨</translation>
    </message>
    <message>
        <source>Without a firewall, every program that waits for connections can be reached from the network.</source>
        <translation>방화벽이 없으면 연결을 기다리는 모든 프로그램에 네트워크에서 접근할 수 있습니다.</translation>
    </message>
    <message>
        <source>Sensitive services reachable from the network</source>
        <translation>네트워크에서 접근 가능한 민감한 서비스</translation>
    </message>
    <message>
        <source>Databases, shared folders and unencrypted services should only answer to this computer. The page &quot;Ports&quot; lists them.</source>
        <translation>데이터베이스, 공유 폴더 및 암호화되지 않은 서비스는 이 컴퓨터에만 응답해야 합니다. &quot;포트&quot; 페이지에서 목록을 볼 수 있습니다.</translation>
    </message>
    <message>
        <source>Known vulnerabilities of the network programs</source>
        <translation>네트워크 프로그램의 알려진 취약점</translation>
    </message>
    <message>
        <source>Install the updates of the system. The page &quot;Threats&quot; gives the details.</source>
        <translation>시스템 업데이트를 설치하세요. 자세한 내용은 &quot;위협&quot; 페이지에서 확인할 수 있습니다.</translation>
    </message>
    <message>
        <source>Protection against SYN floods</source>
        <translation>SYN 플러드 방어</translation>
    </message>
    <message>
        <source>The kernel keeps accepting real connections during a flood of false ones.</source>
        <translation>가짜 연결이 대량으로 밀려드는 동안에도 커널이 실제 연결을 계속 받아들입니다.</translation>
    </message>
    <message>
        <source>Redirections of routes refused</source>
        <translation>경로 리디렉션 거부</translation>
    </message>
    <message>
        <source>Another computer of the network could otherwise send your traffic through itself.</source>
        <translation>거부하지 않으면 네트워크의 다른 컴퓨터가 사용자의 트래픽을 자신을 거치도록 할 수 있습니다.</translation>
    </message>
    <message>
        <source>Source routing refused</source>
        <translation>소스 라우팅 거부</translation>
    </message>
    <message>
        <source>The sender of a packet should never choose its path.</source>
        <translation>패킷의 발신자가 경로를 선택할 수 있어서는 안 됩니다.</translation>
    </message>
    <message>
        <source>Forged source addresses refused</source>
        <translation>위조된 출발지 주소 거부</translation>
    </message>
    <message>
        <source>The kernel verifies that an answer would leave through the interface where the packet arrived.</source>
        <translation>패킷이 들어온 인터페이스로 응답이 나가는지 커널이 확인합니다.</translation>
    </message>
    <message>
        <source>No answer to broadcast pings</source>
        <translation>브로드캐스트 ping에 응답하지 않음</translation>
    </message>
    <message>
        <source>This computer cannot be used to amplify a Smurf attack.</source>
        <translation>이 컴퓨터가 Smurf 공격을 증폭하는 데 악용될 수 없습니다.</translation>
    </message>
    <message>
        <source>ARP answers limited to each interface</source>
        <translation>ARP 응답을 각 인터페이스로 제한</translation>
    </message>
    <message>
        <source>Prevents another network from learning or taking the addresses of this computer.</source>
        <translation>다른 네트워크가 이 컴퓨터의 주소를 알아내거나 가로채지 못하게 합니다.</translation>
    </message>
    <message>
        <source>Rare network protocols disabled</source>
        <translation>드물게 쓰이는 네트워크 프로토콜 비활성화</translation>
    </message>
    <message>
        <source>DCCP, TIPC, RDS and similar protocols had serious vulnerabilities, and almost nobody uses them.</source>
        <translation>DCCP, TIPC, RDS 및 유사한 프로토콜에는 심각한 취약점이 있었으며, 사용하는 사람도 거의 없습니다.</translation>
    </message>
    <message>
        <source>No routing between networks</source>
        <translation>네트워크 간 라우팅 없음</translation>
    </message>
    <message>
        <source>This computer passes traffic from one network to another. This is only useful for a router, a VPN server or containers.</source>
        <translation>이 컴퓨터는 한 네트워크의 트래픽을 다른 네트워크로 전달합니다. 이 기능은 라우터, VPN 서버 또는 컨테이너에만 유용합니다.</translation>
    </message>
    <message>
        <source>SSH: no direct login as root</source>
        <translation>SSH: root 직접 로그인 금지</translation>
    </message>
    <message>
        <source>An attacker knows this name. Log in with your account, then use sudo.</source>
        <translation>공격자는 이 이름을 알고 있습니다. 본인 계정으로 로그인한 다음 sudo를 사용하세요.</translation>
    </message>
    <message>
        <source>SSH: keys instead of passwords</source>
        <translation>SSH: 비밀번호 대신 키 사용</translation>
    </message>
    <message>
        <source>A password can be guessed by repeated attempts, a key cannot.</source>
        <translation>비밀번호는 반복 시도로 추측할 수 있지만 키는 추측할 수 없습니다.</translation>
    </message>
    <message>
        <source>USBGuard active</source>
        <translation>USBGuard 활성화됨</translation>
    </message>
    <message>
        <source>Without it, any USB device is accepted, including a false keyboard that types commands.</source>
        <translation>USBGuard가 없으면 명령을 입력하는 가짜 키보드를 포함하여 모든 USB 장치가 허용됩니다.</translation>
    </message>
    <message>
        <source>New USB devices wait for an authorization</source>
        <translation>새 USB 장치는 승인 대기</translation>
    </message>
    <message>
        <source>Every controller accepts the new devices at once. USBGuard changes this safely, without blocking your keyboard.</source>
        <translation>현재 모든 컨트롤러가 새 장치를 즉시 허용합니다. USBGuard는 키보드를 차단하지 않고 이를 안전하게 변경합니다.</translation>
    </message>
    <message>
        <source>Rare USB drivers disabled</source>
        <translation>드물게 쓰이는 USB 드라이버 비활성화</translation>
    </message>
    <message>
        <source>A forged device can load these old drivers and attack their errors.</source>
        <translation>위조된 장치가 이러한 오래된 드라이버를 로드하여 결함을 악용할 수 있습니다.</translation>
    </message>
    <message>
        <source>No program starts from a USB drive</source>
        <translation>USB 드라이브에서 프로그램 실행 금지</translation>
    </message>
    <message>
        <source>The drives are mounted without the right to execute files.</source>
        <translation>드라이브가 파일 실행 권한 없이 마운트됩니다.</translation>
    </message>
    <message>
        <source>Limited actions for an injected keyboard</source>
        <translation>주입된 키보드 입력의 동작 제한</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel that an attack by USB can use.</source>
        <translation>USB 공격에 악용될 수 있는 시스템 키와 커널 정보를 제한합니다.</translation>
    </message>
    <message>
        <source>Thunderbolt devices controlled</source>
        <translation>Thunderbolt 장치 제어됨</translation>
    </message>
    <message>
        <source>A Thunderbolt or USB4 device can otherwise read the memory directly.</source>
        <translation>제어하지 않으면 Thunderbolt 또는 USB4 장치가 메모리를 직접 읽을 수 있습니다.</translation>
    </message>
    <message>
        <source>Memory protected by an IOMMU</source>
        <translation>IOMMU로 메모리 보호됨</translation>
    </message>
    <message>
        <source>Enable VT-d or AMD-Vi in the firmware. It limits the memory that a device can read.</source>
        <translation>펌웨어에서 VT-d 또는 AMD-Vi를 활성화하세요. 장치가 읽을 수 있는 메모리를 제한합니다.</translation>
    </message>
    <message>
        <source>Kernel locked down</source>
        <translation>커널 잠금</translation>
    </message>
    <message>
        <source>Even an administrator cannot modify the running kernel. Secure Boot usually enables it.</source>
        <translation>관리자도 실행 중인 커널을 수정할 수 없습니다. 일반적으로 Secure Boot가 이 기능을 활성화합니다.</translation>
    </message>
    <message>
        <source>Secure Boot active</source>
        <translation>Secure Boot 활성화됨</translation>
    </message>
    <message>
        <source>The computer refuses to start from a modified system or from an unknown USB drive.</source>
        <translation>변조된 시스템이나 알 수 없는 USB 드라이브로 부팅하는 것을 거부합니다.</translation>
    </message>
    <message>
        <source>Safe values for the network stack of the kernel</source>
        <translation>커널 네트워크 스택에 안전한 값 적용</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare protocols</source>
        <translation>드물게 쓰이는 프로토콜의 로드 방지</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare USB drivers</source>
        <translation>드물게 쓰이는 USB 드라이버의 로드 방지</translation>
    </message>
    <message>
        <source>Mounts the USB drives without the right to execute</source>
        <translation>USB 드라이브를 실행 권한 없이 마운트</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel</source>
        <translation>시스템 키와 커널 정보 제한</translation>
    </message>
    <message>
        <source>Firewall activated, waiting for the confirmation</source>
        <translation>방화벽 활성화됨, 확인 대기 중</translation>
    </message>
    <message>
        <source>Firewall confirmed</source>
        <translation>방화벽 확인됨</translation>
    </message>
    <message>
        <source>Firewall undone: nobody confirmed it</source>
        <translation>방화벽 되돌림: 아무도 확인하지 않음</translation>
    </message>
    <message>
        <source>Firewall disabled</source>
        <translation>방화벽 비활성화됨</translation>
    </message>
    <message>
        <source>The firewall could not be applied</source>
        <translation>방화벽을 적용할 수 없음</translation>
    </message>
    <message>
        <source>Filtering engine changed</source>
        <translation>필터링 엔진 변경됨</translation>
    </message>
    <message>
        <source>Installation of a filtering engine</source>
        <translation>필터링 엔진 설치</translation>
    </message>
    <message>
        <source>Rule added</source>
        <translation>규칙 추가됨</translation>
    </message>
    <message>
        <source>Rule removed</source>
        <translation>규칙 제거됨</translation>
    </message>
    <message>
        <source>Rule enabled</source>
        <translation>규칙 사용 설정됨</translation>
    </message>
    <message>
        <source>Rule disabled</source>
        <translation>규칙 사용 해제됨</translation>
    </message>
    <message>
        <source>Settings changed</source>
        <translation>설정 변경됨</translation>
    </message>
    <message>
        <source>The SSH notice could not be installed</source>
        <translation>SSH 안내문을 설치할 수 없음</translation>
    </message>
    <message>
        <source>Vulnerabilities updated</source>
        <translation>취약점 정보 업데이트됨</translation>
    </message>
    <message>
        <source>The update of the vulnerabilities failed</source>
        <translation>취약점 정보 업데이트 실패</translation>
    </message>
    <message>
        <source>Correction applied</source>
        <translation>수정 적용됨</translation>
    </message>
    <message>
        <source>Correction undone</source>
        <translation>수정 되돌림</translation>
    </message>
    <message>
        <source>Port knocking sequence saved</source>
        <translation>포트 노킹 시퀀스 저장됨</translation>
    </message>
    <message>
        <source>Port knocking sequence removed</source>
        <translation>포트 노킹 시퀀스 제거됨</translation>
    </message>
    <message>
        <source>Port knocking sequence recognized</source>
        <translation>포트 노킹 시퀀스 인식됨</translation>
    </message>
    <message>
        <source>Port knocking: the action failed</source>
        <translation>포트 노킹: 동작 실패</translation>
    </message>
    <message>
        <source>Only for this computer</source>
        <translation>이 컴퓨터 전용</translation>
    </message>
    <message>
        <source>Reachable from the network</source>
        <translation>네트워크에서 접근 가능</translation>
    </message>
    <message>
        <source>Remote access: use keys rather than passwords</source>
        <translation>원격 접속: 비밀번호 대신 키를 사용하세요</translation>
    </message>
    <message>
        <source>Unencrypted: passwords can be read on the network</source>
        <translation>암호화되지 않음: 네트워크에서 비밀번호가 노출될 수 있습니다</translation>
    </message>
    <message>
        <source>Internal service: it should only answer to this computer</source>
        <translation>내부 서비스: 이 컴퓨터에만 응답해야 합니다</translation>
    </message>
    <message>
        <source>Useful on the local network, dangerous on the Internet</source>
        <translation>로컬 네트워크에서는 유용하지만 인터넷에서는 위험합니다</translation>
    </message>
    <message>
        <source>This computer already attacked yours during the last 7 days</source>
        <translation>이 컴퓨터는 최근 7일 동안 사용자의 컴퓨터를 공격한 적이 있습니다</translation>
    </message>
    <message>
        <source>The program is in a temporary directory, as malware often is</source>
        <translation>프로그램이 임시 디렉터리에 있습니다. 악성 코드에서 흔히 나타나는 특징입니다</translation>
    </message>
    <message>
        <source>The file of the program was deleted while it runs (this also happens after an update)</source>
        <translation>실행 중에 프로그램 파일이 삭제되었습니다(업데이트 후에도 발생할 수 있음)</translation>
    </message>
    <message>
        <source>This port is often used by remote control tools</source>
        <translation>원격 제어 도구가 자주 사용하는 포트입니다</translation>
    </message>
    <message>
        <source>This protocol should never leave the local network</source>
        <translation>이 프로토콜은 로컬 네트워크 밖으로 나가서는 안 됩니다</translation>
    </message>
    <message>
        <source>Attackers often look for this service</source>
        <translation>공격자가 자주 찾는 서비스입니다</translation>
    </message>
    <message>
        <source>The remote computer is on the Internet</source>
        <translation>원격 컴퓨터가 인터넷에 있습니다</translation>
    </message>
    <message>
        <source>Announcement to the whole network, usually harmless</source>
        <translation>전체 네트워크에 보내는 알림으로, 일반적으로 무해합니다</translation>
    </message>
    <message>
        <source>nftables</source>
        <translation>nftables</translation>
    </message>
    <message>
        <source>Current engine of Linux. Every rule changes in one operation. All functions are available.</source>
        <translation>현재 Linux의 엔진입니다. 모든 규칙이 한 번의 작업으로 변경됩니다. 모든 기능을 사용할 수 있습니다.</translation>
    </message>
    <message>
        <source>iptables</source>
        <translation>iptables</translation>
    </message>
    <message>
        <source>Older engine, for systems and tools that still use it.</source>
        <translation>이전 세대의 엔진으로, 아직 이를 사용하는 시스템과 도구에 적합합니다.</translation>
    </message>
    <message>
        <source>UFW</source>
        <translation>UFW</translation>
    </message>
    <message>
        <source>Usual firewall of Ubuntu and Linux Mint. Your existing UFW rules are kept. No audit mode.</source>
        <translation>Ubuntu 및 Linux Mint의 기본 방화벽입니다. 기존 UFW 규칙은 유지됩니다. 감사 모드는 없습니다.</translation>
    </message>
    <message>
        <source>firewalld</source>
        <translation>firewalld</translation>
    </message>
    <message>
        <source>Usual firewall of Fedora and Red Hat. Your zones are kept. No rule by interface or by account.</source>
        <translation>Fedora 및 Red Hat의 기본 방화벽입니다. 기존 영역은 유지됩니다. 인터페이스별 또는 계정별 규칙은 지원하지 않습니다.</translation>
    </message>
    <message>
        <source>eBPF</source>
        <translation>eBPF</translation>
    </message>
    <message>
        <source>Program inside the kernel, before the other engines. At most 64 rules in each direction. Containers are filtered too.</source>
        <translation>커널 내부에서 다른 엔진보다 먼저 실행되는 프로그램입니다. 방향별로 규칙을 최대 64개까지 지원합니다. 컨테이너도 필터링됩니다.</translation>
    </message>
    <message>
        <source>Administrator rights are required.</source>
        <translation>관리자 권한이 필요합니다.</translation>
    </message>
    <message>
        <source>The NetworkGuard Manager service does not answer.</source>
        <translation>NetworkGuard Manager 서비스가 응답하지 않습니다.</translation>
    </message>
    <message>
        <source>This flow is not in the list anymore.</source>
        <translation>이 통신은 더 이상 목록에 없습니다.</translation>
    </message>
    <message>
        <source>Keep at least the address or the port: this rule would accept everything.</source>
        <translation>주소나 포트 중 하나는 지정하세요. 그렇지 않으면 이 규칙이 모든 것을 허용하게 됩니다.</translation>
    </message>
    <message>
        <source>This rule does not exist anymore.</source>
        <translation>이 규칙은 더 이상 존재하지 않습니다.</translation>
    </message>
    <message>
        <source>This sequence does not exist anymore.</source>
        <translation>이 시퀀스는 더 이상 존재하지 않습니다.</translation>
    </message>
    <message>
        <source>The firewall is already active.</source>
        <translation>방화벽이 이미 활성화되어 있습니다.</translation>
    </message>
    <message>
        <source>Nothing waits for a confirmation. The firewall may have been undone already.</source>
        <translation>확인을 기다리는 항목이 없습니다. 방화벽이 이미 이전 상태로 되돌아갔을 수 있습니다.</translation>
    </message>
    <message>
        <source>The filtering engine is not installed.</source>
        <translation>필터링 엔진이 설치되어 있지 않습니다.</translation>
    </message>
    <message>
        <source>This engine has no audit mode. Choose nftables to use it.</source>
        <translation>이 엔진에는 감사 모드가 없습니다. 감사 모드를 사용하려면 nftables를 선택하세요.</translation>
    </message>
    <message>
        <source>Another change of the firewall is not finished.</source>
        <translation>방화벽의 다른 변경 작업이 아직 완료되지 않았습니다.</translation>
    </message>
    <message>
        <source>The engine is still missing after its installation.</source>
        <translation>설치 후에도 엔진을 찾을 수 없습니다.</translation>
    </message>
    <message>
        <source>nftables refused the rules. The previous ones are still active.</source>
        <translation>nftables가 규칙을 거부했습니다. 이전 규칙이 계속 적용됩니다.</translation>
    </message>
    <message>
        <source>iptables refused the rules. The previous ones are still active.</source>
        <translation>iptables가 규칙을 거부했습니다. 이전 규칙이 계속 적용됩니다.</translation>
    </message>
    <message>
        <source>UFW has no audit mode. Choose nftables to use it.</source>
        <translation>UFW에는 감사 모드가 없습니다. 감사 모드를 사용하려면 nftables를 선택하세요.</translation>
    </message>
    <message>
        <source>The simulated external computer could not be created.</source>
        <translation>가상의 외부 컴퓨터를 만들 수 없습니다.</translation>
    </message>
    <message>
        <source>A measure is already running.</source>
        <translation>측정이 이미 진행 중입니다.</translation>
    </message>
    <message>
        <source>The update is already running.</source>
        <translation>업데이트가 이미 진행 중입니다.</translation>
    </message>
    <message>
        <source>The OpenSSH server is not installed on this computer.</source>
        <translation>이 컴퓨터에 OpenSSH 서버가 설치되어 있지 않습니다.</translation>
    </message>
    <message>
        <source>sshd refused its new configuration, which was removed.</source>
        <translation>sshd가 새 구성을 거부하여 해당 구성이 제거되었습니다.</translation>
    </message>
    <message>
        <source>The program needs an absolute path.</source>
        <translation>프로그램은 절대 경로로 지정해야 합니다.</translation>
    </message>
    <message>
        <source>Only root must be able to modify the program and its directories.</source>
        <translation>프로그램과 해당 디렉터리는 root만 수정할 수 있어야 합니다.</translation>
    </message>
    <message>
        <source>The sequence needs a name of at most 60 characters.</source>
        <translation>시퀀스에는 60자 이하의 이름이 필요합니다.</translation>
    </message>
    <message>
        <source>A signed packet uses exactly one UDP port.</source>
        <translation>서명된 패킷은 정확히 하나의 UDP 포트를 사용합니다.</translation>
    </message>
    <message>
        <source>A sequence needs between 3 and 10 steps.</source>
        <translation>시퀀스에는 3~10개의 단계가 필요합니다.</translation>
    </message>
    <message>
        <source>The ports must not be in ascending or descending order: a port scan would open the access.</source>
        <translation>포트는 오름차순이나 내림차순이어서는 안 됩니다. 포트 스캔만으로 접근이 열릴 수 있습니다.</translation>
    </message>
    <message>
        <source>A duration or a port is out of range.</source>
        <translation>시간 또는 포트가 범위를 벗어났습니다.</translation>
    </message>
    <message>
        <source>Choose a port to open, a program to start, or both.</source>
        <translation>열 포트나 시작할 프로그램을 선택하거나 둘 다 선택하세요.</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>서비스를 시작할 수 없습니다.</translation>
    </message>
    <message>
        <source>Another user runs this service.</source>
        <translation>다른 사용자가 이 서비스를 실행하고 있습니다.</translation>
    </message>
    <message>
        <source>The arguments must be a JSON object.</source>
        <translation>인수는 JSON 객체여야 합니다.</translation>
    </message>
    <message>
        <source>The caller cannot be identified.</source>
        <translation>호출자를 식별할 수 없습니다.</translation>
    </message>
    <message>
        <source>The database could not be modified.</source>
        <translation>데이터베이스를 수정할 수 없습니다.</translation>
    </message>
    <message>
        <source>The database is not usable.</source>
        <translation>데이터베이스를 사용할 수 없습니다.</translation>
    </message>
    <message>
        <source>The eBPF engine can block a flow, but not send a refusal.</source>
        <translation>eBPF 엔진은 통신을 차단할 수 있지만 거부 응답은 보낼 수 없습니다.</translation>
    </message>
    <message>
        <source>The eBPF engine was not built. Install clang and libbpf, then install the program again.</source>
        <translation>eBPF 엔진이 빌드되지 않았습니다. clang과 libbpf를 설치한 다음 프로그램을 다시 설치하세요.</translation>
    </message>
    <message>
        <source>The measure of the ports is incomplete.</source>
        <translation>포트 측정이 완전하지 않습니다.</translation>
    </message>
    <message>
        <source>The measure of the ports is not available.</source>
        <translation>포트 측정을 사용할 수 없습니다.</translation>
    </message>
    <message>
        <source>The rules of iptables could not be removed.</source>
        <translation>iptables 규칙을 제거할 수 없습니다.</translation>
    </message>
    <message>
        <source>This engine cannot be installed automatically.</source>
        <translation>이 엔진은 자동으로 설치할 수 없습니다.</translation>
    </message>
    <message>
        <source>Unknown correction.</source>
        <translation>알 수 없는 수정입니다.</translation>
    </message>
    <message>
        <source>Unknown filtering engine.</source>
        <translation>알 수 없는 필터링 엔진입니다.</translation>
    </message>
</context>
<context>
    <name>netguard::ThreatsPage</name>
    <message>
        <source>Threats</source>
        <translation>위협</translation>
    </message>
    <message>
        <source>Attacks seen on the network, and known vulnerabilities of the programs that use it. The content of encrypted connections cannot be examined.</source>
        <translation>네트워크에서 관찰된 공격과 네트워크를 사용하는 프로그램의 알려진 취약점입니다. 암호화된 연결의 내용은 검사할 수 없습니다.</translation>
    </message>
    <message>
        <source>Attacks</source>
        <translation>공격</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>취약점</translation>
    </message>
    <message>
        <source>Severity</source>
        <translation>심각도</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>공격</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>출발지</translation>
    </message>
    <message>
        <source>Target</source>
        <translation>대상</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>횟수</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>마지막 시간</translation>
    </message>
    <message>
        <source>CVE</source>
        <translation>CVE</translation>
    </message>
    <message>
        <source>No attack detected.</source>
        <translation>탐지된 공격이 없습니다.</translation>
    </message>
    <message>
        <source>Select an attack to read its details.</source>
        <translation>공격을 선택하면 세부 정보를 볼 수 있습니다.</translation>
    </message>
    <message>
        <source>Block this source for 24 hours</source>
        <translation>이 출발지를 24시간 동안 차단</translation>
    </message>
    <message>
        <source>Search a CVE or a package</source>
        <translation>CVE 또는 패키지 검색</translation>
    </message>
    <message>
        <source>Update now</source>
        <translation>지금 업데이트</translation>
    </message>
    <message>
        <source>Identifier</source>
        <translation>식별자</translation>
    </message>
    <message>
        <source>Package</source>
        <translation>패키지</translation>
    </message>
    <message>
        <source>Attackers use it</source>
        <translation>공격에 악용됨</translation>
    </message>
    <message>
        <source>Listens on a port</source>
        <translation>포트에서 수신 대기</translation>
    </message>
    <message>
        <source>Correction</source>
        <translation>수정</translation>
    </message>
    <message>
        <source>Probability</source>
        <translation>확률</translation>
    </message>
    <message>
        <source>Summary</source>
        <translation>요약</translation>
    </message>
    <message>
        <source>No known vulnerability, or no update yet.</source>
        <translation>알려진 취약점이 없거나 아직 업데이트되지 않았습니다.</translation>
    </message>
    <message>
        <source>Updating…</source>
        <translation>업데이트 중…</translation>
    </message>
    <message>
        <source>The last update failed: %1</source>
        <translation>마지막 업데이트 실패: %1</translation>
    </message>
    <message>
        <source>Last update: %1</source>
        <translation>마지막 업데이트: %1</translation>
    </message>
    <message>
        <source>Observed: %1</source>
        <translation>관찰 내용: %1</translation>
    </message>
    <message>
        <source>Vulnerabilities: %1</source>
        <translation>취약점: %1</translation>
    </message>
    <message>
        <source>attackers use them today</source>
        <translation>현재 공격자가 악용하고 있음</translation>
    </message>
    <message>
        <source>The source completed a connection, so its address is real.</source>
        <translation>출발지가 연결을 완료했으므로 해당 주소는 실제 주소입니다.</translation>
    </message>
    <message>
        <source>The address of the source can be forged. Blocking it can block somebody else.</source>
        <translation>출발지 주소가 위조되었을 수 있습니다. 차단하면 다른 사람이 차단될 수 있습니다.</translation>
    </message>
    <message>
        <source>The source was blocked automatically.</source>
        <translation>출발지가 자동으로 차단되었습니다.</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>예</translation>
    </message>
    <message>
        <source>No</source>
        <translation>아니요</translation>
    </message>
    <message>
        <source>None yet</source>
        <translation>아직 없음</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>버전 %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficChart</name>
    <message>
        <source>Network traffic of the last two minutes</source>
        <translation>최근 2분간의 네트워크 트래픽</translation>
    </message>
    <message>
        <source>Received: %1, sent: %2</source>
        <translation>수신: %1, 발신: %2</translation>
    </message>
    <message>
        <source>Received: %1</source>
        <translation>수신: %1</translation>
    </message>
    <message>
        <source>Sent: %1</source>
        <translation>발신: %1</translation>
    </message>
    <message>
        <source>%1 s ago</source>
        <translation>%1초 전</translation>
    </message>
    <message>
        <source>maximum %1</source>
        <translation>최대 %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficPage</name>
    <message>
        <source>Traffic</source>
        <translation>트래픽</translation>
    </message>
    <message>
        <source>What enters and leaves this computer, accepted or refused.</source>
        <translation>허용 여부와 관계없이 이 컴퓨터로 들어오고 나가는 모든 통신입니다.</translation>
    </message>
    <message>
        <source>Search an address, a port or a program</source>
        <translation>주소, 포트 또는 프로그램 검색</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>차단된 통신</translation>
    </message>
    <message>
        <source>Connections in progress</source>
        <translation>진행 중인 연결</translation>
    </message>
    <message>
        <source>Access log</source>
        <translation>접근 로그</translation>
    </message>
    <message>
        <source>Decide or examine…</source>
        <translation>결정 또는 검토…</translation>
    </message>
    <message>
        <source>Clear the list</source>
        <translation>목록 지우기</translation>
    </message>
    <message>
        <source>The rules that you created are kept</source>
        <translation>직접 만든 규칙은 유지됩니다</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>방향</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>프로토콜</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>원격 컴퓨터</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>서비스</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>프로그램</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>계정</translation>
    </message>
    <message>
        <source>Local address</source>
        <translation>로컬 주소</translation>
    </message>
    <message>
        <source>State</source>
        <translation>상태</translation>
    </message>
    <message>
        <source>No connection.</source>
        <translation>연결이 없습니다.</translation>
    </message>
    <message>
        <source>Both directions</source>
        <translation>양방향</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>수신</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>발신</translation>
    </message>
    <message>
        <source>Accepted and blocked</source>
        <translation>허용 및 차단</translation>
    </message>
    <message>
        <source>Accepted</source>
        <translation>허용됨</translation>
    </message>
    <message>
        <source>Blocked</source>
        <translation>차단됨</translation>
    </message>
    <message>
        <source>Export…</source>
        <translation>내보내기…</translation>
    </message>
    <message>
        <source>Save the displayed lines in a text file</source>
        <translation>표시된 줄을 텍스트 파일로 저장</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>시간</translation>
    </message>
    <message>
        <source>Result</source>
        <translation>결과</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>출발지</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>목적지</translation>
    </message>
    <message>
        <source>No access recorded yet.</source>
        <translation>아직 기록된 접근이 없습니다.</translation>
    </message>
    <message>
        <source>Older accesses</source>
        <translation>이전 접근 기록</translation>
    </message>
    <message>
        <source>Export the access log</source>
        <translation>접근 로그 내보내기</translation>
    </message>
    <message>
        <source>The file could not be written.</source>
        <translation>파일을 쓸 수 없습니다.</translation>
    </message>
</context>
<context>
    <name>netguard::TrayController</name>
    <message>
        <source>Open NetworkGuard Manager</source>
        <translation>NetworkGuard Manager 열기</translation>
    </message>
    <message>
        <source>Traffic and access log</source>
        <translation>트래픽 및 접근 로그</translation>
    </message>
    <message>
        <source>Whitelist and blacklist</source>
        <translation>화이트리스트 및 블랙리스트</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>위협</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>설정</translation>
    </message>
    <message>
        <source>About</source>
        <translation>정보</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>종료</translation>
    </message>
    <message>
        <source>Disable the firewall…</source>
        <translation>방화벽 비활성화…</translation>
    </message>
    <message>
        <source>Activate the firewall…</source>
        <translation>방화벽 활성화…</translation>
    </message>
    <message>
        <source>Attack detected: %1</source>
        <translation>공격 탐지됨: %1</translation>
    </message>
    <message>
        <source>Source: %1</source>
        <translation>출발지: %1</translation>
    </message>
    <message>
        <source>Incoming flow blocked</source>
        <translation>수신 통신 차단됨</translation>
    </message>
    <message>
        <source>Outgoing flow blocked</source>
        <translation>발신 통신 차단됨</translation>
    </message>
</context>
</TS>
