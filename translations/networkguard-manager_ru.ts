<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ru" sourcelanguage="en">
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
        <translation>Сегодня</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>Вчера</translation>
    </message>
    <message>
        <source>never</source>
        <translation>никогда</translation>
    </message>
</context>
<context>
    <name>netguard::AboutDialog</name>
    <message>
        <source>About NetworkGuard Manager</source>
        <translation>О программе NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>Версия %1</translation>
    </message>
    <message>
        <source>Filters and observes the incoming and outgoing traffic of a Linux computer, detects attacks and hardens the system.</source>
        <translation>Фильтрует и отслеживает входящий и исходящий трафик компьютера с Linux, обнаруживает атаки и усиливает защиту системы.</translation>
    </message>
    <message>
        <source>This program uses nftables, iptables, UFW, firewalld and eBPF. It is not affiliated with these projects.</source>
        <translation>Программа использует nftables, iptables, UFW, firewalld и eBPF. Она не связана с этими проектами.</translation>
    </message>
    <message>
        <source>MIT license</source>
        <translation>Лицензия MIT</translation>
    </message>
</context>
<context>
    <name>netguard::Catalog</name>
    <message>
        <source>Malformed packet</source>
        <translation>Некорректный пакет</translation>
    </message>
    <message>
        <source>The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks.</source>
        <translation>Длины или параметры заголовка противоречивы. Такие пакеты ищут ошибки в сетевых стеках.</translation>
    </message>
    <message>
        <source>LAND attack</source>
        <translation>Атака LAND</translation>
    </message>
    <message>
        <source>The source and the destination are identical, which made old systems answer to themselves.</source>
        <translation>Источник и назначение совпадают, из-за чего старые системы отвечали сами себе.</translation>
    </message>
    <message>
        <source>Impossible source address</source>
        <translation>Невозможный адрес источника</translation>
    </message>
    <message>
        <source>The source is a loopback or multicast address: the packet was forged.</source>
        <translation>Источник — адрес loopback или групповой адрес: пакет подделан.</translation>
    </message>
    <message>
        <source>Source routing</source>
        <translation>Маршрутизация от источника</translation>
    </message>
    <message>
        <source>The sender chooses the path of the packet to go around a firewall.</source>
        <translation>Отправитель выбирает маршрут пакета, чтобы обойти брандмауэр.</translation>
    </message>
    <message>
        <source>Oversized fragments</source>
        <translation>Слишком большие фрагменты</translation>
    </message>
    <message>
        <source>The fragments exceed 65535 bytes once joined.</source>
        <translation>После сборки фрагменты превышают 65535 байт.</translation>
    </message>
    <message>
        <source>Tiny fragment</source>
        <translation>Крошечный фрагмент</translation>
    </message>
    <message>
        <source>The TCP header is cut to hide the ports from a simple filter.</source>
        <translation>Заголовок TCP разрезан, чтобы скрыть порты от простого фильтра.</translation>
    </message>
    <message>
        <source>Teardrop attack</source>
        <translation>Атака Teardrop</translation>
    </message>
    <message>
        <source>The fragments overlap, which corrupted the memory of old systems.</source>
        <translation>Фрагменты перекрываются, что повреждало память старых систем.</translation>
    </message>
    <message>
        <source>IPv6 routing header type 0</source>
        <translation>Заголовок маршрутизации IPv6 типа 0</translation>
    </message>
    <message>
        <source>This obsolete header multiplies the traffic between two routers.</source>
        <translation>Этот устаревший заголовок многократно увеличивает трафик между двумя маршрутизаторами.</translation>
    </message>
    <message>
        <source>Ping of death</source>
        <translation>Ping of death</translation>
    </message>
    <message>
        <source>A ping larger than 65535 bytes once joined.</source>
        <translation>Ping, размер которого после сборки превышает 65535 байт.</translation>
    </message>
    <message>
        <source>Smurf attack</source>
        <translation>Атака Smurf</translation>
    </message>
    <message>
        <source>A ping is sent to a whole network with the address of the victim as source.</source>
        <translation>Ping отправляется всей сети с адресом жертвы в качестве источника.</translation>
    </message>
    <message>
        <source>ICMP redirect</source>
        <translation>Перенаправление ICMP</translation>
    </message>
    <message>
        <source>A computer asks to send the traffic through another router.</source>
        <translation>Компьютер просит направлять трафик через другой маршрутизатор.</translation>
    </message>
    <message>
        <source>ICMP flood</source>
        <translation>ICMP-флуд</translation>
    </message>
    <message>
        <source>A large quantity of pings saturates the computer or its connection.</source>
        <translation>Большое количество ping-запросов перегружает компьютер или его канал связи.</translation>
    </message>
    <message>
        <source>Bad Neighbor</source>
        <translation>Bad Neighbor</translation>
    </message>
    <message>
        <source>A router advertisement with a malformed list of DNS servers, aimed at Windows.</source>
        <translation>Объявление маршрутизатора с некорректным списком DNS-серверов, нацеленное на Windows.</translation>
    </message>
    <message>
        <source>Unexpected IPv6 router</source>
        <translation>Неожиданный маршрутизатор IPv6</translation>
    </message>
    <message>
        <source>A second computer announces itself as the router of the network.</source>
        <translation>Второй компьютер объявляет себя маршрутизатором сети.</translation>
    </message>
    <message>
        <source>Router advertisement flood</source>
        <translation>Флуд объявлениями маршрутизатора</translation>
    </message>
    <message>
        <source>Thousands of router advertisements exhaust the systems of the network.</source>
        <translation>Тысячи объявлений маршрутизатора истощают ресурсы систем в сети.</translation>
    </message>
    <message>
        <source>IPv6 neighbor spoofing</source>
        <translation>Подмена соседа IPv6</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv6 address.</source>
        <translation>Два компьютера претендуют на один и тот же адрес IPv6.</translation>
    </message>
    <message>
        <source>ARP spoofing</source>
        <translation>ARP-спуфинг</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv4 address. One of them may be reading the traffic.</source>
        <translation>Два компьютера претендуют на один и тот же адрес IPv4. Возможно, один из них читает трафик.</translation>
    </message>
    <message>
        <source>ARP flood</source>
        <translation>ARP-флуд</translation>
    </message>
    <message>
        <source>A large quantity of ARP messages, to fill the tables of the network.</source>
        <translation>Большое количество сообщений ARP для переполнения таблиц сети.</translation>
    </message>
    <message>
        <source>Unexpected DHCP server</source>
        <translation>Неожиданный DHCP-сервер</translation>
    </message>
    <message>
        <source>A second DHCP server answers on the network. It can redirect the traffic.</source>
        <translation>В сети отвечает второй DHCP-сервер. Он может перенаправить трафик.</translation>
    </message>
    <message>
        <source>SYN flood</source>
        <translation>SYN-флуд</translation>
    </message>
    <message>
        <source>Many connections are opened and never completed, to exhaust the server.</source>
        <translation>Множество соединений открывается, но не завершается, чтобы истощить ресурсы сервера.</translation>
    </message>
    <message>
        <source>Impossible TCP flags</source>
        <translation>Невозможные флаги TCP</translation>
    </message>
    <message>
        <source>The packet opens and closes a connection at the same time.</source>
        <translation>Пакет одновременно открывает и закрывает соединение.</translation>
    </message>
    <message>
        <source>WinNuke</source>
        <translation>WinNuke</translation>
    </message>
    <message>
        <source>Urgent data sent to NetBIOS, which stopped old Windows systems.</source>
        <translation>Срочные данные, отправленные в NetBIOS, которые останавливали старые системы Windows.</translation>
    </message>
    <message>
        <source>SACK Panic</source>
        <translation>SACK Panic</translation>
    </message>
    <message>
        <source>A very small segment size with selective acknowledgments, which can stop Linux.</source>
        <translation>Очень малый размер сегмента с выборочными подтверждениями, что может остановить Linux.</translation>
    </message>
    <message>
        <source>UDP flood</source>
        <translation>UDP-флуд</translation>
    </message>
    <message>
        <source>A large quantity of unexpected datagrams saturates the computer.</source>
        <translation>Большое количество неожиданных датаграмм перегружает компьютер.</translation>
    </message>
    <message>
        <source>Fraggle or echo loop</source>
        <translation>Fraggle или петля echo</translation>
    </message>
    <message>
        <source>The obsolete services echo and chargen answer to each other without end.</source>
        <translation>Устаревшие службы echo и chargen бесконечно отвечают друг другу.</translation>
    </message>
    <message>
        <source>Reflected flood</source>
        <translation>Отражённый флуд</translation>
    </message>
    <message>
        <source>Servers send large answers to questions that this computer did not ask.</source>
        <translation>Серверы отправляют большие ответы на запросы, которых этот компьютер не делал.</translation>
    </message>
    <message>
        <source>TCP port scan</source>
        <translation>Сканирование портов TCP</translation>
    </message>
    <message>
        <source>One computer tries many ports to find a service to attack.</source>
        <translation>Один компьютер перебирает множество портов в поисках службы для атаки.</translation>
    </message>
    <message>
        <source>NULL scan</source>
        <translation>NULL-сканирование</translation>
    </message>
    <message>
        <source>Packets without any flag, to recognize the open ports discreetly.</source>
        <translation>Пакеты без флагов для скрытного определения открытых портов.</translation>
    </message>
    <message>
        <source>FIN scan</source>
        <translation>FIN-сканирование</translation>
    </message>
    <message>
        <source>Packets that close a connection that does not exist, to recognize the open ports.</source>
        <translation>Пакеты, закрывающие несуществующее соединение, для определения открытых портов.</translation>
    </message>
    <message>
        <source>XMAS scan</source>
        <translation>XMAS-сканирование</translation>
    </message>
    <message>
        <source>Packets with an impossible combination of flags, to recognize the open ports.</source>
        <translation>Пакеты с невозможным сочетанием флагов для определения открытых портов.</translation>
    </message>
    <message>
        <source>UDP port scan</source>
        <translation>Сканирование портов UDP</translation>
    </message>
    <message>
        <source>One computer tries many UDP ports to find a service to attack.</source>
        <translation>Один компьютер перебирает множество портов UDP в поисках службы для атаки.</translation>
    </message>
    <message>
        <source>Scan started by this computer</source>
        <translation>Сканирование с этого компьютера</translation>
    </message>
    <message>
        <source>This computer contacts many others on a port that worms use. It may be infected.</source>
        <translation>Этот компьютер обращается ко многим другим по порту, который используют черви. Возможно, он заражён.</translation>
    </message>
    <message>
        <source>Repeated SSH logins</source>
        <translation>Повторяющиеся входы по SSH</translation>
    </message>
    <message>
        <source>One computer connects again and again, as when it tries passwords.</source>
        <translation>Один компьютер подключается снова и снова, как при подборе паролей.</translation>
    </message>
    <message>
        <source>Repeated FTP logins</source>
        <translation>Повторяющиеся входы по FTP</translation>
    </message>
    <message>
        <source>Repeated Telnet logins</source>
        <translation>Повторяющиеся входы по Telnet</translation>
    </message>
    <message>
        <source>Repeated RDP logins</source>
        <translation>Повторяющиеся входы по RDP</translation>
    </message>
    <message>
        <source>Repeated VNC logins</source>
        <translation>Повторяющиеся входы по VNC</translation>
    </message>
    <message>
        <source>NTP monlist amplification</source>
        <translation>Усиление через NTP monlist</translation>
    </message>
    <message>
        <source>A small request that makes an old NTP server send a large answer to a victim.</source>
        <translation>Небольшой запрос, из-за которого старый NTP-сервер отправляет жертве большой ответ.</translation>
    </message>
    <message>
        <source>memcached amplification</source>
        <translation>Усиление через memcached</translation>
    </message>
    <message>
        <source>A request to memcached over UDP, which can multiply a traffic by 50000.</source>
        <translation>Запрос к memcached по UDP, способный увеличить трафик в 50000 раз.</translation>
    </message>
    <message>
        <source>DNS amplification</source>
        <translation>Усиление через DNS</translation>
    </message>
    <message>
        <source>A request of type ANY, used to send a large answer to a victim.</source>
        <translation>Запрос типа ANY, с помощью которого жертве отправляют большой ответ.</translation>
    </message>
    <message>
        <source>DNS tunnel</source>
        <translation>DNS-туннель</translation>
    </message>
    <message>
        <source>This computer sends many very long names to one domain. Data may be leaving hidden in DNS.</source>
        <translation>Этот компьютер отправляет множество очень длинных имён одному домену. Возможно, через DNS скрытно передаются данные.</translation>
    </message>
    <message>
        <source>Heartbleed</source>
        <translation>Heartbleed</translation>
    </message>
    <message>
        <source>A TLS message asks for more bytes than it sent, to read the memory of the server.</source>
        <translation>Сообщение TLS запрашивает больше байтов, чем отправило, чтобы прочитать память сервера.</translation>
    </message>
    <message>
        <source>Log4Shell</source>
        <translation>Log4Shell</translation>
    </message>
    <message>
        <source>A text that makes Log4j load a program from the attacker.</source>
        <translation>Текст, который заставляет Log4j загрузить программу злоумышленника.</translation>
    </message>
    <message>
        <source>Shellshock</source>
        <translation>Shellshock</translation>
    </message>
    <message>
        <source>A function definition in a header, which old versions of Bash execute.</source>
        <translation>Определение функции в заголовке, которое выполняют старые версии Bash.</translation>
    </message>
    <message>
        <source>Spring4Shell</source>
        <translation>Spring4Shell</translation>
    </message>
    <message>
        <source>A parameter that changes the class loader of Spring.</source>
        <translation>Параметр, изменяющий загрузчик классов Spring.</translation>
    </message>
    <message>
        <source>Spring Cloud Function</source>
        <translation>Spring Cloud Function</translation>
    </message>
    <message>
        <source>A routing expression that Spring executes.</source>
        <translation>Выражение маршрутизации, которое выполняет Spring.</translation>
    </message>
    <message>
        <source>Apache Struts</source>
        <translation>Apache Struts</translation>
    </message>
    <message>
        <source>An OGNL expression in a header or in an address.</source>
        <translation>Выражение OGNL в заголовке или в URL.</translation>
    </message>
    <message>
        <source>Apache path traversal</source>
        <translation>Обход каталога в Apache</translation>
    </message>
    <message>
        <source>An encoded path that leaves the directory of the site.</source>
        <translation>Закодированный путь, выходящий за пределы каталога сайта.</translation>
    </message>
    <message>
        <source>PHP-CGI argument injection</source>
        <translation>Внедрение аргументов PHP-CGI</translation>
    </message>
    <message>
        <source>Options given to PHP through the address.</source>
        <translation>Параметры, переданные PHP через URL.</translation>
    </message>
    <message>
        <source>PHPUnit</source>
        <translation>PHPUnit</translation>
    </message>
    <message>
        <source>A development tool left on a server, which executes the code that it receives.</source>
        <translation>Оставленный на сервере инструмент разработки, который выполняет полученный код.</translation>
    </message>
    <message>
        <source>Atlassian Confluence</source>
        <translation>Atlassian Confluence</translation>
    </message>
    <message>
        <source>An OGNL expression, or the creation of an administrator.</source>
        <translation>Выражение OGNL или создание администратора.</translation>
    </message>
    <message>
        <source>Citrix ADC</source>
        <translation>Citrix ADC</translation>
    </message>
    <message>
        <source>A path traversal on a gateway.</source>
        <translation>Обход каталога на шлюзе.</translation>
    </message>
    <message>
        <source>F5 BIG-IP</source>
        <translation>F5 BIG-IP</translation>
    </message>
    <message>
        <source>Access to the administration without a password.</source>
        <translation>Доступ к администрированию без пароля.</translation>
    </message>
    <message>
        <source>Fortinet VPN file reading</source>
        <translation>Чтение файлов Fortinet VPN</translation>
    </message>
    <message>
        <source>Reads the sessions of a VPN gateway.</source>
        <translation>Читает сеансы VPN-шлюза.</translation>
    </message>
    <message>
        <source>Pulse Secure file reading</source>
        <translation>Чтение файлов Pulse Secure</translation>
    </message>
    <message>
        <source>Reads any file of a VPN gateway.</source>
        <translation>Читает любые файлы VPN-шлюза.</translation>
    </message>
    <message>
        <source>ProxyShell</source>
        <translation>ProxyShell</translation>
    </message>
    <message>
        <source>Access to the internal services of Microsoft Exchange.</source>
        <translation>Доступ к внутренним службам Microsoft Exchange.</translation>
    </message>
    <message>
        <source>VMware vCenter upload</source>
        <translation>Загрузка файла в VMware vCenter</translation>
    </message>
    <message>
        <source>Sends a program to the server.</source>
        <translation>Отправляет программу на сервер.</translation>
    </message>
    <message>
        <source>Oracle WebLogic</source>
        <translation>Oracle WebLogic</translation>
    </message>
    <message>
        <source>Reaches the administration console without a password.</source>
        <translation>Получает доступ к консоли администрирования без пароля.</translation>
    </message>
    <message>
        <source>Drupalgeddon 2</source>
        <translation>Drupalgeddon 2</translation>
    </message>
    <message>
        <source>A form field that Drupal executes.</source>
        <translation>Поле формы, содержимое которого выполняет Drupal.</translation>
    </message>
    <message>
        <source>ThinkPHP</source>
        <translation>ThinkPHP</translation>
    </message>
    <message>
        <source>Calls a function of PHP through the address.</source>
        <translation>Вызывает функцию PHP через URL.</translation>
    </message>
    <message>
        <source>GPON router</source>
        <translation>Маршрутизатор GPON</translation>
    </message>
    <message>
        <source>Commands sent to a home router.</source>
        <translation>Команды, отправленные домашнему маршрутизатору.</translation>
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
        <translation>Команды, отправленные маршрутизатору через UPnP.</translation>
    </message>
    <message>
        <source>Huawei HG532</source>
        <translation>Huawei HG532</translation>
    </message>
    <message>
        <source>Commands sent to a router through its update service.</source>
        <translation>Команды, отправленные маршрутизатору через его службу обновления.</translation>
    </message>
    <message>
        <source>Elasticsearch script</source>
        <translation>Скрипт Elasticsearch</translation>
    </message>
    <message>
        <source>A script that leaves its sandbox.</source>
        <translation>Скрипт, выходящий за пределы своей песочницы.</translation>
    </message>
    <message>
        <source>Jenkins file reading</source>
        <translation>Чтение файлов Jenkins</translation>
    </message>
    <message>
        <source>Reads the files of the server through the command line interface.</source>
        <translation>Читает файлы сервера через интерфейс командной строки.</translation>
    </message>
    <message>
        <source>TeamCity authentication bypass</source>
        <translation>Обход аутентификации TeamCity</translation>
    </message>
    <message>
        <source>Creates an administrator without a password.</source>
        <translation>Создаёт администратора, не зная пароля.</translation>
    </message>
    <message>
        <source>ScreenConnect setup</source>
        <translation>Первоначальная настройка ScreenConnect</translation>
    </message>
    <message>
        <source>Starts the first configuration again to create an administrator.</source>
        <translation>Повторно запускает первоначальную настройку, чтобы создать администратора.</translation>
    </message>
    <message>
        <source>PAN-OS GlobalProtect</source>
        <translation>PAN-OS GlobalProtect</translation>
    </message>
    <message>
        <source>A session name that becomes a command.</source>
        <translation>Имя сеанса, которое превращается в команду.</translation>
    </message>
    <message>
        <source>Apache ActiveMQ</source>
        <translation>Apache ActiveMQ</translation>
    </message>
    <message>
        <source>A message that loads a configuration from the attacker.</source>
        <translation>Сообщение, загружающее конфигурацию злоумышленника.</translation>
    </message>
    <message>
        <source>MOVEit Transfer</source>
        <translation>MOVEit Transfer</translation>
    </message>
    <message>
        <source>A forged header that reaches the database.</source>
        <translation>Поддельный заголовок, который достигает базы данных.</translation>
    </message>
    <message>
        <source>Command in an address</source>
        <translation>Команда в URL</translation>
    </message>
    <message>
        <source>A shell command hidden in the address of a page.</source>
        <translation>Команда оболочки, скрытая в URL страницы.</translation>
    </message>
    <message>
        <source>Path traversal</source>
        <translation>Обход каталога</translation>
    </message>
    <message>
        <source>An address that tries to leave the directory of the site.</source>
        <translation>URL, который пытается выйти за пределы каталога сайта.</translation>
    </message>
    <message>
        <source>SQL injection</source>
        <translation>SQL-инъекция</translation>
    </message>
    <message>
        <source>A database request hidden in the address of a page.</source>
        <translation>Запрос к базе данных, скрытый в URL страницы.</translation>
    </message>
    <message>
        <source>EternalBlue</source>
        <translation>EternalBlue</translation>
    </message>
    <message>
        <source>An obsolete SMBv1 transaction, as used by WannaCry.</source>
        <translation>Устаревшая транзакция SMBv1, которую использовал WannaCry.</translation>
    </message>
    <message>
        <source>SMBv1 transaction session setup</source>
        <translation>Установка сеанса транзакции SMBv1</translation>
    </message>
    <message>
        <source>The message by which the DoublePulsar implant is contacted.</source>
        <translation>Сообщение, с помощью которого обращаются к импланту DoublePulsar.</translation>
    </message>
    <message>
        <source>SMBGhost</source>
        <translation>SMBGhost</translation>
    </message>
    <message>
        <source>A compressed SMB message, which can overflow the memory of Windows 10.</source>
        <translation>Сжатое сообщение SMB, способное вызвать переполнение памяти в Windows 10.</translation>
    </message>
    <message>
        <source>BlueKeep</source>
        <translation>BlueKeep</translation>
    </message>
    <message>
        <source>A reserved channel opened too early in a remote desktop session.</source>
        <translation>Зарезервированный канал, открытый слишком рано в сеансе удалённого рабочего стола.</translation>
    </message>
    <message>
        <source>SQL Slammer</source>
        <translation>SQL Slammer</translation>
    </message>
    <message>
        <source>The worm that spreads through SQL Server Resolution.</source>
        <translation>Червь, распространяющийся через SQL Server Resolution.</translation>
    </message>
    <message>
        <source>Redis takeover</source>
        <translation>Захват Redis</translation>
    </message>
    <message>
        <source>Changes the files of Redis to write a program on the computer.</source>
        <translation>Изменяет файлы Redis, чтобы записать программу на компьютер.</translation>
    </message>
    <message>
        <source>vsftpd back door</source>
        <translation>Бэкдор vsftpd</translation>
    </message>
    <message>
        <source>The user name that opens a hidden access in a modified version of vsftpd.</source>
        <translation>Имя пользователя, открывающее скрытый доступ в изменённой версии vsftpd.</translation>
    </message>
    <message>
        <source>ProFTPD copy</source>
        <translation>Копирование в ProFTPD</translation>
    </message>
    <message>
        <source>Copies files without a password.</source>
        <translation>Копирует файлы без пароля.</translation>
    </message>
    <message>
        <source>libssh authentication bypass</source>
        <translation>Обход аутентификации libssh</translation>
    </message>
    <message>
        <source>The client announces that it is already authenticated.</source>
        <translation>Клиент заявляет, что уже прошёл аутентификацию.</translation>
    </message>
    <message>
        <source>Docker without a password</source>
        <translation>Docker без пароля</translation>
    </message>
    <message>
        <source>Creates a container through the unprotected interface of Docker.</source>
        <translation>Создаёт контейнер через незащищённый интерфейс Docker.</translation>
    </message>
