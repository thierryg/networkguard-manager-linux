<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_TW" sourcelanguage="en">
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
        <translation>今天</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>昨天</translation>
    </message>
    <message>
        <source>never</source>
        <translation>從未</translation>
    </message>
</context>
<context>
    <name>netguard::AboutDialog</name>
    <message>
        <source>About NetworkGuard Manager</source>
        <translation>關於 NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>版本 %1</translation>
    </message>
    <message>
        <source>Filters and observes the incoming and outgoing traffic of a Linux computer, detects attacks and hardens the system.</source>
        <translation>篩選並監看 Linux 電腦的傳入與傳出流量、偵測攻擊，並強化系統安全。</translation>
    </message>
    <message>
        <source>This program uses nftables, iptables, UFW, firewalld and eBPF. It is not affiliated with these projects.</source>
        <translation>本程式使用 nftables、iptables、UFW、firewalld 與 eBPF，但與這些專案並無關聯。</translation>
    </message>
    <message>
        <source>MIT license</source>
        <translation>MIT 授權條款</translation>
    </message>
</context>
<context>
    <name>netguard::Catalog</name>
    <message>
        <source>Malformed packet</source>
        <translation>畸形封包</translation>
    </message>
    <message>
        <source>The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks.</source>
        <translation>標頭的長度或選項不一致。這類封包用於尋找網路堆疊中的錯誤。</translation>
    </message>
    <message>
        <source>LAND attack</source>
        <translation>LAND 攻擊</translation>
    </message>
    <message>
        <source>The source and the destination are identical, which made old systems answer to themselves.</source>
        <translation>來源與目的地相同，會使舊系統不斷回應自己。</translation>
    </message>
    <message>
        <source>Impossible source address</source>
        <translation>不可能的來源位址</translation>
    </message>
    <message>
        <source>The source is a loopback or multicast address: the packet was forged.</source>
        <translation>來源為迴路或多點傳送位址：此封包是偽造的。</translation>
    </message>
    <message>
        <source>Source routing</source>
        <translation>來源路由</translation>
    </message>
    <message>
        <source>The sender chooses the path of the packet to go around a firewall.</source>
        <translation>傳送者自行選擇封包的路徑，藉此繞過防火牆。</translation>
    </message>
    <message>
        <source>Oversized fragments</source>
        <translation>過大的分段</translation>
    </message>
    <message>
        <source>The fragments exceed 65535 bytes once joined.</source>
        <translation>分段重組後超過 65535 位元組。</translation>
    </message>
    <message>
        <source>Tiny fragment</source>
        <translation>極小分段</translation>
    </message>
    <message>
        <source>The TCP header is cut to hide the ports from a simple filter.</source>
        <translation>將 TCP 標頭切開，使簡單的篩選器看不到連接埠。</translation>
    </message>
    <message>
        <source>Teardrop attack</source>
        <translation>Teardrop 攻擊</translation>
    </message>
    <message>
        <source>The fragments overlap, which corrupted the memory of old systems.</source>
        <translation>分段彼此重疊，會破壞舊系統的記憶體。</translation>
    </message>
    <message>
        <source>IPv6 routing header type 0</source>
        <translation>IPv6 類型 0 路由標頭</translation>
    </message>
    <message>
        <source>This obsolete header multiplies the traffic between two routers.</source>
        <translation>這種已淘汰的標頭會使兩台路由器之間的流量倍增。</translation>
    </message>
    <message>
        <source>Ping of death</source>
        <translation>死亡之 Ping (Ping of Death)</translation>
    </message>
    <message>
        <source>A ping larger than 65535 bytes once joined.</source>
        <translation>重組後超過 65535 位元組的 ping。</translation>
    </message>
    <message>
        <source>Smurf attack</source>
        <translation>Smurf 攻擊</translation>
    </message>
    <message>
        <source>A ping is sent to a whole network with the address of the victim as source.</source>
        <translation>以受害者的位址作為來源，向整個網路傳送 ping。</translation>
    </message>
    <message>
        <source>ICMP redirect</source>
        <translation>ICMP 重新導向</translation>
    </message>
    <message>
        <source>A computer asks to send the traffic through another router.</source>
        <translation>某台電腦要求將流量改經另一台路由器傳送。</translation>
    </message>
    <message>
        <source>ICMP flood</source>
        <translation>ICMP 洪水攻擊</translation>
    </message>
    <message>
        <source>A large quantity of pings saturates the computer or its connection.</source>
        <translation>大量的 ping 使電腦或其網路連線飽和。</translation>
    </message>
    <message>
        <source>Bad Neighbor</source>
        <translation>Bad Neighbor</translation>
    </message>
    <message>
        <source>A router advertisement with a malformed list of DNS servers, aimed at Windows.</source>
        <translation>路由器通告中含有畸形的 DNS 伺服器清單，以 Windows 為目標。</translation>
    </message>
    <message>
        <source>Unexpected IPv6 router</source>
        <translation>非預期的 IPv6 路由器</translation>
    </message>
    <message>
        <source>A second computer announces itself as the router of the network.</source>
        <translation>另一台電腦宣稱自己是網路的路由器。</translation>
    </message>
    <message>
        <source>Router advertisement flood</source>
        <translation>路由器通告洪水攻擊</translation>
    </message>
    <message>
        <source>Thousands of router advertisements exhaust the systems of the network.</source>
        <translation>數以千計的路由器通告會耗盡網路中各系統的資源。</translation>
    </message>
    <message>
        <source>IPv6 neighbor spoofing</source>
        <translation>IPv6 鄰居偽冒</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv6 address.</source>
        <translation>兩台電腦宣稱擁有相同的 IPv6 位址。</translation>
    </message>
    <message>
        <source>ARP spoofing</source>
        <translation>ARP 欺騙</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv4 address. One of them may be reading the traffic.</source>
        <translation>兩台電腦宣稱擁有相同的 IPv4 位址。其中一台可能正在讀取流量。</translation>
    </message>
    <message>
        <source>ARP flood</source>
        <translation>ARP 洪水攻擊</translation>
    </message>
    <message>
        <source>A large quantity of ARP messages, to fill the tables of the network.</source>
        <translation>以大量 ARP 訊息填滿網路的位址表。</translation>
    </message>
    <message>
        <source>Unexpected DHCP server</source>
        <translation>非預期的 DHCP 伺服器</translation>
    </message>
    <message>
        <source>A second DHCP server answers on the network. It can redirect the traffic.</source>
        <translation>網路上有另一台 DHCP 伺服器在回應。它可能會重新導向流量。</translation>
    </message>
    <message>
        <source>SYN flood</source>
        <translation>SYN 洪水攻擊</translation>
    </message>
    <message>
        <source>Many connections are opened and never completed, to exhaust the server.</source>
        <translation>開啟大量連線卻從不完成，藉此耗盡伺服器資源。</translation>
    </message>
    <message>
        <source>Impossible TCP flags</source>
        <translation>不可能的 TCP 旗標</translation>
    </message>
    <message>
        <source>The packet opens and closes a connection at the same time.</source>
        <translation>封包同時要求開啟與關閉連線。</translation>
    </message>
    <message>
        <source>WinNuke</source>
        <translation>WinNuke</translation>
    </message>
    <message>
        <source>Urgent data sent to NetBIOS, which stopped old Windows systems.</source>
        <translation>傳送至 NetBIOS 的緊急資料，會使舊版 Windows 系統當機。</translation>
    </message>
    <message>
        <source>SACK Panic</source>
        <translation>SACK Panic</translation>
    </message>
    <message>
        <source>A very small segment size with selective acknowledgments, which can stop Linux.</source>
        <translation>極小的區段大小搭配選擇性確認，可能使 Linux 當機。</translation>
    </message>
    <message>
        <source>UDP flood</source>
        <translation>UDP 洪水攻擊</translation>
    </message>
    <message>
        <source>A large quantity of unexpected datagrams saturates the computer.</source>
        <translation>大量非預期的資料包使電腦飽和。</translation>
    </message>
    <message>
        <source>Fraggle or echo loop</source>
        <translation>Fraggle 或 echo 迴圈</translation>
    </message>
    <message>
        <source>The obsolete services echo and chargen answer to each other without end.</source>
        <translation>已淘汰的 echo 與 chargen 服務會無止盡地互相回應。</translation>
    </message>
    <message>
        <source>Reflected flood</source>
        <translation>反射式洪水攻擊</translation>
    </message>
    <message>
        <source>Servers send large answers to questions that this computer did not ask.</source>
        <translation>伺服器針對這台電腦未曾提出的查詢，傳送龐大的回應。</translation>
    </message>
    <message>
        <source>TCP port scan</source>
        <translation>TCP 連接埠掃描</translation>
    </message>
    <message>
        <source>One computer tries many ports to find a service to attack.</source>
        <translation>某台電腦嘗試許多連接埠，尋找可攻擊的服務。</translation>
    </message>
    <message>
        <source>NULL scan</source>
        <translation>NULL 掃描</translation>
    </message>
    <message>
        <source>Packets without any flag, to recognize the open ports discreetly.</source>
        <translation>不含任何旗標的封包，用於隱密地辨識開放的連接埠。</translation>
    </message>
    <message>
        <source>FIN scan</source>
        <translation>FIN 掃描</translation>
    </message>
    <message>
        <source>Packets that close a connection that does not exist, to recognize the open ports.</source>
        <translation>關閉不存在之連線的封包，用於辨識開放的連接埠。</translation>
    </message>
    <message>
        <source>XMAS scan</source>
        <translation>XMAS 掃描</translation>
    </message>
    <message>
        <source>Packets with an impossible combination of flags, to recognize the open ports.</source>
        <translation>帶有不可能之旗標組合的封包，用於辨識開放的連接埠。</translation>
    </message>
    <message>
        <source>UDP port scan</source>
        <translation>UDP 連接埠掃描</translation>
    </message>
    <message>
        <source>One computer tries many UDP ports to find a service to attack.</source>
        <translation>某台電腦嘗試許多 UDP 連接埠，尋找可攻擊的服務。</translation>
    </message>
    <message>
        <source>Scan started by this computer</source>
        <translation>由這台電腦發起的掃描</translation>
    </message>
    <message>
        <source>This computer contacts many others on a port that worms use. It may be infected.</source>
        <translation>這台電腦正透過蠕蟲常用的連接埠連線到許多其他電腦。它可能已受感染。</translation>
    </message>
    <message>
        <source>Repeated SSH logins</source>
        <translation>重複的 SSH 登入</translation>
    </message>
    <message>
        <source>One computer connects again and again, as when it tries passwords.</source>
        <translation>某台電腦不斷重複連線，如同在嘗試密碼。</translation>
    </message>
    <message>
        <source>Repeated FTP logins</source>
        <translation>重複的 FTP 登入</translation>
    </message>
    <message>
        <source>Repeated Telnet logins</source>
        <translation>重複的 Telnet 登入</translation>
    </message>
    <message>
        <source>Repeated RDP logins</source>
        <translation>重複的 RDP 登入</translation>
    </message>
    <message>
        <source>Repeated VNC logins</source>
        <translation>重複的 VNC 登入</translation>
    </message>
    <message>
        <source>NTP monlist amplification</source>
        <translation>NTP monlist 放大攻擊</translation>
    </message>
    <message>
        <source>A small request that makes an old NTP server send a large answer to a victim.</source>
        <translation>以小型要求使舊版 NTP 伺服器向受害者傳送龐大的回應。</translation>
    </message>
    <message>
        <source>memcached amplification</source>
        <translation>memcached 放大攻擊</translation>
    </message>
    <message>
        <source>A request to memcached over UDP, which can multiply a traffic by 50000.</source>
        <translation>透過 UDP 向 memcached 提出的要求，可將流量放大 50000 倍。</translation>
    </message>
    <message>
        <source>DNS amplification</source>
        <translation>DNS 放大攻擊</translation>
    </message>
    <message>
        <source>A request of type ANY, used to send a large answer to a victim.</source>
        <translation>ANY 類型的查詢，用於向受害者傳送龐大的回應。</translation>
    </message>
    <message>
        <source>DNS tunnel</source>
        <translation>DNS 通道</translation>
    </message>
    <message>
        <source>This computer sends many very long names to one domain. Data may be leaving hidden in DNS.</source>
        <translation>這台電腦向同一網域傳送許多極長的名稱。資料可能正藏在 DNS 中外洩。</translation>
    </message>
    <message>
        <source>Heartbleed</source>
        <translation>Heartbleed</translation>
    </message>
    <message>
        <source>A TLS message asks for more bytes than it sent, to read the memory of the server.</source>
        <translation>TLS 訊息要求的位元組數多於其傳送的位元組數，藉此讀取伺服器的記憶體。</translation>
    </message>
    <message>
        <source>Log4Shell</source>
        <translation>Log4Shell</translation>
    </message>
    <message>
        <source>A text that makes Log4j load a program from the attacker.</source>
        <translation>使 Log4j 從攻擊者處載入程式的文字。</translation>
    </message>
    <message>
        <source>Shellshock</source>
        <translation>Shellshock</translation>
    </message>
    <message>
        <source>A function definition in a header, which old versions of Bash execute.</source>
        <translation>標頭中的函式定義，會被舊版 Bash 執行。</translation>
    </message>
    <message>
        <source>Spring4Shell</source>
        <translation>Spring4Shell</translation>
    </message>
    <message>
        <source>A parameter that changes the class loader of Spring.</source>
        <translation>變更 Spring 類別載入器的參數。</translation>
    </message>
    <message>
        <source>Spring Cloud Function</source>
        <translation>Spring Cloud Function</translation>
    </message>
    <message>
        <source>A routing expression that Spring executes.</source>
        <translation>會被 Spring 執行的路由運算式。</translation>
    </message>
    <message>
        <source>Apache Struts</source>
        <translation>Apache Struts</translation>
    </message>
    <message>
        <source>An OGNL expression in a header or in an address.</source>
        <translation>標頭或網址中的 OGNL 運算式。</translation>
    </message>
    <message>
        <source>Apache path traversal</source>
        <translation>Apache 路徑遍歷</translation>
    </message>
    <message>
        <source>An encoded path that leaves the directory of the site.</source>
        <translation>經過編碼、可跳脫網站目錄的路徑。</translation>
    </message>
    <message>
        <source>PHP-CGI argument injection</source>
        <translation>PHP-CGI 引數注入</translation>
    </message>
    <message>
        <source>Options given to PHP through the address.</source>
        <translation>透過網址傳給 PHP 的選項。</translation>
    </message>
    <message>
        <source>PHPUnit</source>
        <translation>PHPUnit</translation>
    </message>
    <message>
        <source>A development tool left on a server, which executes the code that it receives.</source>
        <translation>遺留在伺服器上的開發工具，會執行收到的程式碼。</translation>
    </message>
    <message>
        <source>Atlassian Confluence</source>
        <translation>Atlassian Confluence</translation>
    </message>
    <message>
        <source>An OGNL expression, or the creation of an administrator.</source>
        <translation>OGNL 運算式，或建立管理員帳號。</translation>
    </message>
    <message>
        <source>Citrix ADC</source>
        <translation>Citrix ADC</translation>
    </message>
    <message>
        <source>A path traversal on a gateway.</source>
        <translation>針對閘道的路徑遍歷。</translation>
    </message>
    <message>
        <source>F5 BIG-IP</source>
        <translation>F5 BIG-IP</translation>
    </message>
    <message>
        <source>Access to the administration without a password.</source>
        <translation>無需密碼即可存取管理功能。</translation>
    </message>
    <message>
        <source>Fortinet VPN file reading</source>
        <translation>Fortinet VPN 檔案讀取</translation>
    </message>
    <message>
        <source>Reads the sessions of a VPN gateway.</source>
        <translation>讀取 VPN 閘道的工作階段。</translation>
    </message>
    <message>
        <source>Pulse Secure file reading</source>
        <translation>Pulse Secure 檔案讀取</translation>
    </message>
    <message>
        <source>Reads any file of a VPN gateway.</source>
        <translation>讀取 VPN 閘道的任意檔案。</translation>
    </message>
    <message>
        <source>ProxyShell</source>
        <translation>ProxyShell</translation>
    </message>
    <message>
        <source>Access to the internal services of Microsoft Exchange.</source>
        <translation>存取 Microsoft Exchange 的內部服務。</translation>
    </message>
    <message>
        <source>VMware vCenter upload</source>
        <translation>VMware vCenter 上傳</translation>
    </message>
    <message>
        <source>Sends a program to the server.</source>
        <translation>將程式傳送至伺服器。</translation>
    </message>
    <message>
        <source>Oracle WebLogic</source>
        <translation>Oracle WebLogic</translation>
    </message>
    <message>
        <source>Reaches the administration console without a password.</source>
        <translation>無需密碼即可進入管理主控台。</translation>
    </message>
    <message>
        <source>Drupalgeddon 2</source>
        <translation>Drupalgeddon 2</translation>
    </message>
    <message>
        <source>A form field that Drupal executes.</source>
        <translation>會被 Drupal 執行的表單欄位。</translation>
    </message>
    <message>
        <source>ThinkPHP</source>
        <translation>ThinkPHP</translation>
    </message>
    <message>
        <source>Calls a function of PHP through the address.</source>
        <translation>透過網址呼叫 PHP 函式。</translation>
    </message>
    <message>
        <source>GPON router</source>
        <translation>GPON 路由器</translation>
    </message>
    <message>
        <source>Commands sent to a home router.</source>
        <translation>傳送至家用路由器的命令。</translation>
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
        <translation>透過 UPnP 傳送至路由器的命令。</translation>
    </message>
    <message>
        <source>Huawei HG532</source>
        <translation>Huawei HG532</translation>
    </message>
    <message>
        <source>Commands sent to a router through its update service.</source>
        <translation>透過更新服務傳送至路由器的命令。</translation>
    </message>
    <message>
        <source>Elasticsearch script</source>
        <translation>Elasticsearch 指令碼</translation>
    </message>
    <message>
        <source>A script that leaves its sandbox.</source>
        <translation>可逃逸出沙箱的指令碼。</translation>
    </message>
    <message>
        <source>Jenkins file reading</source>
        <translation>Jenkins 檔案讀取</translation>
    </message>
    <message>
        <source>Reads the files of the server through the command line interface.</source>
        <translation>透過命令列介面讀取伺服器的檔案。</translation>
    </message>
    <message>
        <source>TeamCity authentication bypass</source>
        <translation>TeamCity 驗證繞過</translation>
    </message>
    <message>
        <source>Creates an administrator without a password.</source>
        <translation>無需密碼即可建立管理員。</translation>
    </message>
    <message>
        <source>ScreenConnect setup</source>
        <translation>ScreenConnect 初始設定</translation>
    </message>
    <message>
        <source>Starts the first configuration again to create an administrator.</source>
        <translation>重新啟動初始設定，以建立管理員。</translation>
    </message>
    <message>
        <source>PAN-OS GlobalProtect</source>
        <translation>PAN-OS GlobalProtect</translation>
    </message>
    <message>
        <source>A session name that becomes a command.</source>
        <translation>會變成命令的工作階段名稱。</translation>
    </message>
    <message>
        <source>Apache ActiveMQ</source>
        <translation>Apache ActiveMQ</translation>
    </message>
    <message>
        <source>A message that loads a configuration from the attacker.</source>
        <translation>從攻擊者處載入設定的訊息。</translation>
    </message>
    <message>
        <source>MOVEit Transfer</source>
        <translation>MOVEit Transfer</translation>
    </message>
    <message>
        <source>A forged header that reaches the database.</source>
        <translation>可觸及資料庫的偽造標頭。</translation>
    </message>
    <message>
        <source>Command in an address</source>
        <translation>網址中的命令</translation>
    </message>
    <message>
        <source>A shell command hidden in the address of a page.</source>
        <translation>隱藏在網頁網址中的 shell 命令。</translation>
    </message>
    <message>
        <source>Path traversal</source>
        <translation>路徑遍歷</translation>
    </message>
    <message>
        <source>An address that tries to leave the directory of the site.</source>
        <translation>試圖跳脫網站目錄的網址。</translation>
    </message>
    <message>
        <source>SQL injection</source>
        <translation>SQL 注入</translation>
    </message>
    <message>
        <source>A database request hidden in the address of a page.</source>
        <translation>隱藏在網頁網址中的資料庫查詢。</translation>
    </message>
    <message>
        <source>EternalBlue</source>
        <translation>EternalBlue</translation>
    </message>
    <message>
        <source>An obsolete SMBv1 transaction, as used by WannaCry.</source>
        <translation>已淘汰的 SMBv1 交易，WannaCry 曾使用此手法。</translation>
    </message>
    <message>
        <source>SMBv1 transaction session setup</source>
        <translation>SMBv1 交易工作階段設定</translation>
    </message>
    <message>
        <source>The message by which the DoublePulsar implant is contacted.</source>
        <translation>用於與 DoublePulsar 植入程式通訊的訊息。</translation>
    </message>
    <message>
        <source>SMBGhost</source>
        <translation>SMBGhost</translation>
    </message>
    <message>
        <source>A compressed SMB message, which can overflow the memory of Windows 10.</source>
        <translation>壓縮的 SMB 訊息，可能使 Windows 10 發生記憶體溢位。</translation>
    </message>
    <message>
        <source>BlueKeep</source>
        <translation>BlueKeep</translation>
    </message>
    <message>
        <source>A reserved channel opened too early in a remote desktop session.</source>
        <translation>在遠端桌面工作階段中過早開啟的保留通道。</translation>
    </message>
    <message>
        <source>SQL Slammer</source>
        <translation>SQL Slammer</translation>
    </message>
    <message>
        <source>The worm that spreads through SQL Server Resolution.</source>
        <translation>透過 SQL Server Resolution 散播的蠕蟲。</translation>
    </message>
    <message>
        <source>Redis takeover</source>
        <translation>Redis 接管</translation>
    </message>
    <message>
        <source>Changes the files of Redis to write a program on the computer.</source>
        <translation>變更 Redis 的檔案，以便在電腦上寫入程式。</translation>
    </message>
    <message>
        <source>vsftpd back door</source>
        <translation>vsftpd 後門</translation>
    </message>
    <message>
        <source>The user name that opens a hidden access in a modified version of vsftpd.</source>
        <translation>在遭竄改的 vsftpd 版本中，可開啟隱藏存取的使用者名稱。</translation>
    </message>
    <message>
        <source>ProFTPD copy</source>
        <translation>ProFTPD 複製</translation>
    </message>
    <message>
        <source>Copies files without a password.</source>
        <translation>無需密碼即可複製檔案。</translation>
    </message>
    <message>
        <source>libssh authentication bypass</source>
        <translation>libssh 驗證繞過</translation>
    </message>
    <message>
        <source>The client announces that it is already authenticated.</source>
        <translation>用戶端宣稱自己已通過驗證。</translation>
    </message>
    <message>
        <source>Docker without a password</source>
        <translation>無密碼保護的 Docker</translation>
    </message>
    <message>
        <source>Creates a container through the unprotected interface of Docker.</source>
        <translation>透過未受保護的 Docker 介面建立容器。</translation>
    </message>
