# Detections

<!-- Written by tools/detections.py from data/catalog/attacks.json. -->

A detection means that somebody tried, not that the attack succeeded. Encrypted content cannot be examined.

## Behavior and structure of the packets

These 42 detectors are programs with thresholds. They work without reading any content, except for the DNS, DHCP, NTP,
memcached and TLS messages.

| Attack | Layer | Severity | CVE | Meaning |
|---|---|---|---|---|
| ARP flood<br>`arp.flood` | 2 data link | medium | – | A large quantity of ARP messages, to fill the tables of the network. |
| ARP spoofing<br>`arp.spoofing` | 2 data link | high | [CVE-1999-0667](https://www.cve.org/CVERecord?id=CVE-1999-0667) | Two computers claim the same IPv4 address. One of them may be reading the traffic. |
| IPv6 neighbor spoofing<br>`icmpv6.neighbor-spoofing` | 2 data link | high | – | Two computers claim the same IPv6 address. |
| ICMP flood<br>`icmp.flood` | 3 network | high | – | A large quantity of pings saturates the computer or its connection. |
| Ping of death<br>`icmp.ping-of-death` | 3 network | high | [CVE-1999-0128](https://www.cve.org/CVERecord?id=CVE-1999-0128), [CVE-2013-3183](https://www.cve.org/CVERecord?id=CVE-2013-3183) | A ping larger than 65535 bytes once joined. |
| ICMP redirect<br>`icmp.redirect` | 3 network | medium | [CVE-1999-0265](https://www.cve.org/CVERecord?id=CVE-1999-0265) | A computer asks to send the traffic through another router. |
| Smurf attack<br>`icmp.smurf` | 3 network | medium | [CVE-1999-0513](https://www.cve.org/CVERecord?id=CVE-1999-0513) | A ping is sent to a whole network with the address of the victim as source. |
| Bad Neighbor<br>`icmpv6.bad-neighbor` | 3 network | critical | [CVE-2020-16898](https://www.cve.org/CVERecord?id=CVE-2020-16898), [CVE-2020-16899](https://www.cve.org/CVERecord?id=CVE-2020-16899) | A router advertisement with a malformed list of DNS servers, aimed at Windows. |
| Unexpected IPv6 router<br>`icmpv6.rogue-router` | 3 network | high | – | A second computer announces itself as the router of the network. |
| Router advertisement flood<br>`icmpv6.router-flood` | 3 network | high | [CVE-2010-4669](https://www.cve.org/CVERecord?id=CVE-2010-4669) | Thousands of router advertisements exhaust the systems of the network. |
| LAND attack<br>`ip.land` | 3 network | high | [CVE-1999-0016](https://www.cve.org/CVERecord?id=CVE-1999-0016), [CVE-2005-0688](https://www.cve.org/CVERecord?id=CVE-2005-0688) | The source and the destination are identical, which made old systems answer to themselves. |
| Oversized fragments<br>`ip.oversized` | 3 network | high | [CVE-1999-0128](https://www.cve.org/CVERecord?id=CVE-1999-0128) | The fragments exceed 65535 bytes once joined. |
| Source routing<br>`ip.source-routing` | 3 network | medium | [CVE-1999-0510](https://www.cve.org/CVERecord?id=CVE-1999-0510) | The sender chooses the path of the packet to go around a firewall. |
| Impossible source address<br>`ip.spoofed-source` | 3 network | medium | – | The source is a loopback or multicast address: the packet was forged. |
| Teardrop attack<br>`ip.teardrop` | 3 network | high | [CVE-1999-0015](https://www.cve.org/CVERecord?id=CVE-1999-0015) | The fragments overlap, which corrupted the memory of old systems. |
| Tiny fragment<br>`ip.tiny-fragment` | 3 network | medium | – | The TCP header is cut to hide the ports from a simple filter. |
| IPv6 routing header type 0<br>`ipv6.routing-header` | 3 network | medium | [CVE-2007-2242](https://www.cve.org/CVERecord?id=CVE-2007-2242) | This obsolete header multiplies the traffic between two routers. |
| Malformed packet<br>`packet.malformed` | 3 network | low | – | The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks. |
| FIN scan<br>`scan.fin` | 4 transport | medium | – | Packets that close a connection that does not exist, to recognize the open ports. |
| NULL scan<br>`scan.null` | 4 transport | medium | – | Packets without any flag, to recognize the open ports discreetly. |
| Scan started by this computer<br>`scan.outgoing` | 4 transport | high | – | This computer contacts many others on a port that worms use. It may be infected. |
| TCP port scan<br>`scan.syn` | 4 transport | medium | – | One computer tries many ports to find a service to attack. |
| UDP port scan<br>`scan.udp` | 4 transport | medium | – | One computer tries many UDP ports to find a service to attack. |
| XMAS scan<br>`scan.xmas` | 4 transport | medium | – | Packets with an impossible combination of flags, to recognize the open ports. |
| Impossible TCP flags<br>`tcp.illegal-flags` | 4 transport | medium | – | The packet opens and closes a connection at the same time. |
| SACK Panic<br>`tcp.sack-panic` | 4 transport | high | [CVE-2019-11477](https://www.cve.org/CVERecord?id=CVE-2019-11477), [CVE-2019-11478](https://www.cve.org/CVERecord?id=CVE-2019-11478), [CVE-2019-11479](https://www.cve.org/CVERecord?id=CVE-2019-11479) | A very small segment size with selective acknowledgments, which can stop Linux. |
| SYN flood<br>`tcp.syn-flood` | 4 transport | high | [CVE-1999-0116](https://www.cve.org/CVERecord?id=CVE-1999-0116) | Many connections are opened and never completed, to exhaust the server. |
| WinNuke<br>`tcp.winnuke` | 4 transport | medium | [CVE-1999-0153](https://www.cve.org/CVERecord?id=CVE-1999-0153) | Urgent data sent to NetBIOS, which stopped old Windows systems. |
| UDP flood<br>`udp.flood` | 4 transport | high | – | A large quantity of unexpected datagrams saturates the computer. |
| Fraggle or echo loop<br>`udp.fraggle` | 4 transport | medium | [CVE-1999-0103](https://www.cve.org/CVERecord?id=CVE-1999-0103), [CVE-1999-0514](https://www.cve.org/CVERecord?id=CVE-1999-0514) | The obsolete services echo and chargen answer to each other without end. |
| Reflected flood<br>`udp.reflection` | 4 transport | high | – | Servers send large answers to questions that this computer did not ask. |
| Heartbleed<br>`tls.heartbleed` | 6 presentation | critical | [CVE-2014-0160](https://www.cve.org/CVERecord?id=CVE-2014-0160) | A TLS message asks for more bytes than it sent, to read the memory of the server. |
| Unexpected DHCP server<br>`dhcp.rogue-server` | 7 application | high | – | A second DHCP server answers on the network. It can redirect the traffic. |
| DNS amplification<br>`dns.amplification` | 7 application | medium | – | A request of type ANY, used to send a large answer to a victim. |
| DNS tunnel<br>`dns.tunnel` | 7 application | high | – | This computer sends many very long names to one domain. Data may be leaving hidden in DNS. |
| Repeated FTP logins<br>`login.ftp` | 7 application | medium | – | One computer connects again and again, as when it tries passwords. |
| Repeated RDP logins<br>`login.rdp` | 7 application | high | – | One computer connects again and again, as when it tries passwords. |
| Repeated SSH logins<br>`login.ssh` | 7 application | high | – | One computer connects again and again, as when it tries passwords. |
| Repeated Telnet logins<br>`login.telnet` | 7 application | medium | – | One computer connects again and again, as when it tries passwords. |
| Repeated VNC logins<br>`login.vnc` | 7 application | medium | – | One computer connects again and again, as when it tries passwords. |
| memcached amplification<br>`memcached.amplification` | 7 application | high | [CVE-2018-1000115](https://www.cve.org/CVERecord?id=CVE-2018-1000115) | A request to memcached over UDP, which can multiply a traffic by 50000. |
| NTP monlist amplification<br>`ntp.monlist` | 7 application | high | [CVE-2013-5211](https://www.cve.org/CVERecord?id=CVE-2013-5211) | A small request that makes an old NTP server send a large answer to a victim. |

## Signatures of the content

These 42 signatures search for the characteristic text of a published attack in unencrypted traffic. The setting *Examine
the content of the unencrypted connections* controls those that use TCP.

| Attack | Layer | Severity | CVE | Meaning |
|---|---|---|---|---|
| Docker without a password<br>`docker.api` | 7 application | critical | – | Creates a container through the unprotected interface of Docker. |
| ProFTPD copy<br>`ftp.proftpd` | 7 application | critical | [CVE-2015-3306](https://www.cve.org/CVERecord?id=CVE-2015-3306) | Copies files without a password. |
| vsftpd back door<br>`ftp.vsftpd` | 7 application | critical | [CVE-2011-2523](https://www.cve.org/CVERecord?id=CVE-2011-2523) | The user name that opens a hidden access in a modified version of vsftpd. |
| SQL Slammer<br>`mssql.slammer` | 7 application | critical | [CVE-2002-0649](https://www.cve.org/CVERecord?id=CVE-2002-0649) | The worm that spreads through SQL Server Resolution. |
| BlueKeep<br>`rdp.bluekeep` | 7 application | critical | [CVE-2019-0708](https://www.cve.org/CVERecord?id=CVE-2019-0708) | A reserved channel opened too early in a remote desktop session. |
| Redis takeover<br>`redis.command` | 7 application | high | [CVE-2022-0543](https://www.cve.org/CVERecord?id=CVE-2022-0543) | Changes the files of Redis to write a program on the computer. |
| SMBv1 transaction session setup<br>`smb.doublepulsar` | 7 application | critical | [CVE-2017-0144](https://www.cve.org/CVERecord?id=CVE-2017-0144) | The message by which the DoublePulsar implant is contacted. |
| EternalBlue<br>`smb.eternalblue` | 7 application | critical | [CVE-2017-0144](https://www.cve.org/CVERecord?id=CVE-2017-0144), [CVE-2017-0145](https://www.cve.org/CVERecord?id=CVE-2017-0145) | An obsolete SMBv1 transaction, as used by WannaCry. |
| SMBGhost<br>`smb.smbghost` | 7 application | critical | [CVE-2020-0796](https://www.cve.org/CVERecord?id=CVE-2020-0796) | A compressed SMB message, which can overflow the memory of Windows 10. |
| libssh authentication bypass<br>`ssh.libssh` | 7 application | critical | [CVE-2018-10933](https://www.cve.org/CVERecord?id=CVE-2018-10933) | The client announces that it is already authenticated. |
| Apache ActiveMQ<br>`web.activemq` | 7 application | critical | [CVE-2023-46604](https://www.cve.org/CVERecord?id=CVE-2023-46604) | A message that loads a configuration from the attacker. |
| Apache path traversal<br>`web.apache-traversal` | 7 application | critical | [CVE-2021-41773](https://www.cve.org/CVERecord?id=CVE-2021-41773), [CVE-2021-42013](https://www.cve.org/CVERecord?id=CVE-2021-42013) | An encoded path that leaves the directory of the site. |
| Citrix ADC<br>`web.citrix` | 7 application | critical | [CVE-2019-19781](https://www.cve.org/CVERecord?id=CVE-2019-19781) | A path traversal on a gateway. |
| Command in an address<br>`web.command-injection` | 7 application | high | – | A shell command hidden in the address of a page. |
| Atlassian Confluence<br>`web.confluence` | 7 application | critical | [CVE-2022-26134](https://www.cve.org/CVERecord?id=CVE-2022-26134), [CVE-2023-22515](https://www.cve.org/CVERecord?id=CVE-2023-22515) | An OGNL expression, or the creation of an administrator. |
| D-Link HNAP<br>`web.dlink-hnap` | 7 application | critical | [CVE-2015-2051](https://www.cve.org/CVERecord?id=CVE-2015-2051) | Commands sent to a home router. |
| Drupalgeddon 2<br>`web.drupal` | 7 application | critical | [CVE-2018-7600](https://www.cve.org/CVERecord?id=CVE-2018-7600) | A form field that Drupal executes. |
| Elasticsearch script<br>`web.elasticsearch` | 7 application | high | [CVE-2015-1427](https://www.cve.org/CVERecord?id=CVE-2015-1427), [CVE-2014-3120](https://www.cve.org/CVERecord?id=CVE-2014-3120) | A script that leaves its sandbox. |
| F5 BIG-IP<br>`web.f5` | 7 application | critical | [CVE-2020-5902](https://www.cve.org/CVERecord?id=CVE-2020-5902), [CVE-2022-1388](https://www.cve.org/CVERecord?id=CVE-2022-1388) | Access to the administration without a password. |
| Fortinet VPN file reading<br>`web.fortinet` | 7 application | critical | [CVE-2018-13379](https://www.cve.org/CVERecord?id=CVE-2018-13379) | Reads the sessions of a VPN gateway. |
| GPON router<br>`web.gpon` | 7 application | critical | [CVE-2018-10561](https://www.cve.org/CVERecord?id=CVE-2018-10561), [CVE-2018-10562](https://www.cve.org/CVERecord?id=CVE-2018-10562) | Commands sent to a home router. |
| Huawei HG532<br>`web.huawei` | 7 application | high | [CVE-2017-17215](https://www.cve.org/CVERecord?id=CVE-2017-17215) | Commands sent to a router through its update service. |
| Jenkins file reading<br>`web.jenkins` | 7 application | critical | [CVE-2024-23897](https://www.cve.org/CVERecord?id=CVE-2024-23897) | Reads the files of the server through the command line interface. |
| Log4Shell<br>`web.log4shell` | 7 application | critical | [CVE-2021-44228](https://www.cve.org/CVERecord?id=CVE-2021-44228), [CVE-2021-45046](https://www.cve.org/CVERecord?id=CVE-2021-45046) | A text that makes Log4j load a program from the attacker. |
| MOVEit Transfer<br>`web.moveit` | 7 application | critical | [CVE-2023-34362](https://www.cve.org/CVERecord?id=CVE-2023-34362) | A forged header that reaches the database. |
| PAN-OS GlobalProtect<br>`web.panos` | 7 application | critical | [CVE-2024-3400](https://www.cve.org/CVERecord?id=CVE-2024-3400) | A session name that becomes a command. |
| Path traversal<br>`web.path-traversal` | 7 application | medium | – | An address that tries to leave the directory of the site. |
| PHP-CGI argument injection<br>`web.php-cgi` | 7 application | critical | [CVE-2012-1823](https://www.cve.org/CVERecord?id=CVE-2012-1823), [CVE-2024-4577](https://www.cve.org/CVERecord?id=CVE-2024-4577) | Options given to PHP through the address. |
| PHPUnit<br>`web.phpunit` | 7 application | critical | [CVE-2017-9841](https://www.cve.org/CVERecord?id=CVE-2017-9841) | A development tool left on a server, which executes the code that it receives. |
| ProxyShell<br>`web.proxyshell` | 7 application | critical | [CVE-2021-34473](https://www.cve.org/CVERecord?id=CVE-2021-34473), [CVE-2021-34523](https://www.cve.org/CVERecord?id=CVE-2021-34523), [CVE-2021-31207](https://www.cve.org/CVERecord?id=CVE-2021-31207) | Access to the internal services of Microsoft Exchange. |
| Pulse Secure file reading<br>`web.pulse` | 7 application | critical | [CVE-2019-11510](https://www.cve.org/CVERecord?id=CVE-2019-11510) | Reads any file of a VPN gateway. |
| Realtek SDK<br>`web.realtek` | 7 application | critical | [CVE-2014-8361](https://www.cve.org/CVERecord?id=CVE-2014-8361) | Commands sent to a router through UPnP. |
| ScreenConnect setup<br>`web.screenconnect` | 7 application | critical | [CVE-2024-1709](https://www.cve.org/CVERecord?id=CVE-2024-1709) | Starts the first configuration again to create an administrator. |
| Shellshock<br>`web.shellshock` | 7 application | critical | [CVE-2014-6271](https://www.cve.org/CVERecord?id=CVE-2014-6271), [CVE-2014-7169](https://www.cve.org/CVERecord?id=CVE-2014-7169) | A function definition in a header, which old versions of Bash execute. |
| Spring Cloud Function<br>`web.spring-cloud` | 7 application | critical | [CVE-2022-22963](https://www.cve.org/CVERecord?id=CVE-2022-22963) | A routing expression that Spring executes. |
| Spring4Shell<br>`web.spring4shell` | 7 application | critical | [CVE-2022-22965](https://www.cve.org/CVERecord?id=CVE-2022-22965) | A parameter that changes the class loader of Spring. |
| SQL injection<br>`web.sql-injection` | 7 application | high | – | A database request hidden in the address of a page. |
| Apache Struts<br>`web.struts` | 7 application | critical | [CVE-2017-5638](https://www.cve.org/CVERecord?id=CVE-2017-5638), [CVE-2018-11776](https://www.cve.org/CVERecord?id=CVE-2018-11776) | An OGNL expression in a header or in an address. |
| TeamCity authentication bypass<br>`web.teamcity` | 7 application | critical | [CVE-2024-27198](https://www.cve.org/CVERecord?id=CVE-2024-27198) | Creates an administrator without a password. |
| ThinkPHP<br>`web.thinkphp` | 7 application | critical | [CVE-2018-20062](https://www.cve.org/CVERecord?id=CVE-2018-20062) | Calls a function of PHP through the address. |
| VMware vCenter upload<br>`web.vcenter` | 7 application | critical | [CVE-2021-21972](https://www.cve.org/CVERecord?id=CVE-2021-21972) | Sends a program to the server. |
| Oracle WebLogic<br>`web.weblogic` | 7 application | critical | [CVE-2020-14882](https://www.cve.org/CVERecord?id=CVE-2020-14882), [CVE-2020-14883](https://www.cve.org/CVERecord?id=CVE-2020-14883) | Reaches the administration console without a password. |