</context>
<context>
    <name>netguard::ComputerPage</name>
    <message>
        <source>Computer</source>
        <translation>Компьютер</translation>
    </message>
    <message>
        <source>Resistance of the system to attacks by the network and by USB. Every correction can be undone.</source>
        <translation>Устойчивость системы к атакам по сети и через USB. Любое исправление можно отменить.</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>Проверить снова</translation>
    </message>
    <message>
        <source>Network</source>
        <translation>Сеть</translation>
    </message>
    <message>
        <source>USB</source>
        <translation>USB</translation>
    </message>
    <message>
        <source>%1 of %2 controls succeed</source>
        <translation>Пройдено проверок: %1 из %2</translation>
    </message>
    <message>
        <source>Current state: %1</source>
        <translation>Текущее состояние: %1</translation>
    </message>
    <message>
        <source>Correction: %1</source>
        <translation>Исправление: %1</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Отменить</translation>
    </message>
    <message>
        <source>Correct…</source>
        <translation>Исправить…</translation>
    </message>
    <message>
        <source>Correct</source>
        <translation>Исправить</translation>
    </message>
    <message>
        <source>This file will be created: %1</source>
        <translation>Будет создан файл: %1</translation>
    </message>
</context>
<context>
    <name>netguard::DashboardPage</name>
    <message>
        <source>Dashboard</source>
        <translation>Обзор</translation>
    </message>
    <message>
        <source>Protection and traffic of this computer in real time.</source>
        <translation>Защита и трафик этого компьютера в реальном времени.</translation>
    </message>
    <message>
        <source>Reachable ports</source>
        <translation>Доступные порты</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>Заблокированные соединения</translation>
    </message>
    <message>
        <source>Attacks in 24 hours</source>
        <translation>Атаки за 24 часа</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>Уязвимости</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>Трафик</translation>
    </message>
    <message>
        <source>Latest blocked flows</source>
        <translation>Последние заблокированные соединения</translation>
    </message>
    <message>
        <source>Open a flow to accept it, to refuse it or to examine it.</source>
        <translation>Откройте запись, чтобы разрешить, отклонить или изучить соединение.</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>Подробности</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>Отключить брандмауэр</translation>
    </message>
    <message>
        <source>Activate the firewall</source>
        <translation>Включить брандмауэр</translation>
    </message>
    <message>
        <source>%1 deserve your attention</source>
        <translation>Требуют внимания: %1</translation>
    </message>
    <message>
        <source>No sensitive service</source>
        <translation>Нет потенциально опасных служб</translation>
    </message>
    <message>
        <source>%1 incoming, %2 outgoing</source>
        <translation>Входящих: %1, исходящих: %2</translation>
    </message>
    <message>
        <source>See the details</source>
        <translation>Подробнее</translation>
    </message>
    <message>
        <source>Nothing suspicious</source>
        <translation>Ничего подозрительного</translation>
    </message>
    <message>
        <source>Not updated yet</source>
        <translation>Ещё не обновлялось</translation>
    </message>
    <message>
        <source>%1 used by attackers</source>
        <translation>Используются в атаках: %1</translation>
    </message>
    <message>
        <source>%1 can be corrected now</source>
        <translation>Можно исправить сейчас: %1</translation>
    </message>
    <message>
        <source>Not protected</source>
        <translation>Нет защиты</translation>
    </message>
    <message>
        <source>The service is not running.</source>
        <translation>Служба не запущена.</translation>
    </message>
    <message>
        <source>Reading the state…</source>
        <translation>Чтение состояния…</translation>
    </message>
    <message>
        <source>The traffic is not observed</source>
        <translation>Трафик не отслеживается</translation>
    </message>
    <message>
        <source>The firewall is not active</source>
        <translation>Брандмауэр не включён</translation>
    </message>
    <message>
        <source>The traffic is observed, but nothing is blocked.</source>
        <translation>Трафик отслеживается, но ничего не блокируется.</translation>
    </message>
    <message>
        <source>Attacks were detected today</source>
        <translation>Сегодня обнаружены атаки</translation>
    </message>
    <message>
        <source>Read the page &quot;Threats&quot;.</source>
        <translation>Откройте страницу «Угрозы».</translation>
    </message>
    <message>
        <source>Blocked flows wait for your decision</source>
        <translation>Заблокированные соединения ждут вашего решения</translation>
    </message>
    <message>
        <source>Protected by another configuration</source>
        <translation>Защищено другой конфигурацией</translation>
    </message>
    <message>
        <source>%1 already filters on this computer. Its own rules apply.</source>
        <translation>%1 уже фильтрует трафик на этом компьютере. Действуют его собственные правила.</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>Режим аудита</translation>
    </message>
    <message>
        <source>The refused flows are recorded, but accepted.</source>
        <translation>Отклоняемые соединения записываются, но пропускаются.</translation>
    </message>
    <message>
        <source>The network is protected</source>
        <translation>Сеть защищена</translation>
    </message>
    <message>
        <source>The firewall is active, with %1.</source>
        <translation>Брандмауэр включён, механизм: %1.</translation>
    </message>