</context>
<context>
    <name>netguard::ComputerPage</name>
    <message>
        <source>Computer</source>
        <translation>電腦</translation>
    </message>
    <message>
        <source>Resistance of the system to attacks by the network and by USB. Every correction can be undone.</source>
        <translation>系統抵禦網路與 USB 攻擊的能力。每項修正都可以復原。</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>重新檢查</translation>
    </message>
    <message>
        <source>Network</source>
        <translation>網路</translation>
    </message>
    <message>
        <source>USB</source>
        <translation>USB</translation>
    </message>
    <message>
        <source>%1 of %2 controls succeed</source>
        <translation>已通過 %1 項檢查（共 %2 項）</translation>
    </message>
    <message>
        <source>Current state: %1</source>
        <translation>目前狀態：%1</translation>
    </message>
    <message>
        <source>Correction: %1</source>
        <translation>修正方式：%1</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>復原</translation>
    </message>
    <message>
        <source>Correct…</source>
        <translation>修正…</translation>
    </message>
    <message>
        <source>Correct</source>
        <translation>修正</translation>
    </message>
    <message>
        <source>This file will be created: %1</source>
        <translation>將建立此檔案：%1</translation>
    </message>
</context>
<context>
    <name>netguard::DashboardPage</name>
    <message>
        <source>Dashboard</source>
        <translation>儀表板</translation>
    </message>
    <message>
        <source>Protection and traffic of this computer in real time.</source>
        <translation>即時顯示這台電腦的防護狀態與流量。</translation>
    </message>
    <message>
        <source>Reachable ports</source>
        <translation>可連線的連接埠</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>已封鎖的連線</translation>
    </message>
    <message>
        <source>Attacks in 24 hours</source>
        <translation>24 小時內的攻擊</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>漏洞</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>流量</translation>
    </message>
    <message>
        <source>Latest blocked flows</source>
        <translation>最近封鎖的連線</translation>
    </message>
    <message>
        <source>Open a flow to accept it, to refuse it or to examine it.</source>
        <translation>開啟連線項目即可接受、拒絕或檢視。</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>詳細資料</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>停用防火牆</translation>
    </message>
    <message>
        <source>Activate the firewall</source>
        <translation>啟用防火牆</translation>
    </message>
    <message>
        <source>%1 deserve your attention</source>
        <translation>%1 個需要注意</translation>
    </message>
    <message>
        <source>No sensitive service</source>
        <translation>沒有敏感服務</translation>
    </message>
    <message>
        <source>%1 incoming, %2 outgoing</source>
        <translation>傳入 %1，傳出 %2</translation>
    </message>
    <message>
        <source>See the details</source>
        <translation>查看詳細資料</translation>
    </message>
    <message>
        <source>Nothing suspicious</source>
        <translation>沒有可疑活動</translation>
    </message>
    <message>
        <source>Not updated yet</source>
        <translation>尚未更新</translation>
    </message>
    <message>
        <source>%1 used by attackers</source>
        <translation>%1 個正遭攻擊者利用</translation>
    </message>
    <message>
        <source>%1 can be corrected now</source>
        <translation>%1 個現在可以修正</translation>
    </message>
    <message>
        <source>Not protected</source>
        <translation>未受保護</translation>
    </message>
    <message>
        <source>The service is not running.</source>
        <translation>服務未執行。</translation>
    </message>
    <message>
        <source>Reading the state…</source>
        <translation>正在讀取狀態…</translation>
    </message>
    <message>
        <source>The traffic is not observed</source>
        <translation>未監測流量</translation>
    </message>
    <message>
        <source>The firewall is not active</source>
        <translation>防火牆未啟用</translation>
    </message>
    <message>
        <source>The traffic is observed, but nothing is blocked.</source>
        <translation>已監測流量，但未封鎖任何內容。</translation>
    </message>
    <message>
        <source>Attacks were detected today</source>
        <translation>今天偵測到攻擊</translation>
    </message>
    <message>
        <source>Read the page &quot;Threats&quot;.</source>
        <translation>請查看「威脅」頁面。</translation>
    </message>
    <message>
        <source>Blocked flows wait for your decision</source>
        <translation>已封鎖的連線正在等待您決定</translation>
    </message>
    <message>
        <source>Protected by another configuration</source>
        <translation>由其他設定保護</translation>
    </message>
    <message>
        <source>%1 already filters on this computer. Its own rules apply.</source>
        <translation>%1 已在此電腦上進行過濾，並套用其自身的規則。</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>稽核模式</translation>
    </message>
    <message>
        <source>The refused flows are recorded, but accepted.</source>
        <translation>被拒絕的連線會被記錄，但仍會放行。</translation>
    </message>
    <message>
        <source>The network is protected</source>
        <translation>網路已受保護</translation>
    </message>
    <message>
        <source>The firewall is active, with %1.</source>
        <translation>防火牆已啟用，使用 %1。</translation>
    </message>
