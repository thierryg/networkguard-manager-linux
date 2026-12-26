/// @file CatalogTexts.h
/// Names and explanations of the attacks. Written by tools/detections.py from
/// data/catalog/attacks.json.
#pragma once

#include <QtGlobal>

namespace netguard {

struct CatalogText
{
    const char* id;
    const char* name;
    const char* explanation;
};

// clang-format off
inline constexpr CatalogText kCatalogTexts[] = {
    {"packet.malformed", QT_TRANSLATE_NOOP("netguard::Catalog", "Malformed packet"), QT_TRANSLATE_NOOP("netguard::Catalog", "The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks.")},
    {"ip.land", QT_TRANSLATE_NOOP("netguard::Catalog", "LAND attack"), QT_TRANSLATE_NOOP("netguard::Catalog", "The source and the destination are identical, which made old systems answer to themselves.")},
    {"ip.spoofed-source", QT_TRANSLATE_NOOP("netguard::Catalog", "Impossible source address"), QT_TRANSLATE_NOOP("netguard::Catalog", "The source is a loopback or multicast address: the packet was forged.")},
    {"ip.source-routing", QT_TRANSLATE_NOOP("netguard::Catalog", "Source routing"), QT_TRANSLATE_NOOP("netguard::Catalog", "The sender chooses the path of the packet to go around a firewall.")},
    {"ip.oversized", QT_TRANSLATE_NOOP("netguard::Catalog", "Oversized fragments"), QT_TRANSLATE_NOOP("netguard::Catalog", "The fragments exceed 65535 bytes once joined.")},
    {"ip.tiny-fragment", QT_TRANSLATE_NOOP("netguard::Catalog", "Tiny fragment"), QT_TRANSLATE_NOOP("netguard::Catalog", "The TCP header is cut to hide the ports from a simple filter.")},
    {"ip.teardrop", QT_TRANSLATE_NOOP("netguard::Catalog", "Teardrop attack"), QT_TRANSLATE_NOOP("netguard::Catalog", "The fragments overlap, which corrupted the memory of old systems.")},
    {"ipv6.routing-header", QT_TRANSLATE_NOOP("netguard::Catalog", "IPv6 routing header type 0"), QT_TRANSLATE_NOOP("netguard::Catalog", "This obsolete header multiplies the traffic between two routers.")},
    {"icmp.ping-of-death", QT_TRANSLATE_NOOP("netguard::Catalog", "Ping of death"), QT_TRANSLATE_NOOP("netguard::Catalog", "A ping larger than 65535 bytes once joined.")},
    {"icmp.smurf", QT_TRANSLATE_NOOP("netguard::Catalog", "Smurf attack"), QT_TRANSLATE_NOOP("netguard::Catalog", "A ping is sent to a whole network with the address of the victim as source.")},
    {"icmp.redirect", QT_TRANSLATE_NOOP("netguard::Catalog", "ICMP redirect"), QT_TRANSLATE_NOOP("netguard::Catalog", "A computer asks to send the traffic through another router.")},
    {"icmp.flood", QT_TRANSLATE_NOOP("netguard::Catalog", "ICMP flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "A large quantity of pings saturates the computer or its connection.")},
    {"icmpv6.bad-neighbor", QT_TRANSLATE_NOOP("netguard::Catalog", "Bad Neighbor"), QT_TRANSLATE_NOOP("netguard::Catalog", "A router advertisement with a malformed list of DNS servers, aimed at Windows.")},
    {"icmpv6.rogue-router", QT_TRANSLATE_NOOP("netguard::Catalog", "Unexpected IPv6 router"), QT_TRANSLATE_NOOP("netguard::Catalog", "A second computer announces itself as the router of the network.")},
    {"icmpv6.router-flood", QT_TRANSLATE_NOOP("netguard::Catalog", "Router advertisement flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "Thousands of router advertisements exhaust the systems of the network.")},
    {"icmpv6.neighbor-spoofing", QT_TRANSLATE_NOOP("netguard::Catalog", "IPv6 neighbor spoofing"), QT_TRANSLATE_NOOP("netguard::Catalog", "Two computers claim the same IPv6 address.")},
    {"arp.spoofing", QT_TRANSLATE_NOOP("netguard::Catalog", "ARP spoofing"), QT_TRANSLATE_NOOP("netguard::Catalog", "Two computers claim the same IPv4 address. One of them may be reading the traffic.")},
    {"arp.flood", QT_TRANSLATE_NOOP("netguard::Catalog", "ARP flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "A large quantity of ARP messages, to fill the tables of the network.")},
    {"dhcp.rogue-server", QT_TRANSLATE_NOOP("netguard::Catalog", "Unexpected DHCP server"), QT_TRANSLATE_NOOP("netguard::Catalog", "A second DHCP server answers on the network. It can redirect the traffic.")},
    {"tcp.syn-flood", QT_TRANSLATE_NOOP("netguard::Catalog", "SYN flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "Many connections are opened and never completed, to exhaust the server.")},
    {"tcp.illegal-flags", QT_TRANSLATE_NOOP("netguard::Catalog", "Impossible TCP flags"), QT_TRANSLATE_NOOP("netguard::Catalog", "The packet opens and closes a connection at the same time.")},
    {"tcp.winnuke", QT_TRANSLATE_NOOP("netguard::Catalog", "WinNuke"), QT_TRANSLATE_NOOP("netguard::Catalog", "Urgent data sent to NetBIOS, which stopped old Windows systems.")},
    {"tcp.sack-panic", QT_TRANSLATE_NOOP("netguard::Catalog", "SACK Panic"), QT_TRANSLATE_NOOP("netguard::Catalog", "A very small segment size with selective acknowledgments, which can stop Linux.")},
    {"udp.flood", QT_TRANSLATE_NOOP("netguard::Catalog", "UDP flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "A large quantity of unexpected datagrams saturates the computer.")},
    {"udp.fraggle", QT_TRANSLATE_NOOP("netguard::Catalog", "Fraggle or echo loop"), QT_TRANSLATE_NOOP("netguard::Catalog", "The obsolete services echo and chargen answer to each other without end.")},
    {"udp.reflection", QT_TRANSLATE_NOOP("netguard::Catalog", "Reflected flood"), QT_TRANSLATE_NOOP("netguard::Catalog", "Servers send large answers to questions that this computer did not ask.")},
    {"scan.syn", QT_TRANSLATE_NOOP("netguard::Catalog", "TCP port scan"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer tries many ports to find a service to attack.")},
    {"scan.null", QT_TRANSLATE_NOOP("netguard::Catalog", "NULL scan"), QT_TRANSLATE_NOOP("netguard::Catalog", "Packets without any flag, to recognize the open ports discreetly.")},
    {"scan.fin", QT_TRANSLATE_NOOP("netguard::Catalog", "FIN scan"), QT_TRANSLATE_NOOP("netguard::Catalog", "Packets that close a connection that does not exist, to recognize the open ports.")},
    {"scan.xmas", QT_TRANSLATE_NOOP("netguard::Catalog", "XMAS scan"), QT_TRANSLATE_NOOP("netguard::Catalog", "Packets with an impossible combination of flags, to recognize the open ports.")},
    {"scan.udp", QT_TRANSLATE_NOOP("netguard::Catalog", "UDP port scan"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer tries many UDP ports to find a service to attack.")},
    {"scan.outgoing", QT_TRANSLATE_NOOP("netguard::Catalog", "Scan started by this computer"), QT_TRANSLATE_NOOP("netguard::Catalog", "This computer contacts many others on a port that worms use. It may be infected.")},
    {"login.ssh", QT_TRANSLATE_NOOP("netguard::Catalog", "Repeated SSH logins"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer connects again and again, as when it tries passwords.")},
    {"login.ftp", QT_TRANSLATE_NOOP("netguard::Catalog", "Repeated FTP logins"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer connects again and again, as when it tries passwords.")},
    {"login.telnet", QT_TRANSLATE_NOOP("netguard::Catalog", "Repeated Telnet logins"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer connects again and again, as when it tries passwords.")},
    {"login.rdp", QT_TRANSLATE_NOOP("netguard::Catalog", "Repeated RDP logins"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer connects again and again, as when it tries passwords.")},
    {"login.vnc", QT_TRANSLATE_NOOP("netguard::Catalog", "Repeated VNC logins"), QT_TRANSLATE_NOOP("netguard::Catalog", "One computer connects again and again, as when it tries passwords.")},
    {"ntp.monlist", QT_TRANSLATE_NOOP("netguard::Catalog", "NTP monlist amplification"), QT_TRANSLATE_NOOP("netguard::Catalog", "A small request that makes an old NTP server send a large answer to a victim.")},
    {"memcached.amplification", QT_TRANSLATE_NOOP("netguard::Catalog", "memcached amplification"), QT_TRANSLATE_NOOP("netguard::Catalog", "A request to memcached over UDP, which can multiply a traffic by 50000.")},
    {"dns.amplification", QT_TRANSLATE_NOOP("netguard::Catalog", "DNS amplification"), QT_TRANSLATE_NOOP("netguard::Catalog", "A request of type ANY, used to send a large answer to a victim.")},
    {"dns.tunnel", QT_TRANSLATE_NOOP("netguard::Catalog", "DNS tunnel"), QT_TRANSLATE_NOOP("netguard::Catalog", "This computer sends many very long names to one domain. Data may be leaving hidden in DNS.")},
    {"tls.heartbleed", QT_TRANSLATE_NOOP("netguard::Catalog", "Heartbleed"), QT_TRANSLATE_NOOP("netguard::Catalog", "A TLS message asks for more bytes than it sent, to read the memory of the server.")},
    {"web.log4shell", QT_TRANSLATE_NOOP("netguard::Catalog", "Log4Shell"), QT_TRANSLATE_NOOP("netguard::Catalog", "A text that makes Log4j load a program from the attacker.")},
    {"web.shellshock", QT_TRANSLATE_NOOP("netguard::Catalog", "Shellshock"), QT_TRANSLATE_NOOP("netguard::Catalog", "A function definition in a header, which old versions of Bash execute.")},
    {"web.spring4shell", QT_TRANSLATE_NOOP("netguard::Catalog", "Spring4Shell"), QT_TRANSLATE_NOOP("netguard::Catalog", "A parameter that changes the class loader of Spring.")},
    {"web.spring-cloud", QT_TRANSLATE_NOOP("netguard::Catalog", "Spring Cloud Function"), QT_TRANSLATE_NOOP("netguard::Catalog", "A routing expression that Spring executes.")},
    {"web.struts", QT_TRANSLATE_NOOP("netguard::Catalog", "Apache Struts"), QT_TRANSLATE_NOOP("netguard::Catalog", "An OGNL expression in a header or in an address.")},
    {"web.apache-traversal", QT_TRANSLATE_NOOP("netguard::Catalog", "Apache path traversal"), QT_TRANSLATE_NOOP("netguard::Catalog", "An encoded path that leaves the directory of the site.")},
    {"web.php-cgi", QT_TRANSLATE_NOOP("netguard::Catalog", "PHP-CGI argument injection"), QT_TRANSLATE_NOOP("netguard::Catalog", "Options given to PHP through the address.")},
    {"web.phpunit", QT_TRANSLATE_NOOP("netguard::Catalog", "PHPUnit"), QT_TRANSLATE_NOOP("netguard::Catalog", "A development tool left on a server, which executes the code that it receives.")},
    {"web.confluence", QT_TRANSLATE_NOOP("netguard::Catalog", "Atlassian Confluence"), QT_TRANSLATE_NOOP("netguard::Catalog", "An OGNL expression, or the creation of an administrator.")},
    {"web.citrix", QT_TRANSLATE_NOOP("netguard::Catalog", "Citrix ADC"), QT_TRANSLATE_NOOP("netguard::Catalog", "A path traversal on a gateway.")},
    {"web.f5", QT_TRANSLATE_NOOP("netguard::Catalog", "F5 BIG-IP"), QT_TRANSLATE_NOOP("netguard::Catalog", "Access to the administration without a password.")},
    {"web.fortinet", QT_TRANSLATE_NOOP("netguard::Catalog", "Fortinet VPN file reading"), QT_TRANSLATE_NOOP("netguard::Catalog", "Reads the sessions of a VPN gateway.")},
    {"web.pulse", QT_TRANSLATE_NOOP("netguard::Catalog", "Pulse Secure file reading"), QT_TRANSLATE_NOOP("netguard::Catalog", "Reads any file of a VPN gateway.")},
    {"web.proxyshell", QT_TRANSLATE_NOOP("netguard::Catalog", "ProxyShell"), QT_TRANSLATE_NOOP("netguard::Catalog", "Access to the internal services of Microsoft Exchange.")},
    {"web.vcenter", QT_TRANSLATE_NOOP("netguard::Catalog", "VMware vCenter upload"), QT_TRANSLATE_NOOP("netguard::Catalog", "Sends a program to the server.")},
    {"web.weblogic", QT_TRANSLATE_NOOP("netguard::Catalog", "Oracle WebLogic"), QT_TRANSLATE_NOOP("netguard::Catalog", "Reaches the administration console without a password.")},
    {"web.drupal", QT_TRANSLATE_NOOP("netguard::Catalog", "Drupalgeddon 2"), QT_TRANSLATE_NOOP("netguard::Catalog", "A form field that Drupal executes.")},
    {"web.thinkphp", QT_TRANSLATE_NOOP("netguard::Catalog", "ThinkPHP"), QT_TRANSLATE_NOOP("netguard::Catalog", "Calls a function of PHP through the address.")},
    {"web.gpon", QT_TRANSLATE_NOOP("netguard::Catalog", "GPON router"), QT_TRANSLATE_NOOP("netguard::Catalog", "Commands sent to a home router.")},
    {"web.dlink-hnap", QT_TRANSLATE_NOOP("netguard::Catalog", "D-Link HNAP"), QT_TRANSLATE_NOOP("netguard::Catalog", "Commands sent to a home router.")},
    {"web.realtek", QT_TRANSLATE_NOOP("netguard::Catalog", "Realtek SDK"), QT_TRANSLATE_NOOP("netguard::Catalog", "Commands sent to a router through UPnP.")},
    {"web.huawei", QT_TRANSLATE_NOOP("netguard::Catalog", "Huawei HG532"), QT_TRANSLATE_NOOP("netguard::Catalog", "Commands sent to a router through its update service.")},
    {"web.elasticsearch", QT_TRANSLATE_NOOP("netguard::Catalog", "Elasticsearch script"), QT_TRANSLATE_NOOP("netguard::Catalog", "A script that leaves its sandbox.")},
    {"web.jenkins", QT_TRANSLATE_NOOP("netguard::Catalog", "Jenkins file reading"), QT_TRANSLATE_NOOP("netguard::Catalog", "Reads the files of the server through the command line interface.")},
    {"web.teamcity", QT_TRANSLATE_NOOP("netguard::Catalog", "TeamCity authentication bypass"), QT_TRANSLATE_NOOP("netguard::Catalog", "Creates an administrator without a password.")},
    {"web.screenconnect", QT_TRANSLATE_NOOP("netguard::Catalog", "ScreenConnect setup"), QT_TRANSLATE_NOOP("netguard::Catalog", "Starts the first configuration again to create an administrator.")},
    {"web.panos", QT_TRANSLATE_NOOP("netguard::Catalog", "PAN-OS GlobalProtect"), QT_TRANSLATE_NOOP("netguard::Catalog", "A session name that becomes a command.")},
    {"web.activemq", QT_TRANSLATE_NOOP("netguard::Catalog", "Apache ActiveMQ"), QT_TRANSLATE_NOOP("netguard::Catalog", "A message that loads a configuration from the attacker.")},
    {"web.moveit", QT_TRANSLATE_NOOP("netguard::Catalog", "MOVEit Transfer"), QT_TRANSLATE_NOOP("netguard::Catalog", "A forged header that reaches the database.")},
    {"web.command-injection", QT_TRANSLATE_NOOP("netguard::Catalog", "Command in an address"), QT_TRANSLATE_NOOP("netguard::Catalog", "A shell command hidden in the address of a page.")},
    {"web.path-traversal", QT_TRANSLATE_NOOP("netguard::Catalog", "Path traversal"), QT_TRANSLATE_NOOP("netguard::Catalog", "An address that tries to leave the directory of the site.")},
    {"web.sql-injection", QT_TRANSLATE_NOOP("netguard::Catalog", "SQL injection"), QT_TRANSLATE_NOOP("netguard::Catalog", "A database request hidden in the address of a page.")},
    {"smb.eternalblue", QT_TRANSLATE_NOOP("netguard::Catalog", "EternalBlue"), QT_TRANSLATE_NOOP("netguard::Catalog", "An obsolete SMBv1 transaction, as used by WannaCry.")},
    {"smb.doublepulsar", QT_TRANSLATE_NOOP("netguard::Catalog", "SMBv1 transaction session setup"), QT_TRANSLATE_NOOP("netguard::Catalog", "The message by which the DoublePulsar implant is contacted.")},
    {"smb.smbghost", QT_TRANSLATE_NOOP("netguard::Catalog", "SMBGhost"), QT_TRANSLATE_NOOP("netguard::Catalog", "A compressed SMB message, which can overflow the memory of Windows 10.")},
    {"rdp.bluekeep", QT_TRANSLATE_NOOP("netguard::Catalog", "BlueKeep"), QT_TRANSLATE_NOOP("netguard::Catalog", "A reserved channel opened too early in a remote desktop session.")},
    {"mssql.slammer", QT_TRANSLATE_NOOP("netguard::Catalog", "SQL Slammer"), QT_TRANSLATE_NOOP("netguard::Catalog", "The worm that spreads through SQL Server Resolution.")},
    {"redis.command", QT_TRANSLATE_NOOP("netguard::Catalog", "Redis takeover"), QT_TRANSLATE_NOOP("netguard::Catalog", "Changes the files of Redis to write a program on the computer.")},
    {"ftp.vsftpd", QT_TRANSLATE_NOOP("netguard::Catalog", "vsftpd back door"), QT_TRANSLATE_NOOP("netguard::Catalog", "The user name that opens a hidden access in a modified version of vsftpd.")},
    {"ftp.proftpd", QT_TRANSLATE_NOOP("netguard::Catalog", "ProFTPD copy"), QT_TRANSLATE_NOOP("netguard::Catalog", "Copies files without a password.")},
    {"ssh.libssh", QT_TRANSLATE_NOOP("netguard::Catalog", "libssh authentication bypass"), QT_TRANSLATE_NOOP("netguard::Catalog", "The client announces that it is already authenticated.")},
    {"docker.api", QT_TRANSLATE_NOOP("netguard::Catalog", "Docker without a password"), QT_TRANSLATE_NOOP("netguard::Catalog", "Creates a container through the unprotected interface of Docker.")},
};
// clang-format on

} // namespace netguard