</context>
<context>
    <name>netguard::FirewallDialog</name>
    <message>
        <source>Activate the firewall</source>
        <translation>Включить брандмауэр</translation>
    </message>
    <message>
        <source>The connections that other computers start will be refused, except those of the services that you keep below. What you start yourself continues to work.</source>
        <translation>Соединения, которые устанавливают другие компьютеры, будут отклоняться, кроме соединений со службами, оставленными ниже. Соединения, которые устанавливаете вы сами, продолжат работать.</translation>
    </message>
    <message>
        <source>Services that stay reachable</source>
        <translation>Службы, которые останутся доступными</translation>
    </message>
    <message>
        <source>Reading the ports…</source>
        <translation>Чтение портов…</translation>
    </message>
    <message>
        <source>Engine: %1. You will have %2 seconds to confirm that everything works. Without an answer, the firewall is undone.</source>
        <translation>Механизм: %1. У вас будет %2 с, чтобы подтвердить, что всё работает. Если ответа не будет, включение брандмауэра будет отменено.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>Включить</translation>
    </message>
    <message>
        <source>No program waits for connections from the network.</source>
        <translation>Ни одна программа не ожидает соединений из сети.</translation>
    </message>
</context>
<context>
    <name>netguard::FlowDialog</name>
    <message>
        <source>Blocked flow</source>
        <translation>Заблокированное соединение</translation>
    </message>
    <message>
        <source>%1 wants to reach %2 on this computer</source>
        <translation>%1 пытается подключиться к %2 на этом компьютере</translation>
    </message>
    <message>
        <source>This computer wants to reach %2 on %1</source>
        <translation>Этот компьютер пытается подключиться к %2 на %1</translation>
    </message>
    <message>
        <source>%3 wants to reach %2 on %1</source>
        <translation>%3 пытается подключиться к %2 на %1</translation>
    </message>
    <message>
        <source>Risk: %1</source>
        <translation>Риск: %1</translation>
    </message>
    <message>
        <source>Your decision applies to</source>
        <translation>Ваше решение распространяется на</translation>
    </message>
    <message>
        <source>only this remote computer (%1)</source>
        <translation>только этот удалённый компьютер (%1)</translation>
    </message>
    <message>
        <source>only this service (%1)</source>
        <translation>только эту службу (%1)</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>Всегда</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>До перезапуска службы</translation>
    </message>
    <message>
        <source>For 10 minutes</source>
        <translation>На 10 минут</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>На один час</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>На один день</translation>
    </message>
    <message>
        <source>Refuse and block</source>
        <translation>Отклонить и заблокировать</translation>
    </message>
    <message>
        <source>OK, I accept it</source>
        <translation>ОК, разрешить</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Highest layer</source>
        <translation>Высший уровень</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>Источник</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>Назначение</translation>
    </message>
    <message>
        <source>Name of the remote computer</source>
        <translation>Имя удалённого компьютера</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>неизвестно</translation>
    </message>
    <message>
        <source>System of the remote computer</source>
        <translation>Система удалённого компьютера</translation>
    </message>
    <message>
        <source>probably %1 (%2)</source>
        <translation>вероятно, %1 (%2)</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Программа</translation>
    </message>
    <message>
        <source>unknown, it already ended</source>
        <translation>неизвестно, программа уже завершилась</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>Учётная запись</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>Интерфейс</translation>
    </message>
    <message>
        <source>Attempts</source>
        <translation>Попытки</translation>
    </message>
    <message>
        <source>%1, the last one at %2</source>
        <translation>%1, последняя: %2</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>Режим аудита</translation>
    </message>
    <message>
        <source>this flow was recorded, but not blocked</source>
        <translation>это соединение записано, но не заблокировано</translation>
    </message>
    <message>
        <source>This engine only gives the header of the packet.</source>
        <translation>Этот механизм предоставляет только заголовок пакета.</translation>
    </message>
    <message>
        <source>Less information</source>
        <translation>Меньше сведений</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>Больше сведений</translation>
    </message>