</context>
<context>
    <name>netguard::FirewallDialog</name>
    <message>
        <source>Activate the firewall</source>
        <translation>啟用防火牆</translation>
    </message>
    <message>
        <source>The connections that other computers start will be refused, except those of the services that you keep below. What you start yourself continues to work.</source>
        <translation>其他電腦主動建立的連線將被拒絕，但您在下方保留的服務除外。由您主動建立的連線仍可正常運作。</translation>
    </message>
    <message>
        <source>Services that stay reachable</source>
        <translation>保持可連線的服務</translation>
    </message>
    <message>
        <source>Reading the ports…</source>
        <translation>正在讀取連接埠…</translation>
    </message>
    <message>
        <source>Engine: %1. You will have %2 seconds to confirm that everything works. Without an answer, the firewall is undone.</source>
        <translation>引擎：%1。您有 %2 秒的時間可確認一切正常。若未確認，防火牆變更將會復原。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>啟用</translation>
    </message>
    <message>
        <source>No program waits for connections from the network.</source>
        <translation>沒有程式在等待來自網路的連線。</translation>
    </message>
</context>
<context>
    <name>netguard::FlowDialog</name>
    <message>
        <source>Blocked flow</source>
        <translation>已封鎖的連線</translation>
    </message>
    <message>
        <source>%1 wants to reach %2 on this computer</source>
        <translation>%1 想要連線到這台電腦的 %2</translation>
    </message>
    <message>
        <source>This computer wants to reach %2 on %1</source>
        <translation>這台電腦想要連線到 %1 的 %2</translation>
    </message>
    <message>
        <source>%3 wants to reach %2 on %1</source>
        <translation>%3 想要連線到 %1 的 %2</translation>
    </message>
    <message>
        <source>Risk: %1</source>
        <translation>風險：%1</translation>
    </message>
    <message>
        <source>Your decision applies to</source>
        <translation>您的決定適用於</translation>
    </message>
    <message>
        <source>only this remote computer (%1)</source>
        <translation>僅此遠端電腦 (%1)</translation>
    </message>
    <message>
        <source>only this service (%1)</source>
        <translation>僅此服務 (%1)</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>永久</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>直到服務重新啟動</translation>
    </message>
    <message>
        <source>For 10 minutes</source>
        <translation>10 分鐘</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1 小時</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>1 天</translation>
    </message>
    <message>
        <source>Refuse and block</source>
        <translation>拒絕並封鎖</translation>
    </message>
    <message>
        <source>OK, I accept it</source>
        <translation>好，我接受</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Highest layer</source>
        <translation>最高層級</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>來源</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>目的地</translation>
    </message>
    <message>
        <source>Name of the remote computer</source>
        <translation>遠端電腦名稱</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <source>System of the remote computer</source>
        <translation>遠端電腦的系統</translation>
    </message>
    <message>
        <source>probably %1 (%2)</source>
        <translation>可能是 %1（%2）</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>程式</translation>
    </message>
    <message>
        <source>unknown, it already ended</source>
        <translation>未知，程式已結束</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>帳號</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>網路介面</translation>
    </message>
    <message>
        <source>Attempts</source>
        <translation>嘗試次數</translation>
    </message>
    <message>
        <source>%1, the last one at %2</source>
        <translation>%1 次，最後一次於 %2</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>稽核模式</translation>
    </message>
    <message>
        <source>this flow was recorded, but not blocked</source>
        <translation>此連線已記錄，但未封鎖</translation>
    </message>
    <message>
        <source>This engine only gives the header of the packet.</source>
        <translation>此引擎僅提供封包標頭。</translation>
    </message>
    <message>
        <source>Less information</source>
        <translation>顯示較少資訊</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>顯示更多資訊</translation>
    </message>
</context>
<context>
    <name>netguard::FlowTable</name>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>遠端電腦</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>服務</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>程式</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>次數</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>風險</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>最後時間</translation>
    </message>
    <message>
        <source>Decision</source>
        <translation>決定</translation>
    </message>
    <message>
        <source>No blocked flow.</source>
        <translation>沒有已封鎖的連線。</translation>
    </message>
</context>
<context>
    <name>netguard::HistoryPage</name>
    <message>
        <source>History</source>
        <translation>歷史記錄</translation>
    </message>
    <message>
        <source>Every change of the protection, with its author.</source>
        <translation>防護的每一項變更及其執行者。</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>搜尋</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>時間</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>事件</translation>
    </message>
    <message>
        <source>Subject</source>
        <translation>對象</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>執行者</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>詳細資料</translation>
    </message>
    <message>
        <source>Nothing happened yet.</source>
        <translation>尚無任何記錄。</translation>
    </message>
    <message>
        <source>Older events</source>
        <translation>較舊的事件</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>服務</translation>
    </message>
</context>
<context>
    <name>netguard::KnockDialog</name>
    <message>
        <source>Enabled</source>
        <translation>已啟用</translation>
    </message>
    <message>
        <source>Edit the sequence</source>
        <translation>編輯序列</translation>
    </message>
    <message>
        <source>Add a sequence</source>
        <translation>新增序列</translation>
    </message>
    <message>
        <source>Recognition</source>
        <translation>辨識方式</translation>
    </message>
    <message>
        <source>Sequence of ports</source>
        <translation>連接埠序列</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>簽署封包</translation>
    </message>
    <message>
        <source>Random</source>
        <translation>隨機產生</translation>
    </message>
    <message>
        <source> seconds</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>方法</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>步驟</translation>
    </message>
    <message>
        <source>Maximum duration</source>
        <translation>最長時間</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>金鑰</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>動作</translation>
    </message>
    <message>
        <source>None</source>
        <translation>無</translation>
    </message>
    <message>
        <source>None. For example /usr/local/sbin/my-script</source>
        <translation>無。例如 /usr/local/sbin/my-script</translation>
    </message>
    <message>
        <source>Port to open for the sender</source>
        <translation>為傳送者開放的連接埠</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Open during</source>
        <translation>開放時間</translation>
    </message>
    <message>
        <source>Program to start</source>
        <translation>要啟動的程式</translation>
    </message>
    <message>
        <source>Arguments</source>
        <translation>引數</translation>
    </message>
    <message>
        <source>With the account</source>
        <translation>執行帳號</translation>
    </message>
    <message>
        <source>The program and its directories must belong to root. It starts without a shell, and receives the address of the sender in the variable KNOCK_SOURCE.</source>
        <translation>程式及其所在目錄必須屬於 root。程式不經 shell 直接啟動，並透過變數 KNOCK_SOURCE 取得傳送者的位址。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>儲存</translation>
    </message>
    <message>
        <source>One UDP port. Copy the key in a private file of the other computer, then run: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. Both clocks must agree.</source>
        <translation>一個 UDP 連接埠。請將金鑰複製到另一台電腦的私人檔案中，然後執行：networkguard-manager-cli knock HOST udp:PORT --secret-file FILE。兩台電腦的時鐘必須一致。</translation>
    </message>
    <message>
        <source>Between 3 and 10 ports, not in order. From the other computer: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</source>
        <translation>3 到 10 個連接埠，且不可依序排列。從另一台電腦執行：networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</translation>
    </message>
</context>
<context>
    <name>netguard::KnockPage</name>
    <message>
        <source>Port knocking</source>
        <translation>連接埠敲門</translation>
    </message>
    <message>
        <source>A secret sequence of packets opens a port for its sender, or starts a program. Somebody who observes the network can repeat a sequence. A signed packet has no such weakness. In both cases, keep the usual authentication of the service.</source>
        <translation>以一組祕密的封包序列為傳送者開放連接埠，或啟動程式。監聽網路的人可以重播序列，簽署封包則沒有這個弱點。無論採用哪一種，都請保留服務原有的驗證機制。</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>方法</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>步驟</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>動作</translation>
    </message>
    <message>
        <source>Last use</source>
        <translation>上次使用</translation>
    </message>
    <message>
        <source>State</source>
        <translation>狀態</translation>
    </message>
    <message>
        <source>No sequence. Reading them needs the rights of an administrator.</source>
        <translation>沒有序列。需要系統管理員權限才能讀取。</translation>
    </message>
    <message>
        <source>Show the sequences</source>
        <translation>顯示序列</translation>
    </message>
    <message>
        <source>Add a sequence…</source>
        <translation>新增序列…</translation>
    </message>
    <message>
        <source>Edit…</source>
        <translation>編輯…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Opens %1 %2 for %3 seconds</source>
        <translation>開放 %1 %2，持續 %3 秒</translation>
    </message>
    <message>
        <source>Starts %1</source>
        <translation>啟動 %1</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>簽署封包</translation>
    </message>
    <message>
        <source>Sequence</source>
        <translation>序列</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>已啟用</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>已停用</translation>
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
        <translation>儀表板</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>流量</translation>
    </message>
    <message>
        <source>Ports</source>
        <translation>連接埠</translation>
    </message>
    <message>
        <source>Rules</source>
        <translation>規則</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>威脅</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>連接埠敲門</translation>
    </message>
    <message>
        <source>Computer</source>
        <translation>電腦</translation>
    </message>
    <message>
        <source>History</source>
        <translation>歷史記錄</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Navigation</source>
        <translation>導覽</translation>
    </message>
    <message>
        <source>About</source>
        <translation>關於</translation>
    </message>
    <message>
        <source>Version, license and project page</source>
        <translation>版本、授權條款與專案網頁</translation>
    </message>
    <message>
        <source>The service is not running: the traffic is not observed, and nothing can be changed.</source>
        <translation>服務未執行：無法監看流量，也無法進行任何變更。</translation>
    </message>
    <message>
        <source>Start the service</source>
        <translation>啟動服務</translation>
    </message>
    <message>
        <source>Keep the firewall</source>
        <translation>保留防火牆</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>停用防火牆</translation>
    </message>
    <message>
        <source>Every service of this computer will be reachable from the network, and the blacklist will have no effect. Disable the firewall?</source>
        <translation>這台電腦的所有服務都將可從網路連線，黑名單也會失效。要停用防火牆嗎？</translation>
    </message>
    <message>
        <source>The firewall is active. Verify that your connections still work. Without a confirmation, it is undone in %1 seconds.</source>
        <translation>防火牆已啟用。請確認您的連線仍可正常運作。若未確認，將在 %1 秒後復原。</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>無法啟動服務。</translation>
    </message>
</context>
<context>
    <name>netguard::PortsPage</name>
    <message>
        <source>Ports</source>
        <translation>連接埠</translation>
    </message>
    <message>
        <source>Programs that wait for connections, and what another computer can reach. The measure connects to each port from an isolated network of this computer, through the firewall. It cannot see what your router blocks.</source>
        <translation>等待連線的程式，以及其他電腦可以連線的項目。測量時會從這台電腦上的隔離網路，經由防火牆連線到每個連接埠。無法得知您的路由器封鎖了什麼。</translation>
    </message>
    <message>
        <source>Measure from outside</source>
        <translation>從外部測量</translation>
    </message>
    <message>
        <source>Also show the ports of this computer only</source>
        <translation>同時顯示僅供本機使用的連接埠</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>連接埠</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>服務</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>位址</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>程式</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>帳號</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>防火牆</translation>
    </message>
    <message>
        <source>Seen from outside</source>
        <translation>從外部看到的狀態</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>風險</translation>
    </message>
    <message>
        <source>Advice</source>
        <translation>建議</translation>
    </message>
    <message>
        <source>No port waits for connections from the network.</source>
        <translation>沒有連接埠在等待來自網路的連線。</translation>
    </message>
    <message>
        <source>Measuring…</source>
        <translation>正在測量…</translation>
    </message>
    <message>
        <source>Last measure: %1</source>
        <translation>上次測量：%1</translation>
    </message>
    <message>
        <source>Not measured since the service started</source>
        <translation>服務啟動後尚未測量</translation>
    </message>