</context>
<context>
    <name>netguard::FlowTable</name>
    <message>
        <source>Direction</source>
        <translation>Направление</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>Удалённый компьютер</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Имя</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>Служба</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Программа</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>Число</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>Риск</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>Последний раз</translation>
    </message>
    <message>
        <source>Decision</source>
        <translation>Решение</translation>
    </message>
    <message>
        <source>No blocked flow.</source>
        <translation>Нет заблокированных соединений.</translation>
    </message>
</context>
<context>
    <name>netguard::HistoryPage</name>
    <message>
        <source>History</source>
        <translation>Журнал</translation>
    </message>
    <message>
        <source>Every change of the protection, with its author.</source>
        <translation>Все изменения защиты с указанием автора.</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>Поиск</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>Время</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>Событие</translation>
    </message>
    <message>
        <source>Subject</source>
        <translation>Объект</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Автор</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>Подробности</translation>
    </message>
    <message>
        <source>Nothing happened yet.</source>
        <translation>Событий пока нет.</translation>
    </message>
    <message>
        <source>Older events</source>
        <translation>Более ранние события</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>Служба</translation>
    </message>
</context>
<context>
    <name>netguard::KnockDialog</name>
    <message>
        <source>Enabled</source>
        <translation>Включено</translation>
    </message>
    <message>
        <source>Edit the sequence</source>
        <translation>Изменить последовательность</translation>
    </message>
    <message>
        <source>Add a sequence</source>
        <translation>Добавить последовательность</translation>
    </message>
    <message>
        <source>Recognition</source>
        <translation>Распознавание</translation>
    </message>
    <message>
        <source>Sequence of ports</source>
        <translation>Последовательность портов</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>Подписанный пакет</translation>
    </message>
    <message>
        <source>Random</source>
        <translation>Случайно</translation>
    </message>
    <message>
        <source> seconds</source>
        <translation> с</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Имя</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>Метод</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>Шаги</translation>
    </message>
    <message>
        <source>Maximum duration</source>
        <translation>Максимальная длительность</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>Ключ</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Действие</translation>
    </message>
    <message>
        <source>None</source>
        <translation>Нет</translation>
    </message>
    <message>
        <source>None. For example /usr/local/sbin/my-script</source>
        <translation>Нет. Например, /usr/local/sbin/my-script</translation>
    </message>
    <message>
        <source>Port to open for the sender</source>
        <translation>Порт, открываемый для отправителя</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Open during</source>
        <translation>Открыть на</translation>
    </message>
    <message>
        <source>Program to start</source>
        <translation>Запускаемая программа</translation>
    </message>
    <message>
        <source>Arguments</source>
        <translation>Аргументы</translation>
    </message>
    <message>
        <source>With the account</source>
        <translation>От имени учётной записи</translation>
    </message>
    <message>
        <source>The program and its directories must belong to root. It starts without a shell, and receives the address of the sender in the variable KNOCK_SOURCE.</source>
        <translation>Программа и её каталоги должны принадлежать root. Она запускается без командной оболочки и получает адрес отправителя в переменной KNOCK_SOURCE.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <source>One UDP port. Copy the key in a private file of the other computer, then run: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. Both clocks must agree.</source>
        <translation>Один порт UDP. Скопируйте ключ в файл с ограниченным доступом на другом компьютере, затем выполните: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. Часы обоих компьютеров должны совпадать.</translation>
    </message>
    <message>
        <source>Between 3 and 10 ports, not in order. From the other computer: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</source>
        <translation>От 3 до 10 портов, не по порядку. С другого компьютера: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</translation>
    </message>
</context>
<context>
    <name>netguard::KnockPage</name>
    <message>
        <source>Port knocking</source>
        <translation>Port knocking</translation>
    </message>
    <message>
        <source>A secret sequence of packets opens a port for its sender, or starts a program. Somebody who observes the network can repeat a sequence. A signed packet has no such weakness. In both cases, keep the usual authentication of the service.</source>
        <translation>Секретная последовательность пакетов открывает порт для отправителя или запускает программу. Тот, кто наблюдает за сетью, может повторить последовательность. У подписанного пакета такого недостатка нет. В обоих случаях сохраняйте обычную аутентификацию службы.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Имя</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>Метод</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>Шаги</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Действие</translation>
    </message>
    <message>
        <source>Last use</source>
        <translation>Последнее использование</translation>
    </message>
    <message>
        <source>State</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <source>No sequence. Reading them needs the rights of an administrator.</source>
        <translation>Нет последовательностей. Для их просмотра требуются права администратора.</translation>
    </message>
    <message>
        <source>Show the sequences</source>
        <translation>Показать последовательности</translation>
    </message>
    <message>
        <source>Add a sequence…</source>
        <translation>Добавить последовательность…</translation>
    </message>
    <message>
        <source>Edit…</source>
        <translation>Изменить…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <source>Opens %1 %2 for %3 seconds</source>
        <translation>Открывает %1 %2 на %3 с</translation>
    </message>
    <message>
        <source>Starts %1</source>
        <translation>Запускает %1</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>Подписанный пакет</translation>
    </message>
    <message>
        <source>Sequence</source>
        <translation>Последовательность</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>Включено</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>Отключено</translation>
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
        <translation>Обзор</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>Трафик</translation>
    </message>
    <message>
        <source>Ports</source>
        <translation>Порты</translation>
    </message>
    <message>
        <source>Rules</source>
        <translation>Правила</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>Угрозы</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>Port knocking</translation>
    </message>
    <message>
        <source>Computer</source>
        <translation>Компьютер</translation>
    </message>
    <message>
        <source>History</source>
        <translation>Журнал</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Настройки</translation>
    </message>
    <message>
        <source>Navigation</source>
        <translation>Навигация</translation>
    </message>
    <message>
        <source>About</source>
        <translation>О программе</translation>
    </message>
    <message>
        <source>Version, license and project page</source>
        <translation>Версия, лицензия и страница проекта</translation>
    </message>
    <message>
        <source>The service is not running: the traffic is not observed, and nothing can be changed.</source>
        <translation>Служба не запущена: трафик не отслеживается, и ничего нельзя изменить.</translation>
    </message>
    <message>
        <source>Start the service</source>
        <translation>Запустить службу</translation>
    </message>
    <message>
        <source>Keep the firewall</source>
        <translation>Оставить брандмауэр</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>Отключить брандмауэр</translation>
    </message>
    <message>
        <source>Every service of this computer will be reachable from the network, and the blacklist will have no effect. Disable the firewall?</source>
        <translation>Все службы этого компьютера станут доступны из сети, а чёрный список не будет действовать. Отключить брандмауэр?</translation>
    </message>
    <message>
        <source>The firewall is active. Verify that your connections still work. Without a confirmation, it is undone in %1 seconds.</source>
        <translation>Брандмауэр включён. Убедитесь, что ваши соединения по-прежнему работают. Без подтверждения его включение будет отменено через %1 с.</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>Не удалось запустить службу.</translation>
    </message>
</context>
<context>
    <name>netguard::PortsPage</name>
    <message>
        <source>Ports</source>
        <translation>Порты</translation>
    </message>
    <message>
        <source>Programs that wait for connections, and what another computer can reach. The measure connects to each port from an isolated network of this computer, through the firewall. It cannot see what your router blocks.</source>
        <translation>Программы, ожидающие соединений, и то, что доступно другому компьютеру. Проверка подключается к каждому порту из изолированной сети этого компьютера через брандмауэр. Она не видит, что блокирует ваш маршрутизатор.</translation>
    </message>
    <message>
        <source>Measure from outside</source>
        <translation>Проверить извне</translation>
    </message>
    <message>
        <source>Also show the ports of this computer only</source>
        <translation>Показывать также порты, доступные только этому компьютеру</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>Порт</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>Служба</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Адрес</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Программа</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>Учётная запись</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>Брандмауэр</translation>
    </message>
    <message>
        <source>Seen from outside</source>
        <translation>Вид извне</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>Риск</translation>
    </message>
    <message>
        <source>Advice</source>
        <translation>Рекомендация</translation>
    </message>
    <message>
        <source>No port waits for connections from the network.</source>
        <translation>Ни один порт не ожидает соединений из сети.</translation>
    </message>
    <message>
        <source>Measuring…</source>
        <translation>Проверка…</translation>
    </message>
    <message>
        <source>Last measure: %1</source>
        <translation>Последняя проверка: %1</translation>
    </message>
    <message>
        <source>Not measured since the service started</source>
        <translation>Не проверялось с момента запуска службы</translation>
    </message>
</context>
<context>
    <name>netguard::RuleDialog</name>
    <message>
        <source>Add a rule</source>
        <translation>Добавить правило</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>Всегда</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>До перезапуска службы</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>На один час</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>На один день</translation>
    </message>
    <message>
        <source>Any. For example 192.0.2.0/24 or 2001:db8::1</source>
        <translation>Любой. Например, 192.0.2.0/24 или 2001:db8::1</translation>
    </message>
    <message>
        <source>Any. For example 443 or 8000-8010</source>
        <translation>Любой. Например, 443 или 8000-8010</translation>
    </message>
    <message>
        <source>Any. For example eth0</source>
        <translation>Любой. Например, eth0</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>Любой</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Действие</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>Направление</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>Удалённый компьютер</translation>
    </message>
    <message>
        <source>Destination port</source>
        <translation>Порт назначения</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>Интерфейс</translation>
    </message>
    <message>
        <source>Local account</source>
        <translation>Локальная учётная запись</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>Срок действия</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>Комментарий</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>Добавить</translation>
    </message>
</context>
<context>
    <name>netguard::RulesPage</name>
    <message>
        <source>Rules</source>
        <translation>Правила</translation>
    </message>
    <message>
        <source>What the firewall accepts and refuses. The blacklist has priority over the whitelist.</source>
        <translation>Что брандмауэр разрешает и отклоняет. Чёрный список имеет приоритет над белым.</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>Брандмауэр</translation>
    </message>
    <message>
        <source>Incoming flows without a rule</source>
        <translation>Входящие соединения без правила</translation>
    </message>
    <message>
        <source>Outgoing flows without a rule</source>
        <translation>Исходящие соединения без правила</translation>
    </message>
    <message>
        <source>Block the refused flows</source>
        <translation>Блокировать отклонённые соединения</translation>
    </message>
    <message>
        <source>Audit: record them without blocking</source>
        <translation>Аудит: записывать, не блокируя</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>Режим</translation>
    </message>
    <message>
        <source>Answer to ping</source>
        <translation>Отвечать на ping</translation>
    </message>
    <message>
        <source>Discover printers and devices of the local network (mDNS, SSDP)</source>
        <translation>Обнаруживать принтеры и устройства локальной сети (mDNS, SSDP)</translation>
    </message>
    <message>
        <source>Filtering engine</source>
        <translation>Механизм фильтрации</translation>
    </message>
    <message>
        <source>Technique that applies the rules. A missing engine is installed when you choose it. The rules move to the new engine without any unprotected moment.</source>
        <translation>Технология, которая применяет правила. Отсутствующий механизм устанавливается при его выборе. Правила переносятся в новый механизм без перерыва в защите.</translation>
    </message>
    <message>
        <source>Show the generated configuration</source>
        <translation>Показать созданную конфигурацию</translation>
    </message>
    <message>
        <source>Generated configuration</source>
        <translation>Созданная конфигурация</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>Направление</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>Удалённый компьютер</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>Порт</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>Срок действия</translation>
    </message>
    <message>
        <source>Origin</source>
        <translation>Происхождение</translation>
    </message>
    <message>
        <source>State</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>Комментарий</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>Белый список</translation>
    </message>
    <message>
        <source>No rule. The connections that you start yourself always work.</source>
        <translation>Нет правил. Соединения, которые устанавливаете вы сами, работают всегда.</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>Чёрный список</translation>
    </message>
    <message>
        <source>Nothing is explicitly refused.</source>
        <translation>Явных запретов нет.</translation>
    </message>
    <message>
        <source>Add a rule…</source>
        <translation>Добавить правило…</translation>
    </message>
    <message>
        <source>Enable or disable</source>
        <translation>Включить или отключить</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <source>The firewall is active.</source>
        <translation>Брандмауэр включён.</translation>
    </message>
    <message>
        <source>The firewall is not active. The rules are ready, but they have no effect.</source>
        <translation>Брандмауэр не включён. Правила готовы, но не действуют.</translation>
    </message>
    <message>
        <source>Disable</source>
        <translation>Отключить</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>Включить</translation>
    </message>
    <message>
        <source>recommended here</source>
        <translation>рекомендуется здесь</translation>
    </message>
    <message>
        <source>already active</source>
        <translation>уже активен</translation>
    </message>
    <message>
        <source>installing…</source>
        <translation>устанавливается…</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>установлен</translation>
    </message>
    <message>
        <source>installed when you choose it</source>
        <translation>устанавливается при выборе</translation>
    </message>
    <message>
        <source>not available</source>
        <translation>недоступен</translation>
    </message>
    <message>
        <source>Install %1</source>
        <translation>Установить %1</translation>
    </message>
    <message>
        <source>%1 is not installed. Install its package now with the package manager of the system?</source>
        <translation>%1 не установлен. Установить его пакет сейчас с помощью системного менеджера пакетов?</translation>
    </message>
    <message>
        <source>Until %1</source>
        <translation>До %1</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>Любой</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>Включено</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>Отключено</translation>
    </message>
</context>
<context>
    <name>netguard::SettingsPage</name>
    <message>
        <source>Settings</source>
        <translation>Настройки</translation>
    </message>
    <message>
        <source>Observation, updates, SSH notice and appearance.</source>
        <translation>Наблюдение, обновления, уведомление SSH и внешний вид.</translation>
    </message>
    <message>
        <source>Some settings were changed.</source>
        <translation>Некоторые настройки изменены.</translation>
    </message>
    <message>
        <source>Cancel the changes</source>
        <translation>Отменить изменения</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <source>Observation and defense</source>
        <translation>Наблюдение и защита</translation>
    </message>
    <message>
        <source>Examine the content of the unencrypted connections</source>
        <translation>Анализировать содержимое незашифрованных соединений</translation>
    </message>
    <message>
        <source>Recognizes the attacks against web servers and other services. Nothing is recorded except the attacks.</source>
        <translation>Распознаёт атаки на веб-серверы и другие службы. Ничего, кроме атак, не записывается.</translation>
    </message>
    <message>
        <source>Look up the names of the remote computers</source>
        <translation>Определять имена удалённых компьютеров</translation>
    </message>
    <message>
        <source>The name server of the network receives these questions</source>
        <translation>Эти запросы получает DNS-сервер сети</translation>
    </message>
    <message>
        <source>Record the accesses in both directions</source>
        <translation>Записывать обращения в обоих направлениях</translation>
    </message>
    <message>
        <source>Also written in /var/log/networkguard-manager/access.log</source>
        <translation>Также записывается в /var/log/networkguard-manager/access.log</translation>
    </message>
    <message>
        <source>Keep the history during</source>
        <translation>Хранить журнал в течение</translation>
    </message>
    <message>
        <source> days</source>
        <translation> дн.</translation>
    </message>
    <message>
        <source>Block the source of a serious attack during</source>
        <translation>Блокировать источник серьёзной атаки на</translation>
    </message>
    <message>
        <source> minutes</source>
        <translation> мин</translation>
    </message>
    <message>
        <source>Never</source>
        <translation>Никогда</translation>
    </message>
    <message>
        <source>Only an address that completed a connection is blocked, because the others can be forged. The router and the name servers are never blocked.</source>
        <translation>Блокируется только адрес, с которого было установлено полное соединение, поскольку остальные можно подделать. Маршрутизатор и DNS-серверы никогда не блокируются.</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>Уязвимости</translation>
    </message>
    <message>
        <source>Sources: CISA for the attacks in progress, FIRST for the probabilities, and OSV or the package manager for your packages.</source>
        <translation>Источники: CISA — текущие атаки, FIRST — вероятности, OSV или менеджер пакетов — ваши пакеты.</translation>
    </message>
    <message>
        <source>Update every</source>
        <translation>Обновлять каждые</translation>
    </message>
    <message>
        <source> hours</source>
        <translation> ч</translation>
    </message>
    <message>
        <source>Compare the installed packages with the vulnerabilities</source>
        <translation>Сверять установленные пакеты с базой уязвимостей</translation>
    </message>
    <message>
        <source>On Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the network packages are sent to osv.dev</source>
        <translation>В Debian, Ubuntu, Mint, Rocky и Alma имена и версии сетевых пакетов отправляются на osv.dev</translation>
    </message>
    <message>
        <source>SSH notice</source>
        <translation>Уведомление SSH</translation>
    </message>
    <message>
        <source>Tells the people who connect that this computer is monitored and protected in real time. The notice disappears when the service stops, so it stays true.</source>
        <translation>Сообщает подключающимся, что этот компьютер отслеживается и защищается в реальном времени. Уведомление исчезает при остановке службы, поэтому всегда соответствует действительности.</translation>
    </message>
    <message>
        <source>Show the notice</source>
        <translation>Показывать уведомление</translation>
    </message>
    <message>
        <source>Before the login</source>
        <translation>До входа</translation>
    </message>
    <message>
        <source>After the login</source>
        <translation>После входа</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Язык</translation>
    </message>
    <message>
        <source>Like the system</source>
        <translation>Как в системе</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>Светлая</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>Тёмная</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>Тема</translation>
    </message>
    <message>
        <source>Notify me of the events</source>
        <translation>Уведомлять о событиях</translation>
    </message>
    <message>
        <source>Open a window for each new blocked flow</source>
        <translation>Открывать окно для каждого нового заблокированного соединения</translation>
    </message>
    <message>
        <source>Keep running in the tray when the window is closed</source>
        <translation>Оставлять в области уведомлений при закрытии окна</translation>
    </message>
    <message>
        <source>Start the tray icon when I log in</source>
        <translation>Запускать значок в области уведомлений при входе в систему</translation>
    </message>
    <message>
        <source>Without it, nobody asks you about a blocked flow until you open this window. It stays blocked.</source>
        <translation>Если отключено, вопрос о заблокированном соединении не появится, пока вы не откроете это окно. Соединение остаётся заблокированным.</translation>
    </message>
    <message>
        <source>The settings are saved.</source>
        <translation>Настройки сохранены.</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Внешний вид</translation>
    </message>