</context>
<context>
    <name>netguard::RuleDialog</name>
    <message>
        <source>Add a rule</source>
        <translation>新增規則</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>永久</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>直到服務重新啟動</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1 小時</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>1 天</translation>
    </message>
    <message>
        <source>Any. For example 192.0.2.0/24 or 2001:db8::1</source>
        <translation>任意。例如 192.0.2.0/24 或 2001:db8::1</translation>
    </message>
    <message>
        <source>Any. For example 443 or 8000-8010</source>
        <translation>任意。例如 443 或 8000-8010</translation>
    </message>
    <message>
        <source>Any. For example eth0</source>
        <translation>任意。例如 eth0</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>動作</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>遠端電腦</translation>
    </message>
    <message>
        <source>Destination port</source>
        <translation>目的地連接埠</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>網路介面</translation>
    </message>
    <message>
        <source>Local account</source>
        <translation>本機帳號</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>有效期限</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>註解</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>新增</translation>
    </message>
</context>
<context>
    <name>netguard::RulesPage</name>
    <message>
        <source>Rules</source>
        <translation>規則</translation>
    </message>
    <message>
        <source>What the firewall accepts and refuses. The blacklist has priority over the whitelist.</source>
        <translation>防火牆接受與拒絕的項目。黑名單優先於白名單。</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>防火牆</translation>
    </message>
    <message>
        <source>Incoming flows without a rule</source>
        <translation>沒有對應規則的傳入連線</translation>
    </message>
    <message>
        <source>Outgoing flows without a rule</source>
        <translation>沒有對應規則的傳出連線</translation>
    </message>
    <message>
        <source>Block the refused flows</source>
        <translation>封鎖被拒絕的連線</translation>
    </message>
    <message>
        <source>Audit: record them without blocking</source>
        <translation>稽核：僅記錄，不封鎖</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>模式</translation>
    </message>
    <message>
        <source>Answer to ping</source>
        <translation>回應 ping</translation>
    </message>
    <message>
        <source>Discover printers and devices of the local network (mDNS, SSDP)</source>
        <translation>探索區域網路中的印表機與裝置（mDNS、SSDP）</translation>
    </message>
    <message>
        <source>Filtering engine</source>
        <translation>篩選引擎</translation>
    </message>
    <message>
        <source>Technique that applies the rules. A missing engine is installed when you choose it. The rules move to the new engine without any unprotected moment.</source>
        <translation>套用規則所用的技術。選擇尚未安裝的引擎時會自動安裝。規則會移轉至新引擎，期間防護不中斷。</translation>
    </message>
    <message>
        <source>Show the generated configuration</source>
        <translation>顯示產生的設定</translation>
    </message>
    <message>
        <source>Generated configuration</source>
        <translation>產生的設定</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>遠端電腦</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>連接埠</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>有效期限</translation>
    </message>
    <message>
        <source>Origin</source>
        <translation>建立方式</translation>
    </message>
    <message>
        <source>State</source>
        <translation>狀態</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>註解</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>白名單</translation>
    </message>
    <message>
        <source>No rule. The connections that you start yourself always work.</source>
        <translation>沒有規則。您主動建立的連線一律可正常運作。</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>黑名單</translation>
    </message>
    <message>
        <source>Nothing is explicitly refused.</source>
        <translation>沒有明確拒絕的項目。</translation>
    </message>
    <message>
        <source>Add a rule…</source>
        <translation>新增規則…</translation>
    </message>
    <message>
        <source>Enable or disable</source>
        <translation>啟用或停用</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>The firewall is active.</source>
        <translation>防火牆已啟用。</translation>
    </message>
    <message>
        <source>The firewall is not active. The rules are ready, but they have no effect.</source>
        <translation>防火牆未啟用。規則已就緒，但沒有作用。</translation>
    </message>
    <message>
        <source>Disable</source>
        <translation>停用</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>啟用</translation>
    </message>
    <message>
        <source>recommended here</source>
        <translation>建議在此使用</translation>
    </message>
    <message>
        <source>already active</source>
        <translation>已在使用中</translation>
    </message>
    <message>
        <source>installing…</source>
        <translation>正在安裝…</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>已安裝</translation>
    </message>
    <message>
        <source>installed when you choose it</source>
        <translation>選擇後安裝</translation>
    </message>
    <message>
        <source>not available</source>
        <translation>無法使用</translation>
    </message>
    <message>
        <source>Install %1</source>
        <translation>安裝 %1</translation>
    </message>
    <message>
        <source>%1 is not installed. Install its package now with the package manager of the system?</source>
        <translation>尚未安裝 %1。要立即使用系統的套件管理員安裝其套件嗎？</translation>
    </message>
    <message>
        <source>Until %1</source>
        <translation>直到 %1</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>已啟用</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>已停用</translation>
    </message>
</context>
<context>
    <name>netguard::SettingsPage</name>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Observation, updates, SSH notice and appearance.</source>
        <translation>監看、更新、SSH 告示與外觀。</translation>
    </message>
    <message>
        <source>Some settings were changed.</source>
        <translation>部分設定已變更。</translation>
    </message>
    <message>
        <source>Cancel the changes</source>
        <translation>取消變更</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>儲存</translation>
    </message>
    <message>
        <source>Observation and defense</source>
        <translation>監看與防禦</translation>
    </message>
    <message>
        <source>Examine the content of the unencrypted connections</source>
        <translation>檢查未加密連線的內容</translation>
    </message>
    <message>
        <source>Recognizes the attacks against web servers and other services. Nothing is recorded except the attacks.</source>
        <translation>可辨識針對網頁伺服器及其他服務的攻擊。除了攻擊之外，不會記錄任何內容。</translation>
    </message>
    <message>
        <source>Look up the names of the remote computers</source>
        <translation>查詢遠端電腦的名稱</translation>
    </message>
    <message>
        <source>The name server of the network receives these questions</source>
        <translation>這些查詢會傳送至網路的名稱伺服器</translation>
    </message>
    <message>
        <source>Record the accesses in both directions</source>
        <translation>記錄雙向的存取</translation>
    </message>
    <message>
        <source>Also written in /var/log/networkguard-manager/access.log</source>
        <translation>同時寫入 /var/log/networkguard-manager/access.log</translation>
    </message>
    <message>
        <source>Keep the history during</source>
        <translation>歷史記錄保留時間</translation>
    </message>
    <message>
        <source> days</source>
        <translation> 天</translation>
    </message>
    <message>
        <source>Block the source of a serious attack during</source>
        <translation>嚴重攻擊來源的封鎖時間</translation>
    </message>
    <message>
        <source> minutes</source>
        <translation> 分鐘</translation>
    </message>
    <message>
        <source>Never</source>
        <translation>從未</translation>
    </message>
    <message>
        <source>Only an address that completed a connection is blocked, because the others can be forged. The router and the name servers are never blocked.</source>
        <translation>只會封鎖曾完成連線的位址，因為其他位址可能是偽造的。路由器與名稱伺服器絕不會被封鎖。</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>漏洞</translation>
    </message>
    <message>
        <source>Sources: CISA for the attacks in progress, FIRST for the probabilities, and OSV or the package manager for your packages.</source>
        <translation>資料來源：進行中的攻擊來自 CISA，機率來自 FIRST，您的套件資訊則來自 OSV 或套件管理員。</translation>
    </message>
    <message>
        <source>Update every</source>
        <translation>更新間隔</translation>
    </message>
    <message>
        <source> hours</source>
        <translation> 小時</translation>
    </message>
    <message>
        <source>Compare the installed packages with the vulnerabilities</source>
        <translation>將已安裝的套件與漏洞資料比對</translation>
    </message>
    <message>
        <source>On Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the network packages are sent to osv.dev</source>
        <translation>在 Debian、Ubuntu、Mint、Rocky 與 Alma 上，網路相關套件的名稱與版本會傳送至 osv.dev</translation>
    </message>
    <message>
        <source>SSH notice</source>
        <translation>SSH 告示</translation>
    </message>
    <message>
        <source>Tells the people who connect that this computer is monitored and protected in real time. The notice disappears when the service stops, so it stays true.</source>
        <translation>告知連線者這台電腦受到即時監看與保護。服務停止時告示會隨之消失，因此內容始終屬實。</translation>
    </message>
    <message>
        <source>Show the notice</source>
        <translation>顯示告示</translation>
    </message>
    <message>
        <source>Before the login</source>
        <translation>登入前</translation>
    </message>
    <message>
        <source>After the login</source>
        <translation>登入後</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>語言</translation>
    </message>
    <message>
        <source>Like the system</source>
        <translation>跟隨系統</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>淺色</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>深色</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>佈景主題</translation>
    </message>
    <message>
        <source>Notify me of the events</source>
        <translation>有事件時通知我</translation>
    </message>
    <message>
        <source>Open a window for each new blocked flow</source>
        <translation>每次有新的連線遭封鎖時開啟視窗</translation>
    </message>
    <message>
        <source>Keep running in the tray when the window is closed</source>
        <translation>關閉視窗後繼續在系統匣中執行</translation>
    </message>
    <message>
        <source>Start the tray icon when I log in</source>
        <translation>登入時啟動系統匣圖示</translation>
    </message>
    <message>
        <source>Without it, nobody asks you about a blocked flow until you open this window. It stays blocked.</source>
        <translation>若不啟用，在您開啟此視窗之前，不會詢問您如何處理已封鎖的連線。該連線會維持封鎖。</translation>
    </message>
    <message>
        <source>The settings are saved.</source>
        <translation>設定已儲存。</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>外觀</translation>
    </message>
</context>
<context>
    <name>netguard::Texts</name>
    <message>
        <source>Information</source>
        <translation>資訊</translation>
    </message>
    <message>
        <source>Low</source>
        <translation>低</translation>
    </message>
    <message>
        <source>Medium</source>
        <translation>中</translation>
    </message>
    <message>
        <source>High</source>
        <translation>高</translation>
    </message>
    <message>
        <source>Critical</source>
        <translation>嚴重</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <source>low confidence</source>
        <translation>低可信度</translation>
    </message>
    <message>
        <source>medium confidence</source>
        <translation>中可信度</translation>
    </message>
    <message>
        <source>high confidence</source>
        <translation>高可信度</translation>
    </message>
    <message>
        <source>To decide</source>
        <translation>待決定</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>白名單</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>黑名單</translation>
    </message>
    <message>
        <source>Allow</source>
        <translation>允許</translation>
    </message>
    <message>
        <source>Block silently</source>
        <translation>直接封鎖，不回應</translation>
    </message>
    <message>
        <source>Refuse with an answer</source>
        <translation>拒絕並回應</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>傳入</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>傳出</translation>
    </message>
    <message>
        <source>Permanent</source>
        <translation>永久</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>直到服務重新啟動</translation>
    </message>
    <message>
        <source>Temporary</source>
        <translation>暫時</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>開放</translation>
    </message>
    <message>
        <source>Closed</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Filtered</source>
        <translation>已過濾</translation>
    </message>
    <message>
        <source>Not measured</source>
        <translation>未測量</translation>
    </message>
    <message>
        <source>Protected</source>
        <translation>受保護</translation>
    </message>
    <message>
        <source>To improve</source>
        <translation>待改善</translation>
    </message>
    <message>
        <source>Vulnerable</source>
        <translation>易受攻擊</translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <source>Not concerned</source>
        <translation>不適用</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Other</source>
        <translation>其他</translation>
    </message>
    <message>
        <source>IPv4 and IPv6</source>
        <translation>IPv4 與 IPv6</translation>
    </message>
    <message>
        <source>Established</source>
        <translation>已建立</translation>
    </message>
    <message>
        <source>Connecting</source>
        <translation>正在連線</translation>
    </message>
    <message>
        <source>Closing</source>
        <translation>正在關閉</translation>
    </message>
    <message>
        <source>Layer 1, physical</source>
        <translation>第 1 層，實體層</translation>
    </message>
    <message>
        <source>Layer 2, data link</source>
        <translation>第 2 層，資料連結層</translation>
    </message>
    <message>
        <source>Layer 3, network</source>
        <translation>第 3 層，網路層</translation>
    </message>
    <message>
        <source>Layer 4, transport</source>
        <translation>第 4 層，傳輸層</translation>
    </message>
    <message>
        <source>Layer 5, session</source>
        <translation>第 5 層，會議層</translation>
    </message>
    <message>
        <source>Layer 6, presentation</source>
        <translation>第 6 層，表現層</translation>
    </message>
    <message>
        <source>Layer 7, application</source>
        <translation>第 7 層，應用層</translation>
    </message>
    <message>
        <source>Decision about a flow</source>
        <translation>對連線的決定</translation>
    </message>
    <message>
        <source>Activation of the firewall</source>
        <translation>啟用防火牆</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>連接埠敲門</translation>
    </message>
    <message>
        <source>Automatic defense</source>
        <translation>自動防禦</translation>
    </message>
    <message>
        <source>Added by hand</source>
        <translation>手動新增</translation>
    </message>
    <message>
        <source>Active firewall</source>
        <translation>防火牆已啟用</translation>
    </message>
    <message>
        <source>Without a firewall, every program that waits for connections can be reached from the network.</source>
        <translation>若沒有防火牆，所有等待連線的程式都能從網路連線。</translation>
    </message>
    <message>
        <source>Sensitive services reachable from the network</source>
        <translation>可從網路連線的敏感服務</translation>
    </message>
    <message>
        <source>Databases, shared folders and unencrypted services should only answer to this computer. The page &quot;Ports&quot; lists them.</source>
        <translation>資料庫、共用資料夾與未加密的服務應該只回應這台電腦。「連接埠」頁面會列出這些服務。</translation>
    </message>
    <message>
        <source>Known vulnerabilities of the network programs</source>
        <translation>網路程式的已知漏洞</translation>
    </message>
    <message>
        <source>Install the updates of the system. The page &quot;Threats&quot; gives the details.</source>
        <translation>請安裝系統更新。詳細資料請見「威脅」頁面。</translation>
    </message>
    <message>
        <source>Protection against SYN floods</source>
        <translation>防範 SYN 洪水攻擊</translation>
    </message>
    <message>
        <source>The kernel keeps accepting real connections during a flood of false ones.</source>
        <translation>即使遭受大量偽造連線的洪水攻擊，核心仍會繼續接受真正的連線。</translation>
    </message>
    <message>
        <source>Redirections of routes refused</source>
        <translation>拒絕路由重新導向</translation>
    </message>
    <message>
        <source>Another computer of the network could otherwise send your traffic through itself.</source>
        <translation>否則，網路上的其他電腦可能會讓您的流量經由它傳送。</translation>
    </message>
    <message>
        <source>Source routing refused</source>
        <translation>拒絕來源路由</translation>
    </message>
    <message>
        <source>The sender of a packet should never choose its path.</source>
        <translation>封包的傳送者不應自行選擇傳輸路徑。</translation>
    </message>
    <message>
        <source>Forged source addresses refused</source>
        <translation>拒絕偽造的來源位址</translation>
    </message>
    <message>
        <source>The kernel verifies that an answer would leave through the interface where the packet arrived.</source>
        <translation>核心會確認回應封包將從原封包抵達的介面送出。</translation>
    </message>
    <message>
        <source>No answer to broadcast pings</source>
        <translation>不回應廣播 ping</translation>
    </message>
    <message>
        <source>This computer cannot be used to amplify a Smurf attack.</source>
        <translation>這台電腦無法被利用來放大 Smurf 攻擊。</translation>
    </message>
    <message>
        <source>ARP answers limited to each interface</source>
        <translation>ARP 回應僅限於各自的介面</translation>
    </message>
    <message>
        <source>Prevents another network from learning or taking the addresses of this computer.</source>
        <translation>防止其他網路得知或奪取這台電腦的位址。</translation>
    </message>
    <message>
        <source>Rare network protocols disabled</source>
        <translation>已停用罕見的網路通訊協定</translation>
    </message>
    <message>
        <source>DCCP, TIPC, RDS and similar protocols had serious vulnerabilities, and almost nobody uses them.</source>
        <translation>DCCP、TIPC、RDS 及類似的通訊協定曾出現嚴重漏洞，而且幾乎沒有人使用。</translation>
    </message>
    <message>
        <source>No routing between networks</source>
        <translation>不在網路之間進行路由</translation>
    </message>
    <message>
        <source>This computer passes traffic from one network to another. This is only useful for a router, a VPN server or containers.</source>
        <translation>這台電腦會將流量從一個網路轉送到另一個網路。這只對路由器、VPN 伺服器或容器有用。</translation>
    </message>
    <message>
        <source>SSH: no direct login as root</source>
        <translation>SSH：禁止以 root 直接登入</translation>
    </message>
    <message>
        <source>An attacker knows this name. Log in with your account, then use sudo.</source>
        <translation>攻擊者知道這個名稱。請以您的帳號登入，再使用 sudo。</translation>
    </message>
    <message>
        <source>SSH: keys instead of passwords</source>
        <translation>SSH：使用金鑰取代密碼</translation>
    </message>
    <message>
        <source>A password can be guessed by repeated attempts, a key cannot.</source>
        <translation>密碼可能因反覆嘗試而被猜中，金鑰則不會。</translation>
    </message>
    <message>
        <source>USBGuard active</source>
        <translation>USBGuard 已啟用</translation>
    </message>
    <message>
        <source>Without it, any USB device is accepted, including a false keyboard that types commands.</source>
        <translation>若沒有它，任何 USB 裝置都會被接受，包括會自動輸入指令的假鍵盤。</translation>
    </message>
    <message>
        <source>New USB devices wait for an authorization</source>
        <translation>新的 USB 裝置須等待授權</translation>
    </message>
    <message>
        <source>Every controller accepts the new devices at once. USBGuard changes this safely, without blocking your keyboard.</source>
        <translation>目前所有控制器都會立即接受新裝置。USBGuard 可以安全地改變這項行為，而不會封鎖您的鍵盤。</translation>
    </message>
    <message>
        <source>Rare USB drivers disabled</source>
        <translation>已停用罕見的 USB 驅動程式</translation>
    </message>
    <message>
        <source>A forged device can load these old drivers and attack their errors.</source>
        <translation>偽造的裝置可能會載入這些舊驅動程式，並利用其中的錯誤。</translation>
    </message>
    <message>
        <source>No program starts from a USB drive</source>
        <translation>禁止從 USB 磁碟啟動程式</translation>
    </message>
    <message>
        <source>The drives are mounted without the right to execute files.</source>
        <translation>掛載磁碟時不給予執行檔案的權限。</translation>
    </message>
    <message>
        <source>Limited actions for an injected keyboard</source>
        <translation>限制注入式鍵盤可執行的動作</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel that an attack by USB can use.</source>
        <translation>限制 USB 攻擊可能利用的系統按鍵與核心資訊。</translation>
    </message>
    <message>
        <source>Thunderbolt devices controlled</source>
        <translation>Thunderbolt 裝置受到控管</translation>
    </message>
    <message>
        <source>A Thunderbolt or USB4 device can otherwise read the memory directly.</source>
        <translation>否則，Thunderbolt 或 USB4 裝置可以直接讀取記憶體。</translation>
    </message>
    <message>
        <source>Memory protected by an IOMMU</source>
        <translation>記憶體受 IOMMU 保護</translation>
    </message>
    <message>
        <source>Enable VT-d or AMD-Vi in the firmware. It limits the memory that a device can read.</source>
        <translation>請在韌體中啟用 VT-d 或 AMD-Vi。它會限制裝置可以讀取的記憶體。</translation>
    </message>
    <message>
        <source>Kernel locked down</source>
        <translation>核心已鎖定</translation>
    </message>
    <message>
        <source>Even an administrator cannot modify the running kernel. Secure Boot usually enables it.</source>
        <translation>即使是系統管理員也無法修改執行中的核心。通常由 Secure Boot 啟用。</translation>
    </message>
    <message>
        <source>Secure Boot active</source>
        <translation>Secure Boot 已啟用</translation>
    </message>
    <message>
        <source>The computer refuses to start from a modified system or from an unknown USB drive.</source>
        <translation>電腦會拒絕從遭竄改的系統或未知的 USB 磁碟開機。</translation>
    </message>
    <message>
        <source>Safe values for the network stack of the kernel</source>
        <translation>核心網路堆疊使用安全的設定值</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare protocols</source>
        <translation>防止載入罕見的通訊協定</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare USB drivers</source>
        <translation>防止載入罕見的 USB 驅動程式</translation>
    </message>
    <message>
        <source>Mounts the USB drives without the right to execute</source>
        <translation>掛載 USB 磁碟時不給予執行權限</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel</source>
        <translation>限制系統按鍵與核心資訊</translation>
    </message>
    <message>
        <source>Firewall activated, waiting for the confirmation</source>
        <translation>防火牆已啟用，正在等待確認</translation>
    </message>
    <message>
        <source>Firewall confirmed</source>
        <translation>防火牆已確認</translation>
    </message>
    <message>
        <source>Firewall undone: nobody confirmed it</source>
        <translation>防火牆已復原：無人確認</translation>
    </message>
    <message>
        <source>Firewall disabled</source>
        <translation>防火牆已停用</translation>
    </message>
    <message>
        <source>The firewall could not be applied</source>
        <translation>無法套用防火牆</translation>
    </message>
    <message>
        <source>Filtering engine changed</source>
        <translation>篩選引擎已變更</translation>
    </message>
    <message>
        <source>Installation of a filtering engine</source>
        <translation>安裝篩選引擎</translation>
    </message>
    <message>
        <source>Rule added</source>
        <translation>已新增規則</translation>
    </message>
    <message>
        <source>Rule removed</source>
        <translation>已移除規則</translation>
    </message>
    <message>
        <source>Rule enabled</source>
        <translation>已啟用規則</translation>
    </message>
    <message>
        <source>Rule disabled</source>
        <translation>已停用規則</translation>
    </message>
    <message>
        <source>Settings changed</source>
        <translation>設定已變更</translation>
    </message>
    <message>
        <source>The SSH notice could not be installed</source>
        <translation>無法安裝 SSH 告示</translation>
    </message>
    <message>
        <source>Vulnerabilities updated</source>
        <translation>漏洞資料已更新</translation>
    </message>
    <message>
        <source>The update of the vulnerabilities failed</source>
        <translation>漏洞資料更新失敗</translation>
    </message>
    <message>
        <source>Correction applied</source>
        <translation>已套用修正</translation>
    </message>
    <message>
        <source>Correction undone</source>
        <translation>已復原修正</translation>
    </message>
    <message>
        <source>Port knocking sequence saved</source>
        <translation>連接埠敲門序列已儲存</translation>
    </message>
    <message>
        <source>Port knocking sequence removed</source>
        <translation>連接埠敲門序列已移除</translation>
    </message>
    <message>
        <source>Port knocking sequence recognized</source>
        <translation>已辨識連接埠敲門序列</translation>
    </message>
    <message>
        <source>Port knocking: the action failed</source>
        <translation>連接埠敲門：動作執行失敗</translation>
    </message>
    <message>
        <source>Only for this computer</source>
        <translation>僅供這台電腦使用</translation>
    </message>
    <message>
        <source>Reachable from the network</source>
        <translation>可從網路連線</translation>
    </message>
    <message>
        <source>Remote access: use keys rather than passwords</source>
        <translation>遠端存取：請使用金鑰而非密碼</translation>
    </message>
    <message>
        <source>Unencrypted: passwords can be read on the network</source>
        <translation>未加密：密碼可能在網路上被讀取</translation>
    </message>
    <message>
        <source>Internal service: it should only answer to this computer</source>
        <translation>內部服務：應該只回應這台電腦</translation>
    </message>
    <message>
        <source>Useful on the local network, dangerous on the Internet</source>
        <translation>在區域網路中有用，在網際網路上則有危險</translation>
    </message>
    <message>
        <source>This computer already attacked yours during the last 7 days</source>
        <translation>此電腦在過去 7 天內曾攻擊您的電腦</translation>
    </message>
    <message>
        <source>The program is in a temporary directory, as malware often is</source>
        <translation>程式位於暫存目錄中，惡意軟體經常如此</translation>
    </message>
    <message>
        <source>The file of the program was deleted while it runs (this also happens after an update)</source>
        <translation>程式檔案在執行期間遭到刪除（更新後也會發生這種情況）</translation>
    </message>
    <message>
        <source>This port is often used by remote control tools</source>
        <translation>遠端控制工具經常使用此連接埠</translation>
    </message>
    <message>
        <source>This protocol should never leave the local network</source>
        <translation>此通訊協定不應離開區域網路</translation>
    </message>
    <message>
        <source>Attackers often look for this service</source>
        <translation>攻擊者經常尋找此服務</translation>
    </message>
    <message>
        <source>The remote computer is on the Internet</source>
        <translation>遠端電腦位於網際網路上</translation>
    </message>
    <message>
        <source>Announcement to the whole network, usually harmless</source>
        <translation>對整個網路的廣播通告，通常無害</translation>
    </message>
    <message>
        <source>nftables</source>
        <translation>nftables</translation>
    </message>
    <message>
        <source>Current engine of Linux. Every rule changes in one operation. All functions are available.</source>
        <translation>Linux 目前的引擎。所有規則在單一操作中一次變更。支援所有功能。</translation>
    </message>
    <message>
        <source>iptables</source>
        <translation>iptables</translation>
    </message>
    <message>
        <source>Older engine, for systems and tools that still use it.</source>
        <translation>較舊的引擎，適用於仍在使用它的系統與工具。</translation>
    </message>
    <message>
        <source>UFW</source>
        <translation>UFW</translation>
    </message>
    <message>
        <source>Usual firewall of Ubuntu and Linux Mint. Your existing UFW rules are kept. No audit mode.</source>
        <translation>Ubuntu 與 Linux Mint 常用的防火牆。會保留您現有的 UFW 規則。沒有稽核模式。</translation>
    </message>
    <message>
        <source>firewalld</source>
        <translation>firewalld</translation>
    </message>
    <message>
        <source>Usual firewall of Fedora and Red Hat. Your zones are kept. No rule by interface or by account.</source>
        <translation>Fedora 與 Red Hat 常用的防火牆。會保留您的區域。不支援依介面或帳號設定規則。</translation>
    </message>
    <message>
        <source>eBPF</source>
        <translation>eBPF</translation>
    </message>
    <message>
        <source>Program inside the kernel, before the other engines. At most 64 rules in each direction. Containers are filtered too.</source>
        <translation>在核心內執行的程式，先於其他引擎處理。每個方向最多 64 條規則。也會篩選容器的流量。</translation>
    </message>
    <message>
        <source>Administrator rights are required.</source>
        <translation>需要系統管理員權限。</translation>
    </message>
    <message>
        <source>The NetworkGuard Manager service does not answer.</source>
        <translation>NetworkGuard Manager 服務沒有回應。</translation>
    </message>
    <message>
        <source>This flow is not in the list anymore.</source>
        <translation>此連線已不在清單中。</translation>
    </message>
    <message>
        <source>Keep at least the address or the port: this rule would accept everything.</source>
        <translation>請至少保留位址或連接埠：否則此規則會接受所有連線。</translation>
    </message>
    <message>
        <source>This rule does not exist anymore.</source>
        <translation>此規則已不存在。</translation>
    </message>
    <message>
        <source>This sequence does not exist anymore.</source>
        <translation>此序列已不存在。</translation>
    </message>
    <message>
        <source>The firewall is already active.</source>
        <translation>防火牆已經啟用。</translation>
    </message>
    <message>
        <source>Nothing waits for a confirmation. The firewall may have been undone already.</source>
        <translation>沒有等待確認的項目。防火牆可能已經復原。</translation>
    </message>
    <message>
        <source>The filtering engine is not installed.</source>
        <translation>尚未安裝篩選引擎。</translation>
    </message>
    <message>
        <source>This engine has no audit mode. Choose nftables to use it.</source>
        <translation>此引擎沒有稽核模式。若要使用，請選擇 nftables。</translation>
    </message>
    <message>
        <source>Another change of the firewall is not finished.</source>
        <translation>防火牆的另一項變更尚未完成。</translation>
    </message>
    <message>
        <source>The engine is still missing after its installation.</source>
        <translation>安裝後仍找不到該引擎。</translation>
    </message>
    <message>
        <source>nftables refused the rules. The previous ones are still active.</source>
        <translation>nftables 拒絕了這些規則。先前的規則仍然有效。</translation>
    </message>
    <message>
        <source>iptables refused the rules. The previous ones are still active.</source>
        <translation>iptables 拒絕了這些規則。先前的規則仍然有效。</translation>
    </message>
    <message>
        <source>UFW has no audit mode. Choose nftables to use it.</source>
        <translation>UFW 沒有稽核模式。若要使用，請選擇 nftables。</translation>
    </message>
    <message>
        <source>The simulated external computer could not be created.</source>
        <translation>無法建立模擬的外部電腦。</translation>
    </message>
    <message>
        <source>A measure is already running.</source>
        <translation>測量已在進行中。</translation>
    </message>
    <message>
        <source>The update is already running.</source>
        <translation>更新已在進行中。</translation>
    </message>
    <message>
        <source>The OpenSSH server is not installed on this computer.</source>
        <translation>這台電腦未安裝 OpenSSH 伺服器。</translation>
    </message>
    <message>
        <source>sshd refused its new configuration, which was removed.</source>
        <translation>sshd 拒絕了新的設定，該設定已移除。</translation>
    </message>
    <message>
        <source>The program needs an absolute path.</source>
        <translation>程式必須使用絕對路徑。</translation>
    </message>
    <message>
        <source>Only root must be able to modify the program and its directories.</source>
        <translation>必須只有 root 能夠修改程式及其所在目錄。</translation>
    </message>
    <message>
        <source>The sequence needs a name of at most 60 characters.</source>
        <translation>序列需要一個最多 60 個字元的名稱。</translation>
    </message>
    <message>
        <source>A signed packet uses exactly one UDP port.</source>
        <translation>簽署封包只能使用一個 UDP 連接埠。</translation>
    </message>
    <message>
        <source>A sequence needs between 3 and 10 steps.</source>
        <translation>序列需要 3 到 10 個步驟。</translation>
    </message>
    <message>
        <source>The ports must not be in ascending or descending order: a port scan would open the access.</source>
        <translation>連接埠不可依遞增或遞減順序排列：否則連接埠掃描就會開放存取。</translation>
    </message>
    <message>
        <source>A duration or a port is out of range.</source>
        <translation>時間或連接埠超出範圍。</translation>
    </message>
    <message>
        <source>Choose a port to open, a program to start, or both.</source>
        <translation>請選擇要開放的連接埠、要啟動的程式，或兩者皆選。</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>無法啟動服務。</translation>
    </message>
    <message>
        <source>Another user runs this service.</source>
        <translation>此服務由其他使用者執行。</translation>
    </message>
    <message>
        <source>The arguments must be a JSON object.</source>
        <translation>引數必須是 JSON 物件。</translation>
    </message>
    <message>
        <source>The caller cannot be identified.</source>
        <translation>無法識別呼叫者。</translation>
    </message>
    <message>
        <source>The database could not be modified.</source>
        <translation>無法修改資料庫。</translation>
    </message>
    <message>
        <source>The database is not usable.</source>
        <translation>資料庫無法使用。</translation>
    </message>
    <message>
        <source>The eBPF engine can block a flow, but not send a refusal.</source>
        <translation>eBPF 引擎可以封鎖連線，但無法傳送拒絕回應。</translation>
    </message>
    <message>
        <source>The eBPF engine was not built. Install clang and libbpf, then install the program again.</source>
        <translation>尚未建置 eBPF 引擎。請安裝 clang 與 libbpf，然後重新安裝本程式。</translation>
    </message>
    <message>
        <source>The measure of the ports is incomplete.</source>
        <translation>連接埠測量不完整。</translation>
    </message>
    <message>
        <source>The measure of the ports is not available.</source>
        <translation>無法進行連接埠測量。</translation>
    </message>
    <message>
        <source>The rules of iptables could not be removed.</source>
        <translation>無法移除 iptables 的規則。</translation>
    </message>
    <message>
        <source>This engine cannot be installed automatically.</source>
        <translation>此引擎無法自動安裝。</translation>
    </message>
    <message>
        <source>Unknown correction.</source>
        <translation>未知的修正。</translation>
    </message>
    <message>
        <source>Unknown filtering engine.</source>
        <translation>未知的篩選引擎。</translation>
    </message>