</context>
<context>
    <name>netguard::Texts</name>
    <message>
        <source>Information</source>
        <translation>Информация</translation>
    </message>
    <message>
        <source>Low</source>
        <translation>Низкий</translation>
    </message>
    <message>
        <source>Medium</source>
        <translation>Средний</translation>
    </message>
    <message>
        <source>High</source>
        <translation>Высокий</translation>
    </message>
    <message>
        <source>Critical</source>
        <translation>Критический</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>неизвестно</translation>
    </message>
    <message>
        <source>low confidence</source>
        <translation>низкая достоверность</translation>
    </message>
    <message>
        <source>medium confidence</source>
        <translation>средняя достоверность</translation>
    </message>
    <message>
        <source>high confidence</source>
        <translation>высокая достоверность</translation>
    </message>
    <message>
        <source>To decide</source>
        <translation>Ожидает решения</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>Белый список</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>Чёрный список</translation>
    </message>
    <message>
        <source>Allow</source>
        <translation>Разрешить</translation>
    </message>
    <message>
        <source>Block silently</source>
        <translation>Блокировать без ответа</translation>
    </message>
    <message>
        <source>Refuse with an answer</source>
        <translation>Отклонить с ответом</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>Входящее</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>Исходящее</translation>
    </message>
    <message>
        <source>Permanent</source>
        <translation>Постоянно</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>До перезапуска службы</translation>
    </message>
    <message>
        <source>Temporary</source>
        <translation>Временно</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Открыт</translation>
    </message>
    <message>
        <source>Closed</source>
        <translation>Закрыт</translation>
    </message>
    <message>
        <source>Filtered</source>
        <translation>Фильтруется</translation>
    </message>
    <message>
        <source>Not measured</source>
        <translation>Не проверен</translation>
    </message>
    <message>
        <source>Protected</source>
        <translation>Защищено</translation>
    </message>
    <message>
        <source>To improve</source>
        <translation>Можно улучшить</translation>
    </message>
    <message>
        <source>Vulnerable</source>
        <translation>Уязвимо</translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation>Неизвестно</translation>
    </message>
    <message>
        <source>Not concerned</source>
        <translation>Неприменимо</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>Любой</translation>
    </message>
    <message>
        <source>Other</source>
        <translation>Другое</translation>
    </message>
    <message>
        <source>IPv4 and IPv6</source>
        <translation>IPv4 и IPv6</translation>
    </message>
    <message>
        <source>Established</source>
        <translation>Установлено</translation>
    </message>
    <message>
        <source>Connecting</source>
        <translation>Устанавливается</translation>
    </message>
    <message>
        <source>Closing</source>
        <translation>Закрывается</translation>
    </message>
    <message>
        <source>Layer 1, physical</source>
        <translation>Уровень 1, физический</translation>
    </message>
    <message>
        <source>Layer 2, data link</source>
        <translation>Уровень 2, канальный</translation>
    </message>
    <message>
        <source>Layer 3, network</source>
        <translation>Уровень 3, сетевой</translation>
    </message>
    <message>
        <source>Layer 4, transport</source>
        <translation>Уровень 4, транспортный</translation>
    </message>
    <message>
        <source>Layer 5, session</source>
        <translation>Уровень 5, сеансовый</translation>
    </message>
    <message>
        <source>Layer 6, presentation</source>
        <translation>Уровень 6, представления</translation>
    </message>
    <message>
        <source>Layer 7, application</source>
        <translation>Уровень 7, прикладной</translation>
    </message>
    <message>
        <source>Decision about a flow</source>
        <translation>Решение по соединению</translation>
    </message>
    <message>
        <source>Activation of the firewall</source>
        <translation>Включение брандмауэра</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>Port knocking</translation>
    </message>
    <message>
        <source>Automatic defense</source>
        <translation>Автоматическая защита</translation>
    </message>
    <message>
        <source>Added by hand</source>
        <translation>Добавлено вручную</translation>
    </message>
    <message>
        <source>Active firewall</source>
        <translation>Брандмауэр включён</translation>
    </message>
    <message>
        <source>Without a firewall, every program that waits for connections can be reached from the network.</source>
        <translation>Без брандмауэра любая программа, ожидающая соединений, доступна из сети.</translation>
    </message>
    <message>
        <source>Sensitive services reachable from the network</source>
        <translation>Потенциально опасные службы, доступные из сети</translation>
    </message>
    <message>
        <source>Databases, shared folders and unencrypted services should only answer to this computer. The page &quot;Ports&quot; lists them.</source>
        <translation>Базы данных, общие папки и незашифрованные службы должны отвечать только этому компьютеру. Их список приведён на странице «Порты».</translation>
    </message>
    <message>
        <source>Known vulnerabilities of the network programs</source>
        <translation>Известные уязвимости сетевых программ</translation>
    </message>
    <message>
        <source>Install the updates of the system. The page &quot;Threats&quot; gives the details.</source>
        <translation>Установите обновления системы. Подробности приведены на странице «Угрозы».</translation>
    </message>
    <message>
        <source>Protection against SYN floods</source>
        <translation>Защита от SYN-флуда</translation>
    </message>
    <message>
        <source>The kernel keeps accepting real connections during a flood of false ones.</source>
        <translation>Ядро продолжает принимать настоящие соединения при потоке ложных.</translation>
    </message>
    <message>
        <source>Redirections of routes refused</source>
        <translation>Перенаправления маршрутов отклоняются</translation>
    </message>
    <message>
        <source>Another computer of the network could otherwise send your traffic through itself.</source>
        <translation>Иначе другой компьютер сети мог бы направить ваш трафик через себя.</translation>
    </message>
    <message>
        <source>Source routing refused</source>
        <translation>Маршрутизация от источника отклоняется</translation>
    </message>
    <message>
        <source>The sender of a packet should never choose its path.</source>
        <translation>Отправитель пакета не должен выбирать его маршрут.</translation>
    </message>
    <message>
        <source>Forged source addresses refused</source>
        <translation>Поддельные адреса источника отклоняются</translation>
    </message>
    <message>
        <source>The kernel verifies that an answer would leave through the interface where the packet arrived.</source>
        <translation>Ядро проверяет, что ответ ушёл бы через тот же интерфейс, на который поступил пакет.</translation>
    </message>
    <message>
        <source>No answer to broadcast pings</source>
        <translation>Нет ответа на широковещательный ping</translation>
    </message>
    <message>
        <source>This computer cannot be used to amplify a Smurf attack.</source>
        <translation>Этот компьютер нельзя использовать для усиления атаки Smurf.</translation>
    </message>
    <message>
        <source>ARP answers limited to each interface</source>
        <translation>Ответы ARP ограничены своим интерфейсом</translation>
    </message>
    <message>
        <source>Prevents another network from learning or taking the addresses of this computer.</source>
        <translation>Не позволяет другой сети узнать или присвоить адреса этого компьютера.</translation>
    </message>
    <message>
        <source>Rare network protocols disabled</source>
        <translation>Редкие сетевые протоколы отключены</translation>
    </message>
    <message>
        <source>DCCP, TIPC, RDS and similar protocols had serious vulnerabilities, and almost nobody uses them.</source>
        <translation>В DCCP, TIPC, RDS и подобных протоколах находили серьёзные уязвимости, и ими почти никто не пользуется.</translation>
    </message>
    <message>
        <source>No routing between networks</source>
        <translation>Нет маршрутизации между сетями</translation>
    </message>
    <message>
        <source>This computer passes traffic from one network to another. This is only useful for a router, a VPN server or containers.</source>
        <translation>Этот компьютер передаёт трафик из одной сети в другую. Это нужно только маршрутизатору, VPN-серверу или контейнерам.</translation>
    </message>
    <message>
        <source>SSH: no direct login as root</source>
        <translation>SSH: прямой вход под root запрещён</translation>
    </message>
    <message>
        <source>An attacker knows this name. Log in with your account, then use sudo.</source>
        <translation>Это имя известно злоумышленникам. Входите под своей учётной записью, затем используйте sudo.</translation>
    </message>
    <message>
        <source>SSH: keys instead of passwords</source>
        <translation>SSH: ключи вместо паролей</translation>
    </message>
    <message>
        <source>A password can be guessed by repeated attempts, a key cannot.</source>
        <translation>Пароль можно подобрать перебором, ключ — нельзя.</translation>
    </message>
    <message>
        <source>USBGuard active</source>
        <translation>USBGuard активен</translation>
    </message>
    <message>
        <source>Without it, any USB device is accepted, including a false keyboard that types commands.</source>
        <translation>Без него принимается любое USB-устройство, в том числе поддельная клавиатура, вводящая команды.</translation>
    </message>
    <message>
        <source>New USB devices wait for an authorization</source>
        <translation>Новые USB-устройства ожидают разрешения</translation>
    </message>
    <message>
        <source>Every controller accepts the new devices at once. USBGuard changes this safely, without blocking your keyboard.</source>
        <translation>Все контроллеры сразу принимают новые устройства. USBGuard меняет это безопасно, не блокируя вашу клавиатуру.</translation>
    </message>
    <message>
        <source>Rare USB drivers disabled</source>
        <translation>Редкие USB-драйверы отключены</translation>
    </message>
    <message>
        <source>A forged device can load these old drivers and attack their errors.</source>
        <translation>Поддельное устройство может загрузить эти старые драйверы и воспользоваться их ошибками.</translation>
    </message>
    <message>
        <source>No program starts from a USB drive</source>
        <translation>Программы не запускаются с USB-накопителей</translation>
    </message>
    <message>
        <source>The drives are mounted without the right to execute files.</source>
        <translation>Накопители монтируются без права на выполнение файлов.</translation>
    </message>
    <message>
        <source>Limited actions for an injected keyboard</source>
        <translation>Ограниченные возможности для поддельной клавиатуры</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel that an attack by USB can use.</source>
        <translation>Ограничивает системные клавиши и сведения о ядре, которыми может воспользоваться атака через USB.</translation>
    </message>
    <message>
        <source>Thunderbolt devices controlled</source>
        <translation>Устройства Thunderbolt под контролем</translation>
    </message>
    <message>
        <source>A Thunderbolt or USB4 device can otherwise read the memory directly.</source>
        <translation>Иначе устройство Thunderbolt или USB4 может напрямую читать память.</translation>
    </message>
    <message>
        <source>Memory protected by an IOMMU</source>
        <translation>Память защищена IOMMU</translation>
    </message>
    <message>
        <source>Enable VT-d or AMD-Vi in the firmware. It limits the memory that a device can read.</source>
        <translation>Включите VT-d или AMD-Vi в прошивке. Это ограничивает память, доступную устройству для чтения.</translation>
    </message>
    <message>
        <source>Kernel locked down</source>
        <translation>Ядро заблокировано от изменений (lockdown)</translation>
    </message>
    <message>
        <source>Even an administrator cannot modify the running kernel. Secure Boot usually enables it.</source>
        <translation>Даже администратор не может изменить работающее ядро. Обычно этот режим включается при Secure Boot.</translation>
    </message>
    <message>
        <source>Secure Boot active</source>
        <translation>Secure Boot включён</translation>
    </message>
    <message>
        <source>The computer refuses to start from a modified system or from an unknown USB drive.</source>
        <translation>Компьютер отказывается загружаться с изменённой системы или неизвестного USB-накопителя.</translation>
    </message>
    <message>
        <source>Safe values for the network stack of the kernel</source>
        <translation>Безопасные значения для сетевого стека ядра</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare protocols</source>
        <translation>Запрещает загрузку редких протоколов</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare USB drivers</source>
        <translation>Запрещает загрузку редких USB-драйверов</translation>
    </message>
    <message>
        <source>Mounts the USB drives without the right to execute</source>
        <translation>Монтирует USB-накопители без права на выполнение</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel</source>
        <translation>Ограничивает системные клавиши и сведения о ядре</translation>
    </message>
    <message>
        <source>Firewall activated, waiting for the confirmation</source>
        <translation>Брандмауэр включён, ожидается подтверждение</translation>
    </message>
    <message>
        <source>Firewall confirmed</source>
        <translation>Включение брандмауэра подтверждено</translation>
    </message>
    <message>
        <source>Firewall undone: nobody confirmed it</source>
        <translation>Включение брандмауэра отменено: никто его не подтвердил</translation>
    </message>
    <message>
        <source>Firewall disabled</source>
        <translation>Брандмауэр отключён</translation>
    </message>
    <message>
        <source>The firewall could not be applied</source>
        <translation>Не удалось применить брандмауэр</translation>
    </message>
    <message>
        <source>Filtering engine changed</source>
        <translation>Механизм фильтрации изменён</translation>
    </message>
    <message>
        <source>Installation of a filtering engine</source>
        <translation>Установка механизма фильтрации</translation>
    </message>
    <message>
        <source>Rule added</source>
        <translation>Правило добавлено</translation>
    </message>
    <message>
        <source>Rule removed</source>
        <translation>Правило удалено</translation>
    </message>
    <message>
        <source>Rule enabled</source>
        <translation>Правило включено</translation>
    </message>
    <message>
        <source>Rule disabled</source>
        <translation>Правило отключено</translation>
    </message>
    <message>
        <source>Settings changed</source>
        <translation>Настройки изменены</translation>
    </message>
    <message>
        <source>The SSH notice could not be installed</source>
        <translation>Не удалось установить уведомление SSH</translation>
    </message>
    <message>
        <source>Vulnerabilities updated</source>
        <translation>База уязвимостей обновлена</translation>
    </message>
    <message>
        <source>The update of the vulnerabilities failed</source>
        <translation>Не удалось обновить базу уязвимостей</translation>
    </message>
    <message>
        <source>Correction applied</source>
        <translation>Исправление применено</translation>
    </message>
    <message>
        <source>Correction undone</source>
        <translation>Исправление отменено</translation>
    </message>
    <message>
        <source>Port knocking sequence saved</source>
        <translation>Последовательность port knocking сохранена</translation>
    </message>
    <message>
        <source>Port knocking sequence removed</source>
        <translation>Последовательность port knocking удалена</translation>
    </message>
    <message>
        <source>Port knocking sequence recognized</source>
        <translation>Последовательность port knocking распознана</translation>
    </message>
    <message>
        <source>Port knocking: the action failed</source>
        <translation>Port knocking: не удалось выполнить действие</translation>
    </message>
    <message>
        <source>Only for this computer</source>
        <translation>Только для этого компьютера</translation>
    </message>
    <message>
        <source>Reachable from the network</source>
        <translation>Доступно из сети</translation>
    </message>
    <message>
        <source>Remote access: use keys rather than passwords</source>
        <translation>Удалённый доступ: используйте ключи, а не пароли</translation>
    </message>
    <message>
        <source>Unencrypted: passwords can be read on the network</source>
        <translation>Без шифрования: пароли можно прочитать в сети</translation>
    </message>
    <message>
        <source>Internal service: it should only answer to this computer</source>
        <translation>Внутренняя служба: должна отвечать только этому компьютеру</translation>
    </message>
    <message>
        <source>Useful on the local network, dangerous on the Internet</source>
        <translation>Полезно в локальной сети, опасно в Интернете</translation>
    </message>
    <message>
        <source>This computer already attacked yours during the last 7 days</source>
        <translation>Этот компьютер уже атаковал ваш за последние 7 дней</translation>
    </message>
    <message>
        <source>The program is in a temporary directory, as malware often is</source>
        <translation>Программа находится во временном каталоге, что характерно для вредоносных программ</translation>
    </message>
    <message>
        <source>The file of the program was deleted while it runs (this also happens after an update)</source>
        <translation>Файл программы удалён во время её работы (это бывает и после обновления)</translation>
    </message>
    <message>
        <source>This port is often used by remote control tools</source>
        <translation>Этот порт часто используют средства удалённого управления</translation>
    </message>
    <message>
        <source>This protocol should never leave the local network</source>
        <translation>Этот протокол не должен выходить за пределы локальной сети</translation>
    </message>
    <message>
        <source>Attackers often look for this service</source>
        <translation>Злоумышленники часто ищут эту службу</translation>
    </message>
    <message>
        <source>The remote computer is on the Internet</source>
        <translation>Удалённый компьютер находится в Интернете</translation>
    </message>
    <message>
        <source>Announcement to the whole network, usually harmless</source>
        <translation>Объявление для всей сети, обычно безвредное</translation>
    </message>
    <message>
        <source>nftables</source>
        <translation>nftables</translation>
    </message>
    <message>
        <source>Current engine of Linux. Every rule changes in one operation. All functions are available.</source>
        <translation>Современный механизм Linux. Все правила меняются за одну операцию. Доступны все функции.</translation>
    </message>
    <message>
        <source>iptables</source>
        <translation>iptables</translation>
    </message>
    <message>
        <source>Older engine, for systems and tools that still use it.</source>
        <translation>Более старый механизм для систем и инструментов, которые его ещё используют.</translation>
    </message>
    <message>
        <source>UFW</source>
        <translation>UFW</translation>
    </message>
    <message>
        <source>Usual firewall of Ubuntu and Linux Mint. Your existing UFW rules are kept. No audit mode.</source>
        <translation>Стандартный брандмауэр Ubuntu и Linux Mint. Существующие правила UFW сохраняются. Режима аудита нет.</translation>
    </message>
    <message>
        <source>firewalld</source>
        <translation>firewalld</translation>
    </message>
    <message>
        <source>Usual firewall of Fedora and Red Hat. Your zones are kept. No rule by interface or by account.</source>
        <translation>Стандартный брандмауэр Fedora и Red Hat. Ваши зоны сохраняются. Правил по интерфейсу или учётной записи нет.</translation>
    </message>
    <message>
        <source>eBPF</source>
        <translation>eBPF</translation>
    </message>
    <message>
        <source>Program inside the kernel, before the other engines. At most 64 rules in each direction. Containers are filtered too.</source>
        <translation>Программа внутри ядра, работающая до других механизмов. Не более 64 правил в каждом направлении. Контейнеры тоже фильтруются.</translation>
    </message>
    <message>
        <source>Administrator rights are required.</source>
        <translation>Требуются права администратора.</translation>
    </message>
    <message>
        <source>The NetworkGuard Manager service does not answer.</source>
        <translation>Служба NetworkGuard Manager не отвечает.</translation>
    </message>
    <message>
        <source>This flow is not in the list anymore.</source>
        <translation>Этого соединения больше нет в списке.</translation>
    </message>
    <message>
        <source>Keep at least the address or the port: this rule would accept everything.</source>
        <translation>Оставьте хотя бы адрес или порт: иначе правило разрешит всё.</translation>
    </message>
    <message>
        <source>This rule does not exist anymore.</source>
        <translation>Этого правила больше нет.</translation>
    </message>
    <message>
        <source>This sequence does not exist anymore.</source>
        <translation>Этой последовательности больше нет.</translation>
    </message>
    <message>
        <source>The firewall is already active.</source>
        <translation>Брандмауэр уже включён.</translation>
    </message>
    <message>
        <source>Nothing waits for a confirmation. The firewall may have been undone already.</source>
        <translation>Нечего подтверждать. Возможно, включение брандмауэра уже отменено.</translation>
    </message>
    <message>
        <source>The filtering engine is not installed.</source>
        <translation>Механизм фильтрации не установлен.</translation>
    </message>
    <message>
        <source>This engine has no audit mode. Choose nftables to use it.</source>
        <translation>У этого механизма нет режима аудита. Чтобы использовать этот режим, выберите nftables.</translation>
    </message>
    <message>
        <source>Another change of the firewall is not finished.</source>
        <translation>Другое изменение брандмауэра ещё не завершено.</translation>
    </message>
    <message>
        <source>The engine is still missing after its installation.</source>
        <translation>После установки механизм по-прежнему отсутствует.</translation>
    </message>
    <message>
        <source>nftables refused the rules. The previous ones are still active.</source>
        <translation>nftables отклонил правила. Продолжают действовать прежние.</translation>
    </message>
    <message>
        <source>iptables refused the rules. The previous ones are still active.</source>
        <translation>iptables отклонил правила. Продолжают действовать прежние.</translation>
    </message>
    <message>
        <source>UFW has no audit mode. Choose nftables to use it.</source>
        <translation>В UFW нет режима аудита. Чтобы использовать этот режим, выберите nftables.</translation>
    </message>
    <message>
        <source>The simulated external computer could not be created.</source>
        <translation>Не удалось создать имитацию внешнего компьютера.</translation>
    </message>
    <message>
        <source>A measure is already running.</source>
        <translation>Проверка уже выполняется.</translation>
    </message>
    <message>
        <source>The update is already running.</source>
        <translation>Обновление уже выполняется.</translation>
    </message>
    <message>
        <source>The OpenSSH server is not installed on this computer.</source>
        <translation>Сервер OpenSSH не установлен на этом компьютере.</translation>
    </message>
    <message>
        <source>sshd refused its new configuration, which was removed.</source>
        <translation>sshd отклонил новую конфигурацию, и она была удалена.</translation>
    </message>
    <message>
        <source>The program needs an absolute path.</source>
        <translation>Для программы нужен абсолютный путь.</translation>
    </message>
    <message>
        <source>Only root must be able to modify the program and its directories.</source>
        <translation>Изменять программу и её каталоги должен иметь право только root.</translation>
    </message>
    <message>
        <source>The sequence needs a name of at most 60 characters.</source>
        <translation>Последовательности нужно имя длиной не более 60 символов.</translation>
    </message>
    <message>
        <source>A signed packet uses exactly one UDP port.</source>
        <translation>Подписанный пакет использует ровно один порт UDP.</translation>
    </message>
    <message>
        <source>A sequence needs between 3 and 10 steps.</source>
        <translation>Последовательность должна содержать от 3 до 10 шагов.</translation>
    </message>
    <message>
        <source>The ports must not be in ascending or descending order: a port scan would open the access.</source>
        <translation>Порты не должны идти по возрастанию или убыванию: иначе доступ откроется при сканировании портов.</translation>
    </message>
    <message>
        <source>A duration or a port is out of range.</source>
        <translation>Длительность или порт вне допустимого диапазона.</translation>
    </message>
    <message>
        <source>Choose a port to open, a program to start, or both.</source>
        <translation>Выберите открываемый порт, запускаемую программу или и то и другое.</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>Не удалось запустить службу.</translation>
    </message>
    <message>
        <source>Another user runs this service.</source>
        <translation>Эту службу запускает другой пользователь.</translation>
    </message>
    <message>
        <source>The arguments must be a JSON object.</source>
        <translation>Аргументы должны быть объектом JSON.</translation>
    </message>
    <message>
        <source>The caller cannot be identified.</source>
        <translation>Не удалось определить вызывающую сторону.</translation>
    </message>
    <message>
        <source>The database could not be modified.</source>
        <translation>Не удалось изменить базу данных.</translation>
    </message>
    <message>
        <source>The database is not usable.</source>
        <translation>База данных непригодна для использования.</translation>
    </message>
    <message>
        <source>The eBPF engine can block a flow, but not send a refusal.</source>
        <translation>Механизм eBPF может заблокировать соединение, но не может отправить отказ.</translation>
    </message>
    <message>
        <source>The eBPF engine was not built. Install clang and libbpf, then install the program again.</source>
        <translation>Механизм eBPF не был собран. Установите clang и libbpf, затем переустановите программу.</translation>
    </message>
    <message>
        <source>The measure of the ports is incomplete.</source>
        <translation>Проверка портов выполнена не полностью.</translation>
    </message>
    <message>
        <source>The measure of the ports is not available.</source>
        <translation>Проверка портов недоступна.</translation>
    </message>
    <message>
        <source>The rules of iptables could not be removed.</source>
        <translation>Не удалось удалить правила iptables.</translation>
    </message>
    <message>
        <source>This engine cannot be installed automatically.</source>
        <translation>Этот механизм нельзя установить автоматически.</translation>
    </message>
    <message>
        <source>Unknown correction.</source>
        <translation>Неизвестное исправление.</translation>
    </message>
    <message>
        <source>Unknown filtering engine.</source>
        <translation>Неизвестный механизм фильтрации.</translation>
    </message>