</context>
<context>
    <name>netguard::ThreatsPage</name>
    <message>
        <source>Threats</source>
        <translation>威脅</translation>
    </message>
    <message>
        <source>Attacks seen on the network, and known vulnerabilities of the programs that use it. The content of encrypted connections cannot be examined.</source>
        <translation>在網路上偵測到的攻擊，以及使用網路之程式的已知漏洞。加密連線的內容無法檢查。</translation>
    </message>
    <message>
        <source>Attacks</source>
        <translation>攻擊</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>漏洞</translation>
    </message>
    <message>
        <source>Severity</source>
        <translation>嚴重性</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>攻擊</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>來源</translation>
    </message>
    <message>
        <source>Target</source>
        <translation>目標</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>次數</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>最後時間</translation>
    </message>
    <message>
        <source>CVE</source>
        <translation>CVE</translation>
    </message>
    <message>
        <source>No attack detected.</source>
        <translation>未偵測到攻擊。</translation>
    </message>
    <message>
        <source>Select an attack to read its details.</source>
        <translation>選取一項攻擊以查看詳細資料。</translation>
    </message>
    <message>
        <source>Block this source for 24 hours</source>
        <translation>封鎖此來源 24 小時</translation>
    </message>
    <message>
        <source>Search a CVE or a package</source>
        <translation>搜尋 CVE 或套件</translation>
    </message>
    <message>
        <source>Update now</source>
        <translation>立即更新</translation>
    </message>
    <message>
        <source>Identifier</source>
        <translation>識別碼</translation>
    </message>
    <message>
        <source>Package</source>
        <translation>套件</translation>
    </message>
    <message>
        <source>Attackers use it</source>
        <translation>遭攻擊者利用</translation>
    </message>
    <message>
        <source>Listens on a port</source>
        <translation>正在接聽連接埠</translation>
    </message>
    <message>
        <source>Correction</source>
        <translation>修正</translation>
    </message>
    <message>
        <source>Probability</source>
        <translation>機率</translation>
    </message>
    <message>
        <source>Summary</source>
        <translation>摘要</translation>
    </message>
    <message>
        <source>No known vulnerability, or no update yet.</source>
        <translation>沒有已知漏洞，或尚未更新。</translation>
    </message>
    <message>
        <source>Updating…</source>
        <translation>正在更新…</translation>
    </message>
    <message>
        <source>The last update failed: %1</source>
        <translation>上次更新失敗：%1</translation>
    </message>
    <message>
        <source>Last update: %1</source>
        <translation>上次更新：%1</translation>
    </message>
    <message>
        <source>Observed: %1</source>
        <translation>觀察到的內容：%1</translation>
    </message>
    <message>
        <source>Vulnerabilities: %1</source>
        <translation>漏洞：%1</translation>
    </message>
    <message>
        <source>attackers use them today</source>
        <translation>攻擊者目前正在利用</translation>
    </message>
    <message>
        <source>The source completed a connection, so its address is real.</source>
        <translation>來源曾完成連線，因此其位址是真實的。</translation>
    </message>
    <message>
        <source>The address of the source can be forged. Blocking it can block somebody else.</source>
        <translation>來源位址可能是偽造的。封鎖它可能會誤封他人。</translation>
    </message>
    <message>
        <source>The source was blocked automatically.</source>
        <translation>已自動封鎖該來源。</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>是</translation>
    </message>
    <message>
        <source>No</source>
        <translation>否</translation>
    </message>
    <message>
        <source>None yet</source>
        <translation>尚無</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>版本 %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficChart</name>
    <message>
        <source>Network traffic of the last two minutes</source>
        <translation>最近兩分鐘的網路流量</translation>
    </message>
    <message>
        <source>Received: %1, sent: %2</source>
        <translation>接收：%1，傳送：%2</translation>
    </message>
    <message>
        <source>Received: %1</source>
        <translation>接收：%1</translation>
    </message>
    <message>
        <source>Sent: %1</source>
        <translation>傳送：%1</translation>
    </message>
    <message>
        <source>%1 s ago</source>
        <translation>%1 秒前</translation>
    </message>
    <message>
        <source>maximum %1</source>
        <translation>最大 %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficPage</name>
    <message>
        <source>Traffic</source>
        <translation>流量</translation>
    </message>
    <message>
        <source>What enters and leaves this computer, accepted or refused.</source>
        <translation>進出這台電腦的所有流量，無論接受或拒絕。</translation>
    </message>
    <message>
        <source>Search an address, a port or a program</source>
        <translation>搜尋位址、連接埠或程式</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>已封鎖的連線</translation>
    </message>
    <message>
        <source>Connections in progress</source>
        <translation>進行中的連線</translation>
    </message>
    <message>
        <source>Access log</source>
        <translation>存取記錄</translation>
    </message>
    <message>
        <source>Decide or examine…</source>
        <translation>決定或檢視…</translation>
    </message>
    <message>
        <source>Clear the list</source>
        <translation>清除清單</translation>
    </message>
    <message>
        <source>The rules that you created are kept</source>
        <translation>您建立的規則會保留</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>通訊協定</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>遠端電腦</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>服務</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>程式</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>帳號</translation>
    </message>
    <message>
        <source>Local address</source>
        <translation>本機位址</translation>
    </message>
    <message>
        <source>State</source>
        <translation>狀態</translation>
    </message>
    <message>
        <source>No connection.</source>
        <translation>沒有連線。</translation>
    </message>
    <message>
        <source>Both directions</source>
        <translation>雙向</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>傳入</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>傳出</translation>
    </message>
    <message>
        <source>Accepted and blocked</source>
        <translation>已接受與已封鎖</translation>
    </message>
    <message>
        <source>Accepted</source>
        <translation>已接受</translation>
    </message>
    <message>
        <source>Blocked</source>
        <translation>已封鎖</translation>
    </message>
    <message>
        <source>Export…</source>
        <translation>匯出…</translation>
    </message>
    <message>
        <source>Save the displayed lines in a text file</source>
        <translation>將顯示的行儲存為文字檔</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>時間</translation>
    </message>
    <message>
        <source>Result</source>
        <translation>結果</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>來源</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>目的地</translation>
    </message>
    <message>
        <source>No access recorded yet.</source>
        <translation>尚未記錄任何存取。</translation>
    </message>
    <message>
        <source>Older accesses</source>
        <translation>較舊的存取記錄</translation>
    </message>
    <message>
        <source>Export the access log</source>
        <translation>匯出存取記錄</translation>
    </message>
    <message>
        <source>The file could not be written.</source>
        <translation>無法寫入檔案。</translation>
    </message>
</context>
<context>
    <name>netguard::TrayController</name>
    <message>
        <source>Open NetworkGuard Manager</source>
        <translation>開啟 NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Traffic and access log</source>
        <translation>流量與存取記錄</translation>
    </message>
    <message>
        <source>Whitelist and blacklist</source>
        <translation>白名單與黑名單</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>威脅</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>About</source>
        <translation>關於</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>結束</translation>
    </message>
    <message>
        <source>Disable the firewall…</source>
        <translation>停用防火牆…</translation>
    </message>
    <message>
        <source>Activate the firewall…</source>
        <translation>啟用防火牆…</translation>
    </message>
    <message>
        <source>Attack detected: %1</source>
        <translation>偵測到攻擊：%1</translation>
    </message>
    <message>
        <source>Source: %1</source>
        <translation>來源：%1</translation>
    </message>
    <message>
        <source>Incoming flow blocked</source>
        <translation>已封鎖傳入連線</translation>
    </message>
    <message>
        <source>Outgoing flow blocked</source>
        <translation>已封鎖傳出連線</translation>
    </message>
</context>
</TS>