</context>
<context>
    <name>netguard::ThreatsPage</name>
    <message>
        <source>Threats</source>
        <translation>Угрозы</translation>
    </message>
    <message>
        <source>Attacks seen on the network, and known vulnerabilities of the programs that use it. The content of encrypted connections cannot be examined.</source>
        <translation>Атаки, замеченные в сети, и известные уязвимости программ, которые её используют. Содержимое зашифрованных соединений проанализировать нельзя.</translation>
    </message>
    <message>
        <source>Attacks</source>
        <translation>Атаки</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>Уязвимости</translation>
    </message>
    <message>
        <source>Severity</source>
        <translation>Уровень</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>Атака</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>Источник</translation>
    </message>
    <message>
        <source>Target</source>
        <translation>Цель</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>Число</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>Последний раз</translation>
    </message>
    <message>
        <source>CVE</source>
        <translation>CVE</translation>
    </message>
    <message>
        <source>No attack detected.</source>
        <translation>Атак не обнаружено.</translation>
    </message>
    <message>
        <source>Select an attack to read its details.</source>
        <translation>Выберите атаку, чтобы прочитать подробности.</translation>
    </message>
    <message>
        <source>Block this source for 24 hours</source>
        <translation>Заблокировать этот источник на 24 часа</translation>
    </message>
    <message>
        <source>Search a CVE or a package</source>
        <translation>Поиск CVE или пакета</translation>
    </message>
    <message>
        <source>Update now</source>
        <translation>Обновить сейчас</translation>
    </message>
    <message>
        <source>Identifier</source>
        <translation>Идентификатор</translation>
    </message>
    <message>
        <source>Package</source>
        <translation>Пакет</translation>
    </message>
    <message>
        <source>Attackers use it</source>
        <translation>Используется в атаках</translation>
    </message>
    <message>
        <source>Listens on a port</source>
        <translation>Прослушивает порт</translation>
    </message>
    <message>
        <source>Correction</source>
        <translation>Исправление</translation>
    </message>
    <message>
        <source>Probability</source>
        <translation>Вероятность</translation>
    </message>
    <message>
        <source>Summary</source>
        <translation>Описание</translation>
    </message>
    <message>
        <source>No known vulnerability, or no update yet.</source>
        <translation>Нет известных уязвимостей, или обновление ещё не выполнялось.</translation>
    </message>
    <message>
        <source>Updating…</source>
        <translation>Обновление…</translation>
    </message>
    <message>
        <source>The last update failed: %1</source>
        <translation>Последнее обновление не удалось: %1</translation>
    </message>
    <message>
        <source>Last update: %1</source>
        <translation>Последнее обновление: %1</translation>
    </message>
    <message>
        <source>Observed: %1</source>
        <translation>Наблюдалось: %1</translation>
    </message>
    <message>
        <source>Vulnerabilities: %1</source>
        <translation>Уязвимости: %1</translation>
    </message>
    <message>
        <source>attackers use them today</source>
        <translation>сейчас используются злоумышленниками</translation>
    </message>
    <message>
        <source>The source completed a connection, so its address is real.</source>
        <translation>Источник установил полное соединение, поэтому его адрес настоящий.</translation>
    </message>
    <message>
        <source>The address of the source can be forged. Blocking it can block somebody else.</source>
        <translation>Адрес источника может быть поддельным. Блокировка может затронуть кого-то другого.</translation>
    </message>
    <message>
        <source>The source was blocked automatically.</source>
        <translation>Источник заблокирован автоматически.</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>Да</translation>
    </message>
    <message>
        <source>No</source>
        <translation>Нет</translation>
    </message>
    <message>
        <source>None yet</source>
        <translation>Пока нет</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>Версия %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficChart</name>
    <message>
        <source>Network traffic of the last two minutes</source>
        <translation>Сетевой трафик за последние две минуты</translation>
    </message>
    <message>
        <source>Received: %1, sent: %2</source>
        <translation>Получено: %1, отправлено: %2</translation>
    </message>
    <message>
        <source>Received: %1</source>
        <translation>Получено: %1</translation>
    </message>
    <message>
        <source>Sent: %1</source>
        <translation>Отправлено: %1</translation>
    </message>
    <message>
        <source>%1 s ago</source>
        <translation>%1 с назад</translation>
    </message>
    <message>
        <source>maximum %1</source>
        <translation>максимум %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficPage</name>
    <message>
        <source>Traffic</source>
        <translation>Трафик</translation>
    </message>
    <message>
        <source>What enters and leaves this computer, accepted or refused.</source>
        <translation>Что поступает на этот компьютер и что уходит с него, разрешённое или отклонённое.</translation>
    </message>
    <message>
        <source>Search an address, a port or a program</source>
        <translation>Поиск адреса, порта или программы</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>Заблокированные соединения</translation>
    </message>
    <message>
        <source>Connections in progress</source>
        <translation>Текущие соединения</translation>
    </message>
    <message>
        <source>Access log</source>
        <translation>Журнал доступа</translation>
    </message>
    <message>
        <source>Decide or examine…</source>
        <translation>Решить или изучить…</translation>
    </message>
    <message>
        <source>Clear the list</source>
        <translation>Очистить список</translation>
    </message>
    <message>
        <source>The rules that you created are kept</source>
        <translation>Созданные вами правила сохраняются</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>Направление</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Протокол</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>Удалённый компьютер</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>Служба</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Программа</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>Учётная запись</translation>
    </message>
    <message>
        <source>Local address</source>
        <translation>Локальный адрес</translation>
    </message>
    <message>
        <source>State</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <source>No connection.</source>
        <translation>Нет соединений.</translation>
    </message>
    <message>
        <source>Both directions</source>
        <translation>Оба направления</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>Входящее</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>Исходящее</translation>
    </message>
    <message>
        <source>Accepted and blocked</source>
        <translation>Разрешённые и заблокированные</translation>
    </message>
    <message>
        <source>Accepted</source>
        <translation>Разрешено</translation>
    </message>
    <message>
        <source>Blocked</source>
        <translation>Заблокировано</translation>
    </message>
    <message>
        <source>Export…</source>
        <translation>Экспорт…</translation>
    </message>
    <message>
        <source>Save the displayed lines in a text file</source>
        <translation>Сохранить показанные строки в текстовый файл</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>Время</translation>
    </message>
    <message>
        <source>Result</source>
        <translation>Результат</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>Источник</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>Назначение</translation>
    </message>
    <message>
        <source>No access recorded yet.</source>
        <translation>Обращений пока не записано.</translation>
    </message>
    <message>
        <source>Older accesses</source>
        <translation>Более ранние обращения</translation>
    </message>
    <message>
        <source>Export the access log</source>
        <translation>Экспорт журнала доступа</translation>
    </message>
    <message>
        <source>The file could not be written.</source>
        <translation>Не удалось записать файл.</translation>
    </message>
</context>
<context>
    <name>netguard::TrayController</name>
    <message>
        <source>Open NetworkGuard Manager</source>
        <translation>Открыть NetworkGuard Manager</translation>
    </message>
    <message>
        <source>Traffic and access log</source>
        <translation>Трафик и журнал доступа</translation>
    </message>
    <message>
        <source>Whitelist and blacklist</source>
        <translation>Белый и чёрный списки</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>Угрозы</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Настройки</translation>
    </message>
    <message>
        <source>About</source>
        <translation>О программе</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Выйти</translation>
    </message>
    <message>
        <source>Disable the firewall…</source>
        <translation>Отключить брандмауэр…</translation>
    </message>
    <message>
        <source>Activate the firewall…</source>
        <translation>Включить брандмауэр…</translation>
    </message>
    <message>
        <source>Attack detected: %1</source>
        <translation>Обнаружена атака: %1</translation>
    </message>
    <message>
        <source>Source: %1</source>
        <translation>Источник: %1</translation>
    </message>
    <message>
        <source>Incoming flow blocked</source>
        <translation>Входящее соединение заблокировано</translation>
    </message>
    <message>
        <source>Outgoing flow blocked</source>
        <translation>Исходящее соединение заблокировано</translation>
    </message>
</context>
</TS>
