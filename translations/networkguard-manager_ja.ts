<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja" sourcelanguage="en">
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
        <translation>今日</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>昨日</translation>
    </message>
    <message>
        <source>never</source>
        <translation>なし</translation>
    </message>
</context>
<context>
    <name>netguard::AboutDialog</name>
    <message>
        <source>About NetworkGuard Manager</source>
        <translation>NetworkGuard Manager について</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>バージョン %1</translation>
    </message>
    <message>
        <source>Filters and observes the incoming and outgoing traffic of a Linux computer, detects attacks and hardens the system.</source>
        <translation>Linux コンピューターの受信・送信トラフィックをフィルタリングして監視し、攻撃を検出してシステムを堅牢化します。</translation>
    </message>
    <message>
        <source>This program uses nftables, iptables, UFW, firewalld and eBPF. It is not affiliated with these projects.</source>
        <translation>このプログラムは nftables、iptables、UFW、firewalld、eBPF を使用しますが、これらのプロジェクトとは提携関係にありません。</translation>
    </message>
    <message>
        <source>MIT license</source>
        <translation>MIT ライセンス</translation>
    </message>
</context>
<context>
    <name>netguard::Catalog</name>
    <message>
        <source>Malformed packet</source>
        <translation>不正な形式のパケット</translation>
    </message>
    <message>
        <source>The lengths or the options of a header are inconsistent. Such packets look for errors in network stacks.</source>
        <translation>ヘッダーの長さまたはオプションに矛盾があります。このようなパケットはネットワークスタックの不具合を探すためのものです。</translation>
    </message>
    <message>
        <source>LAND attack</source>
        <translation>LAND 攻撃</translation>
    </message>
    <message>
        <source>The source and the destination are identical, which made old systems answer to themselves.</source>
        <translation>送信元と宛先が同一で、古いシステムでは自分自身に応答し続ける原因となりました。</translation>
    </message>
    <message>
        <source>Impossible source address</source>
        <translation>あり得ない送信元アドレス</translation>
    </message>
    <message>
        <source>The source is a loopback or multicast address: the packet was forged.</source>
        <translation>送信元がループバックまたはマルチキャストアドレスです。このパケットは偽装されています。</translation>
    </message>
    <message>
        <source>Source routing</source>
        <translation>ソースルーティング</translation>
    </message>
    <message>
        <source>The sender chooses the path of the packet to go around a firewall.</source>
        <translation>送信者がパケットの経路を選択し、ファイアウォールを迂回しようとします。</translation>
    </message>
    <message>
        <source>Oversized fragments</source>
        <translation>サイズ超過のフラグメント</translation>
    </message>
    <message>
        <source>The fragments exceed 65535 bytes once joined.</source>
        <translation>再構成後のフラグメントが 65535 バイトを超えます。</translation>
    </message>
    <message>
        <source>Tiny fragment</source>
        <translation>極小フラグメント</translation>
    </message>
    <message>
        <source>The TCP header is cut to hide the ports from a simple filter.</source>
        <translation>TCP ヘッダーを分割し、単純なフィルターからポートを隠します。</translation>
    </message>
    <message>
        <source>Teardrop attack</source>
        <translation>Teardrop 攻撃</translation>
    </message>
    <message>
        <source>The fragments overlap, which corrupted the memory of old systems.</source>
        <translation>フラグメントが重なり合い、古いシステムではメモリ破壊を引き起こしました。</translation>
    </message>
    <message>
        <source>IPv6 routing header type 0</source>
        <translation>IPv6 ルーティングヘッダー タイプ 0</translation>
    </message>
    <message>
        <source>This obsolete header multiplies the traffic between two routers.</source>
        <translation>この廃止されたヘッダーは、2 台のルーター間のトラフィックを増幅させます。</translation>
    </message>
    <message>
        <source>Ping of death</source>
        <translation>Ping of Death</translation>
    </message>
    <message>
        <source>A ping larger than 65535 bytes once joined.</source>
        <translation>再構成後に 65535 バイトを超える ping です。</translation>
    </message>
    <message>
        <source>Smurf attack</source>
        <translation>Smurf 攻撃</translation>
    </message>
    <message>
        <source>A ping is sent to a whole network with the address of the victim as source.</source>
        <translation>被害者のアドレスを送信元として、ネットワーク全体に ping を送信します。</translation>
    </message>
    <message>
        <source>ICMP redirect</source>
        <translation>ICMP リダイレクト</translation>
    </message>
    <message>
        <source>A computer asks to send the traffic through another router.</source>
        <translation>あるコンピューターが、別のルーター経由でトラフィックを送るよう要求しています。</translation>
    </message>
    <message>
        <source>ICMP flood</source>
        <translation>ICMP フラッド</translation>
    </message>
    <message>
        <source>A large quantity of pings saturates the computer or its connection.</source>
        <translation>大量の ping により、コンピューターまたはその回線が飽和します。</translation>
    </message>
    <message>
        <source>Bad Neighbor</source>
        <translation>Bad Neighbor</translation>
    </message>
    <message>
        <source>A router advertisement with a malformed list of DNS servers, aimed at Windows.</source>
        <translation>不正な形式の DNS サーバー一覧を含むルーター広告で、Windows を標的とします。</translation>
    </message>
    <message>
        <source>Unexpected IPv6 router</source>
        <translation>想定外の IPv6 ルーター</translation>
    </message>
    <message>
        <source>A second computer announces itself as the router of the network.</source>
        <translation>別のコンピューターが、ネットワークのルーターであると広告しています。</translation>
    </message>
    <message>
        <source>Router advertisement flood</source>
        <translation>ルーター広告フラッド</translation>
    </message>
    <message>
        <source>Thousands of router advertisements exhaust the systems of the network.</source>
        <translation>何千ものルーター広告が、ネットワーク上のシステムのリソースを枯渇させます。</translation>
    </message>
    <message>
        <source>IPv6 neighbor spoofing</source>
        <translation>IPv6 近隣スプーフィング</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv6 address.</source>
        <translation>2 台のコンピューターが同じ IPv6 アドレスを主張しています。</translation>
    </message>
    <message>
        <source>ARP spoofing</source>
        <translation>ARP スプーフィング</translation>
    </message>
    <message>
        <source>Two computers claim the same IPv4 address. One of them may be reading the traffic.</source>
        <translation>2 台のコンピューターが同じ IPv4 アドレスを主張しています。一方がトラフィックを盗聴している可能性があります。</translation>
    </message>
    <message>
        <source>ARP flood</source>
        <translation>ARP フラッド</translation>
    </message>
    <message>
        <source>A large quantity of ARP messages, to fill the tables of the network.</source>
        <translation>大量の ARP メッセージで、ネットワーク機器のテーブルをあふれさせます。</translation>
    </message>
    <message>
        <source>Unexpected DHCP server</source>
        <translation>想定外の DHCP サーバー</translation>
    </message>
    <message>
        <source>A second DHCP server answers on the network. It can redirect the traffic.</source>
        <translation>ネットワーク上で別の DHCP サーバーが応答しています。トラフィックを別の宛先に誘導できます。</translation>
    </message>
    <message>
        <source>SYN flood</source>
        <translation>SYN フラッド</translation>
    </message>
    <message>
        <source>Many connections are opened and never completed, to exhaust the server.</source>
        <translation>多数の接続を開始したまま完了させず、サーバーのリソースを枯渇させます。</translation>
    </message>
    <message>
        <source>Impossible TCP flags</source>
        <translation>あり得ない TCP フラグ</translation>
    </message>
    <message>
        <source>The packet opens and closes a connection at the same time.</source>
        <translation>パケットが接続の開始と終了を同時に要求しています。</translation>
    </message>
    <message>
        <source>WinNuke</source>
        <translation>WinNuke</translation>
    </message>
    <message>
        <source>Urgent data sent to NetBIOS, which stopped old Windows systems.</source>
        <translation>NetBIOS に送られる緊急データで、古い Windows システムを停止させました。</translation>
    </message>
    <message>
        <source>SACK Panic</source>
        <translation>SACK Panic</translation>
    </message>
    <message>
        <source>A very small segment size with selective acknowledgments, which can stop Linux.</source>
        <translation>極端に小さいセグメントサイズと選択的確認応答の組み合わせで、Linux を停止させるおそれがあります。</translation>
    </message>
    <message>
        <source>UDP flood</source>
        <translation>UDP フラッド</translation>
    </message>
    <message>
        <source>A large quantity of unexpected datagrams saturates the computer.</source>
        <translation>想定外の大量のデータグラムにより、コンピューターが飽和します。</translation>
    </message>
    <message>
        <source>Fraggle or echo loop</source>
        <translation>Fraggle または echo ループ</translation>
    </message>
    <message>
        <source>The obsolete services echo and chargen answer to each other without end.</source>
        <translation>廃れたサービスである echo と chargen が、互いに際限なく応答し続けます。</translation>
    </message>
    <message>
        <source>Reflected flood</source>
        <translation>リフレクションフラッド</translation>
    </message>
    <message>
        <source>Servers send large answers to questions that this computer did not ask.</source>
        <translation>このコンピューターが送っていない問い合わせに対して、サーバーから大きな応答が送られてきます。</translation>
    </message>
    <message>
        <source>TCP port scan</source>
        <translation>TCP ポートスキャン</translation>
    </message>
    <message>
        <source>One computer tries many ports to find a service to attack.</source>
        <translation>1 台のコンピューターが多数のポートを試し、攻撃できるサービスを探しています。</translation>
    </message>
    <message>
        <source>NULL scan</source>
        <translation>NULL スキャン</translation>
    </message>
    <message>
        <source>Packets without any flag, to recognize the open ports discreetly.</source>
        <translation>フラグを一切持たないパケットで、開放ポートをひそかに特定します。</translation>
    </message>
    <message>
        <source>FIN scan</source>
        <translation>FIN スキャン</translation>
    </message>
    <message>
        <source>Packets that close a connection that does not exist, to recognize the open ports.</source>
        <translation>存在しない接続を終了するパケットで、開放ポートを特定します。</translation>
    </message>
    <message>
        <source>XMAS scan</source>
        <translation>XMAS スキャン</translation>
    </message>
    <message>
        <source>Packets with an impossible combination of flags, to recognize the open ports.</source>
        <translation>あり得ないフラグの組み合わせを持つパケットで、開放ポートを特定します。</translation>
    </message>
    <message>
        <source>UDP port scan</source>
        <translation>UDP ポートスキャン</translation>
    </message>
    <message>
        <source>One computer tries many UDP ports to find a service to attack.</source>
        <translation>1 台のコンピューターが多数の UDP ポートを試し、攻撃できるサービスを探しています。</translation>
    </message>
    <message>
        <source>Scan started by this computer</source>
        <translation>このコンピューターからのスキャン</translation>
    </message>
    <message>
        <source>This computer contacts many others on a port that worms use. It may be infected.</source>
        <translation>このコンピューターが、ワームの使用するポートで多数のコンピューターに接続しています。感染している可能性があります。</translation>
    </message>
    <message>
        <source>Repeated SSH logins</source>
        <translation>SSH ログインの繰り返し</translation>
    </message>
    <message>
        <source>One computer connects again and again, as when it tries passwords.</source>
        <translation>1 台のコンピューターが、パスワードを試すときのように何度も接続しています。</translation>
    </message>
    <message>
        <source>Repeated FTP logins</source>
        <translation>FTP ログインの繰り返し</translation>
    </message>
    <message>
        <source>Repeated Telnet logins</source>
        <translation>Telnet ログインの繰り返し</translation>
    </message>
    <message>
        <source>Repeated RDP logins</source>
        <translation>RDP ログインの繰り返し</translation>
    </message>
    <message>
        <source>Repeated VNC logins</source>
        <translation>VNC ログインの繰り返し</translation>
    </message>
    <message>
        <source>NTP monlist amplification</source>
        <translation>NTP monlist 増幅</translation>
    </message>
    <message>
        <source>A small request that makes an old NTP server send a large answer to a victim.</source>
        <translation>小さなリクエストで、古い NTP サーバーから被害者に大きな応答を送らせます。</translation>
    </message>
    <message>
        <source>memcached amplification</source>
        <translation>memcached 増幅</translation>
    </message>
    <message>
        <source>A request to memcached over UDP, which can multiply a traffic by 50000.</source>
        <translation>UDP 経由の memcached へのリクエストで、トラフィックを 50000 倍に増幅できます。</translation>
    </message>
    <message>
        <source>DNS amplification</source>
        <translation>DNS 増幅</translation>
    </message>
    <message>
        <source>A request of type ANY, used to send a large answer to a victim.</source>
        <translation>ANY タイプの問い合わせで、被害者に大きな応答を送りつけるために使われます。</translation>
    </message>
    <message>
        <source>DNS tunnel</source>
        <translation>DNS トンネル</translation>
    </message>
    <message>
        <source>This computer sends many very long names to one domain. Data may be leaving hidden in DNS.</source>
        <translation>このコンピューターが 1 つのドメインに非常に長い名前を多数送信しています。データが DNS に隠されて流出している可能性があります。</translation>
    </message>
    <message>
        <source>Heartbleed</source>
        <translation>Heartbleed</translation>
    </message>
    <message>
        <source>A TLS message asks for more bytes than it sent, to read the memory of the server.</source>
        <translation>TLS メッセージが、送信したバイト数より多くのバイトを要求し、サーバーのメモリを読み取ろうとします。</translation>
    </message>
    <message>
        <source>Log4Shell</source>
        <translation>Log4Shell</translation>
    </message>
    <message>
        <source>A text that makes Log4j load a program from the attacker.</source>
        <translation>Log4j に攻撃者のプログラムを読み込ませる文字列です。</translation>
    </message>
    <message>
        <source>Shellshock</source>
        <translation>Shellshock</translation>
    </message>
    <message>
        <source>A function definition in a header, which old versions of Bash execute.</source>
        <translation>ヘッダーに含まれる関数定義で、古いバージョンの Bash が実行してしまいます。</translation>
    </message>
    <message>
        <source>Spring4Shell</source>
        <translation>Spring4Shell</translation>
    </message>
    <message>
        <source>A parameter that changes the class loader of Spring.</source>
        <translation>Spring のクラスローダーを変更するパラメーターです。</translation>
    </message>
    <message>
        <source>Spring Cloud Function</source>
        <translation>Spring Cloud Function</translation>
    </message>
    <message>
        <source>A routing expression that Spring executes.</source>
        <translation>Spring が実行してしまうルーティング式です。</translation>
    </message>
    <message>
        <source>Apache Struts</source>
        <translation>Apache Struts</translation>
    </message>
    <message>
        <source>An OGNL expression in a header or in an address.</source>
        <translation>ヘッダーまたは URL に含まれる OGNL 式です。</translation>
    </message>
    <message>
        <source>Apache path traversal</source>
        <translation>Apache パストラバーサル</translation>
    </message>
    <message>
        <source>An encoded path that leaves the directory of the site.</source>
        <translation>エンコードされたパスで、サイトのディレクトリの外に出ます。</translation>
    </message>
    <message>
        <source>PHP-CGI argument injection</source>
        <translation>PHP-CGI 引数インジェクション</translation>
    </message>
    <message>
        <source>Options given to PHP through the address.</source>
        <translation>URL を通じて PHP に渡されるオプションです。</translation>
    </message>
    <message>
        <source>PHPUnit</source>
        <translation>PHPUnit</translation>
    </message>
    <message>
        <source>A development tool left on a server, which executes the code that it receives.</source>
        <translation>サーバーに残された開発ツールで、受け取ったコードを実行してしまいます。</translation>
    </message>
    <message>
        <source>Atlassian Confluence</source>
        <translation>Atlassian Confluence</translation>
    </message>
    <message>
        <source>An OGNL expression, or the creation of an administrator.</source>
        <translation>OGNL 式、または管理者の作成です。</translation>
    </message>
    <message>
        <source>Citrix ADC</source>
        <translation>Citrix ADC</translation>
    </message>
    <message>
        <source>A path traversal on a gateway.</source>
        <translation>ゲートウェイに対するパストラバーサルです。</translation>
    </message>
    <message>
        <source>F5 BIG-IP</source>
        <translation>F5 BIG-IP</translation>
    </message>
    <message>
        <source>Access to the administration without a password.</source>
        <translation>パスワードなしで管理機能にアクセスします。</translation>
    </message>
    <message>
        <source>Fortinet VPN file reading</source>
        <translation>Fortinet VPN のファイル読み取り</translation>
    </message>
    <message>
        <source>Reads the sessions of a VPN gateway.</source>
        <translation>VPN ゲートウェイのセッション情報を読み取ります。</translation>
    </message>
    <message>
        <source>Pulse Secure file reading</source>
        <translation>Pulse Secure のファイル読み取り</translation>
    </message>
    <message>
        <source>Reads any file of a VPN gateway.</source>
        <translation>VPN ゲートウェイの任意のファイルを読み取ります。</translation>
    </message>
    <message>
        <source>ProxyShell</source>
        <translation>ProxyShell</translation>
    </message>
    <message>
        <source>Access to the internal services of Microsoft Exchange.</source>
        <translation>Microsoft Exchange の内部サービスにアクセスします。</translation>
    </message>
    <message>
        <source>VMware vCenter upload</source>
        <translation>VMware vCenter へのアップロード</translation>
    </message>
    <message>
        <source>Sends a program to the server.</source>
        <translation>サーバーにプログラムを送り込みます。</translation>
    </message>
    <message>
        <source>Oracle WebLogic</source>
        <translation>Oracle WebLogic</translation>
    </message>
    <message>
        <source>Reaches the administration console without a password.</source>
        <translation>パスワードなしで管理コンソールに到達します。</translation>
    </message>
    <message>
        <source>Drupalgeddon 2</source>
        <translation>Drupalgeddon 2</translation>
    </message>
    <message>
        <source>A form field that Drupal executes.</source>
        <translation>Drupal が実行してしまうフォームフィールドです。</translation>
    </message>
    <message>
        <source>ThinkPHP</source>
        <translation>ThinkPHP</translation>
    </message>
    <message>
        <source>Calls a function of PHP through the address.</source>
        <translation>URL を通じて PHP の関数を呼び出します。</translation>
    </message>
    <message>
        <source>GPON router</source>
        <translation>GPON ルーター</translation>
    </message>
    <message>
        <source>Commands sent to a home router.</source>
        <translation>家庭用ルーターに送られるコマンドです。</translation>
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
        <translation>UPnP 経由でルーターに送られるコマンドです。</translation>
    </message>
    <message>
        <source>Huawei HG532</source>
        <translation>Huawei HG532</translation>
    </message>
    <message>
        <source>Commands sent to a router through its update service.</source>
        <translation>更新サービス経由でルーターに送られるコマンドです。</translation>
    </message>
    <message>
        <source>Elasticsearch script</source>
        <translation>Elasticsearch スクリプト</translation>
    </message>
    <message>
        <source>A script that leaves its sandbox.</source>
        <translation>サンドボックスから脱出するスクリプトです。</translation>
    </message>
    <message>
        <source>Jenkins file reading</source>
        <translation>Jenkins のファイル読み取り</translation>
    </message>
    <message>
        <source>Reads the files of the server through the command line interface.</source>
        <translation>コマンドラインインターフェースを通じてサーバーのファイルを読み取ります。</translation>
    </message>
    <message>
        <source>TeamCity authentication bypass</source>
        <translation>TeamCity 認証バイパス</translation>
    </message>
    <message>
        <source>Creates an administrator without a password.</source>
        <translation>パスワードなしで管理者を作成します。</translation>
    </message>
    <message>
        <source>ScreenConnect setup</source>
        <translation>ScreenConnect セットアップ</translation>
    </message>
    <message>
        <source>Starts the first configuration again to create an administrator.</source>
        <translation>初期設定を再実行して管理者を作成します。</translation>
    </message>
    <message>
        <source>PAN-OS GlobalProtect</source>
        <translation>PAN-OS GlobalProtect</translation>
    </message>
    <message>
        <source>A session name that becomes a command.</source>
        <translation>コマンドとして実行されてしまうセッション名です。</translation>
    </message>
    <message>
        <source>Apache ActiveMQ</source>
        <translation>Apache ActiveMQ</translation>
    </message>
    <message>
        <source>A message that loads a configuration from the attacker.</source>
        <translation>攻撃者の設定を読み込ませるメッセージです。</translation>
    </message>
    <message>
        <source>MOVEit Transfer</source>
        <translation>MOVEit Transfer</translation>
    </message>
    <message>
        <source>A forged header that reaches the database.</source>
        <translation>データベースに到達する偽装ヘッダーです。</translation>
    </message>
    <message>
        <source>Command in an address</source>
        <translation>URL 内のコマンド</translation>
    </message>
    <message>
        <source>A shell command hidden in the address of a page.</source>
        <translation>ページの URL に隠されたシェルコマンドです。</translation>
    </message>
    <message>
        <source>Path traversal</source>
        <translation>パストラバーサル</translation>
    </message>
    <message>
        <source>An address that tries to leave the directory of the site.</source>
        <translation>サイトのディレクトリの外に出ようとする URL です。</translation>
    </message>
    <message>
        <source>SQL injection</source>
        <translation>SQL インジェクション</translation>
    </message>
    <message>
        <source>A database request hidden in the address of a page.</source>
        <translation>ページの URL に隠されたデータベースへの問い合わせです。</translation>
    </message>
    <message>
        <source>EternalBlue</source>
        <translation>EternalBlue</translation>
    </message>
    <message>
        <source>An obsolete SMBv1 transaction, as used by WannaCry.</source>
        <translation>WannaCry が使用したものと同様の、廃止された SMBv1 トランザクションです。</translation>
    </message>
    <message>
        <source>SMBv1 transaction session setup</source>
        <translation>SMBv1 トランザクションのセッションセットアップ</translation>
    </message>
    <message>
        <source>The message by which the DoublePulsar implant is contacted.</source>
        <translation>DoublePulsar インプラントとの通信に使われるメッセージです。</translation>
    </message>
    <message>
        <source>SMBGhost</source>
        <translation>SMBGhost</translation>
    </message>
    <message>
        <source>A compressed SMB message, which can overflow the memory of Windows 10.</source>
        <translation>圧縮された SMB メッセージで、Windows 10 のメモリオーバーフローを引き起こすおそれがあります。</translation>
    </message>
    <message>
        <source>BlueKeep</source>
        <translation>BlueKeep</translation>
    </message>
    <message>
        <source>A reserved channel opened too early in a remote desktop session.</source>
        <translation>リモートデスクトップセッションで、予約済みチャネルが早すぎる段階で開かれています。</translation>
    </message>
    <message>
        <source>SQL Slammer</source>
        <translation>SQL Slammer</translation>
    </message>
    <message>
        <source>The worm that spreads through SQL Server Resolution.</source>
        <translation>SQL Server Resolution を通じて拡散するワームです。</translation>
    </message>
    <message>
        <source>Redis takeover</source>
        <translation>Redis の乗っ取り</translation>
    </message>
    <message>
        <source>Changes the files of Redis to write a program on the computer.</source>
        <translation>Redis のファイルを変更し、コンピューターにプログラムを書き込みます。</translation>
    </message>
    <message>
        <source>vsftpd back door</source>
        <translation>vsftpd バックドア</translation>
    </message>
    <message>
        <source>The user name that opens a hidden access in a modified version of vsftpd.</source>
        <translation>改ざんされたバージョンの vsftpd で、隠されたアクセスを開くユーザー名です。</translation>
    </message>
    <message>
        <source>ProFTPD copy</source>
        <translation>ProFTPD コピー</translation>
    </message>
    <message>
        <source>Copies files without a password.</source>
        <translation>パスワードなしでファイルをコピーします。</translation>
    </message>
    <message>
        <source>libssh authentication bypass</source>
        <translation>libssh 認証バイパス</translation>
    </message>
    <message>
        <source>The client announces that it is already authenticated.</source>
        <translation>クライアントが、すでに認証済みであると通知します。</translation>
    </message>
    <message>
        <source>Docker without a password</source>
        <translation>パスワードなしの Docker</translation>
    </message>
    <message>
        <source>Creates a container through the unprotected interface of Docker.</source>
        <translation>保護されていない Docker のインターフェースを通じてコンテナーを作成します。</translation>
    </message>
</context>
<context>
    <name>netguard::ComputerPage</name>
    <message>
        <source>Computer</source>
        <translation>コンピューター</translation>
    </message>
    <message>
        <source>Resistance of the system to attacks by the network and by USB. Every correction can be undone.</source>
        <translation>ネットワークや USB を経由した攻撃に対するシステムの耐性です。修正はすべて元に戻せます。</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>再チェック</translation>
    </message>
    <message>
        <source>Network</source>
        <translation>ネットワーク</translation>
    </message>
    <message>
        <source>USB</source>
        <translation>USB</translation>
    </message>
    <message>
        <source>%1 of %2 controls succeed</source>
        <translation>%2 項目中 %1 項目が合格</translation>
    </message>
    <message>
        <source>Current state: %1</source>
        <translation>現在の状態: %1</translation>
    </message>
    <message>
        <source>Correction: %1</source>
        <translation>修正内容: %1</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>元に戻す</translation>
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
        <translation>次のファイルが作成されます: %1</translation>
    </message>
</context>
<context>
    <name>netguard::DashboardPage</name>
    <message>
        <source>Dashboard</source>
        <translation>ダッシュボード</translation>
    </message>
    <message>
        <source>Protection and traffic of this computer in real time.</source>
        <translation>このコンピューターの保護状態とトラフィックをリアルタイムで表示します。</translation>
    </message>
    <message>
        <source>Reachable ports</source>
        <translation>到達可能なポート</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>ブロックした通信</translation>
    </message>
    <message>
        <source>Attacks in 24 hours</source>
        <translation>24 時間以内の攻撃</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>脆弱性</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>トラフィック</translation>
    </message>
    <message>
        <source>Latest blocked flows</source>
        <translation>最近ブロックした通信</translation>
    </message>
    <message>
        <source>Open a flow to accept it, to refuse it or to examine it.</source>
        <translation>通信を開くと、許可、拒否、または詳細の確認ができます。</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>詳細</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>ファイアウォールを無効にする</translation>
    </message>
    <message>
        <source>Activate the firewall</source>
        <translation>ファイアウォールを有効にする</translation>
    </message>
    <message>
        <source>%1 deserve your attention</source>
        <translation>%1 件に注意が必要</translation>
    </message>
    <message>
        <source>No sensitive service</source>
        <translation>注意が必要なサービスなし</translation>
    </message>
    <message>
        <source>%1 incoming, %2 outgoing</source>
        <translation>受信 %1、送信 %2</translation>
    </message>
    <message>
        <source>See the details</source>
        <translation>詳細を見る</translation>
    </message>
    <message>
        <source>Nothing suspicious</source>
        <translation>不審な点はありません</translation>
    </message>
    <message>
        <source>Not updated yet</source>
        <translation>未更新</translation>
    </message>
    <message>
        <source>%1 used by attackers</source>
        <translation>%1 件が攻撃に悪用されています</translation>
    </message>
    <message>
        <source>%1 can be corrected now</source>
        <translation>%1 件を今すぐ修正可能</translation>
    </message>
    <message>
        <source>Not protected</source>
        <translation>保護されていません</translation>
    </message>
    <message>
        <source>The service is not running.</source>
        <translation>サービスが実行されていません。</translation>
    </message>
    <message>
        <source>Reading the state…</source>
        <translation>状態を読み込んでいます…</translation>
    </message>
    <message>
        <source>The traffic is not observed</source>
        <translation>トラフィックが監視されていません</translation>
    </message>
    <message>
        <source>The firewall is not active</source>
        <translation>ファイアウォールが有効ではありません</translation>
    </message>
    <message>
        <source>The traffic is observed, but nothing is blocked.</source>
        <translation>トラフィックは監視されていますが、何もブロックされていません。</translation>
    </message>
    <message>
        <source>Attacks were detected today</source>
        <translation>本日、攻撃が検出されました</translation>
    </message>
    <message>
        <source>Read the page &quot;Threats&quot;.</source>
        <translation>「脅威」ページを確認してください。</translation>
    </message>
    <message>
        <source>Blocked flows wait for your decision</source>
        <translation>ブロックされた通信が判断を待っています</translation>
    </message>
    <message>
        <source>Protected by another configuration</source>
        <translation>別の設定によって保護されています</translation>
    </message>
    <message>
        <source>%1 already filters on this computer. Its own rules apply.</source>
        <translation>このコンピューターでは %1 がすでにフィルタリングしています。その独自のルールが適用されます。</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>監査モード</translation>
    </message>
    <message>
        <source>The refused flows are recorded, but accepted.</source>
        <translation>拒否対象の通信は記録されますが、許可されます。</translation>
    </message>
    <message>
        <source>The network is protected</source>
        <translation>ネットワークは保護されています</translation>
    </message>
    <message>
        <source>The firewall is active, with %1.</source>
        <translation>ファイアウォールは %1 で有効です。</translation>
    </message>
</context>
<context>
    <name>netguard::FirewallDialog</name>
    <message>
        <source>Activate the firewall</source>
        <translation>ファイアウォールを有効にする</translation>
    </message>
    <message>
        <source>The connections that other computers start will be refused, except those of the services that you keep below. What you start yourself continues to work.</source>
        <translation>他のコンピューターから開始される接続は、以下で維持するサービスへのものを除いて拒否されます。このコンピューターから開始する接続は引き続き利用できます。</translation>
    </message>
    <message>
        <source>Services that stay reachable</source>
        <translation>到達可能なままにするサービス</translation>
    </message>
    <message>
        <source>Reading the ports…</source>
        <translation>ポートを読み取り中…</translation>
    </message>
    <message>
        <source>Engine: %1. You will have %2 seconds to confirm that everything works. Without an answer, the firewall is undone.</source>
        <translation>エンジン: %1。すべてが正常に動作することを %2 秒以内に確認してください。応答がない場合、ファイアウォールは元に戻されます。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>有効にする</translation>
    </message>
    <message>
        <source>No program waits for connections from the network.</source>
        <translation>ネットワークからの接続を待ち受けているプログラムはありません。</translation>
    </message>
</context>
<context>
    <name>netguard::FlowDialog</name>
    <message>
        <source>Blocked flow</source>
        <translation>ブロックした通信</translation>
    </message>
    <message>
        <source>%1 wants to reach %2 on this computer</source>
        <translation>%1 がこのコンピューターの %2 に接続しようとしています</translation>
    </message>
    <message>
        <source>This computer wants to reach %2 on %1</source>
        <translation>このコンピューターが %1 の %2 に接続しようとしています</translation>
    </message>
    <message>
        <source>%3 wants to reach %2 on %1</source>
        <translation>%3 が %1 の %2 に接続しようとしています</translation>
    </message>
    <message>
        <source>Risk: %1</source>
        <translation>リスク: %1</translation>
    </message>
    <message>
        <source>Your decision applies to</source>
        <translation>判断の適用範囲</translation>
    </message>
    <message>
        <source>only this remote computer (%1)</source>
        <translation>このリモートコンピューターのみ (%1)</translation>
    </message>
    <message>
        <source>only this service (%1)</source>
        <translation>このサービスのみ (%1)</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>常時</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>サービスの再起動まで</translation>
    </message>
    <message>
        <source>For 10 minutes</source>
        <translation>10 分間</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1 時間</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>1 日間</translation>
    </message>
    <message>
        <source>Refuse and block</source>
        <translation>拒否してブロック</translation>
    </message>
    <message>
        <source>OK, I accept it</source>
        <translation>許可する</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Highest layer</source>
        <translation>最上位レイヤー</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>送信元</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>宛先</translation>
    </message>
    <message>
        <source>Name of the remote computer</source>
        <translation>リモートコンピューターの名前</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>不明</translation>
    </message>
    <message>
        <source>System of the remote computer</source>
        <translation>リモートコンピューターの OS</translation>
    </message>
    <message>
        <source>probably %1 (%2)</source>
        <translation>おそらく %1 (%2)</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>プログラム</translation>
    </message>
    <message>
        <source>unknown, it already ended</source>
        <translation>不明 (すでに終了しています)</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>アカウント</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>インターフェース</translation>
    </message>
    <message>
        <source>Attempts</source>
        <translation>試行回数</translation>
    </message>
    <message>
        <source>%1, the last one at %2</source>
        <translation>%1 回、最終 %2</translation>
    </message>
    <message>
        <source>Audit mode</source>
        <translation>監査モード</translation>
    </message>
    <message>
        <source>this flow was recorded, but not blocked</source>
        <translation>この通信は記録されましたが、ブロックされていません</translation>
    </message>
    <message>
        <source>This engine only gives the header of the packet.</source>
        <translation>このエンジンで取得できるのはパケットのヘッダーのみです。</translation>
    </message>
    <message>
        <source>Less information</source>
        <translation>情報を減らす</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>詳細情報</translation>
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
        <translation>リモートコンピューター</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>サービス</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>プログラム</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>回数</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>リスク</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>最終日時</translation>
    </message>
    <message>
        <source>Decision</source>
        <translation>判断</translation>
    </message>
    <message>
        <source>No blocked flow.</source>
        <translation>ブロックした通信はありません。</translation>
    </message>
</context>
<context>
    <name>netguard::HistoryPage</name>
    <message>
        <source>History</source>
        <translation>履歴</translation>
    </message>
    <message>
        <source>Every change of the protection, with its author.</source>
        <translation>保護に関するすべての変更と、その実行者です。</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>検索</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>日時</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>イベント</translation>
    </message>
    <message>
        <source>Subject</source>
        <translation>対象</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>実行者</translation>
    </message>
    <message>
        <source>Details</source>
        <translation>詳細</translation>
    </message>
    <message>
        <source>Nothing happened yet.</source>
        <translation>まだ履歴はありません。</translation>
    </message>
    <message>
        <source>Older events</source>
        <translation>以前のイベント</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>サービス</translation>
    </message>
</context>
<context>
    <name>netguard::KnockDialog</name>
    <message>
        <source>Enabled</source>
        <translation>有効</translation>
    </message>
    <message>
        <source>Edit the sequence</source>
        <translation>シーケンスの編集</translation>
    </message>
    <message>
        <source>Add a sequence</source>
        <translation>シーケンスの追加</translation>
    </message>
    <message>
        <source>Recognition</source>
        <translation>認識方法</translation>
    </message>
    <message>
        <source>Sequence of ports</source>
        <translation>ポートのシーケンス</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>署名付きパケット</translation>
    </message>
    <message>
        <source>Random</source>
        <translation>ランダム生成</translation>
    </message>
    <message>
        <source> seconds</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>方式</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>ステップ</translation>
    </message>
    <message>
        <source>Maximum duration</source>
        <translation>最長時間</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>鍵</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>アクション</translation>
    </message>
    <message>
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <source>None. For example /usr/local/sbin/my-script</source>
        <translation>なし。例: /usr/local/sbin/my-script</translation>
    </message>
    <message>
        <source>Port to open for the sender</source>
        <translation>送信者に開放するポート</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Open during</source>
        <translation>開放時間</translation>
    </message>
    <message>
        <source>Program to start</source>
        <translation>起動するプログラム</translation>
    </message>
    <message>
        <source>Arguments</source>
        <translation>引数</translation>
    </message>
    <message>
        <source>With the account</source>
        <translation>実行アカウント</translation>
    </message>
    <message>
        <source>The program and its directories must belong to root. It starts without a shell, and receives the address of the sender in the variable KNOCK_SOURCE.</source>
        <translation>プログラムとそのディレクトリの所有者は root である必要があります。プログラムはシェルを介さずに起動され、送信者のアドレスを変数 KNOCK_SOURCE で受け取ります。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>One UDP port. Copy the key in a private file of the other computer, then run: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE. Both clocks must agree.</source>
        <translation>UDP ポートを 1 つ使用します。鍵を相手のコンピューターの非公開ファイルにコピーしてから、次を実行してください: networkguard-manager-cli knock HOST udp:PORT --secret-file FILE。双方の時計が合っている必要があります。</translation>
    </message>
    <message>
        <source>Between 3 and 10 ports, not in order. From the other computer: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</source>
        <translation>3～10 個のポートを、昇順・降順にならないように指定します。相手のコンピューターから次を実行してください: networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000</translation>
    </message>
</context>
<context>
    <name>netguard::KnockPage</name>
    <message>
        <source>Port knocking</source>
        <translation>ポートノッキング</translation>
    </message>
    <message>
        <source>A secret sequence of packets opens a port for its sender, or starts a program. Somebody who observes the network can repeat a sequence. A signed packet has no such weakness. In both cases, keep the usual authentication of the service.</source>
        <translation>秘密のパケットシーケンスにより、送信者にポートを開放するか、プログラムを起動します。ネットワークを盗聴する者はシーケンスを再現できますが、署名付きパケットにはこの弱点がありません。いずれの場合も、サービス本来の認証は維持してください。</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <source>Method</source>
        <translation>方式</translation>
    </message>
    <message>
        <source>Steps</source>
        <translation>ステップ</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>アクション</translation>
    </message>
    <message>
        <source>Last use</source>
        <translation>最終使用</translation>
    </message>
    <message>
        <source>State</source>
        <translation>状態</translation>
    </message>
    <message>
        <source>No sequence. Reading them needs the rights of an administrator.</source>
        <translation>シーケンスはありません。読み取りには管理者権限が必要です。</translation>
    </message>
    <message>
        <source>Show the sequences</source>
        <translation>シーケンスを表示</translation>
    </message>
    <message>
        <source>Add a sequence…</source>
        <translation>シーケンスを追加…</translation>
    </message>
    <message>
        <source>Edit…</source>
        <translation>編集…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <source>Opens %1 %2 for %3 seconds</source>
        <translation>%1 %2 を %3 秒間開放</translation>
    </message>
    <message>
        <source>Starts %1</source>
        <translation>%1 を起動</translation>
    </message>
    <message>
        <source>Signed packet</source>
        <translation>署名付きパケット</translation>
    </message>
    <message>
        <source>Sequence</source>
        <translation>シーケンス</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>有効</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>無効</translation>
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
        <translation>ダッシュボード</translation>
    </message>
    <message>
        <source>Traffic</source>
        <translation>トラフィック</translation>
    </message>
    <message>
        <source>Ports</source>
        <translation>ポート</translation>
    </message>
    <message>
        <source>Rules</source>
        <translation>ルール</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>脅威</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>ポートノッキング</translation>
    </message>
    <message>
        <source>Computer</source>
        <translation>コンピューター</translation>
    </message>
    <message>
        <source>History</source>
        <translation>履歴</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Navigation</source>
        <translation>ナビゲーション</translation>
    </message>
    <message>
        <source>About</source>
        <translation>情報</translation>
    </message>
    <message>
        <source>Version, license and project page</source>
        <translation>バージョン、ライセンス、プロジェクトのページ</translation>
    </message>
    <message>
        <source>The service is not running: the traffic is not observed, and nothing can be changed.</source>
        <translation>サービスが実行されていません。トラフィックは監視されず、変更もできません。</translation>
    </message>
    <message>
        <source>Start the service</source>
        <translation>サービスを開始</translation>
    </message>
    <message>
        <source>Keep the firewall</source>
        <translation>ファイアウォールを維持</translation>
    </message>
    <message>
        <source>Disable the firewall</source>
        <translation>ファイアウォールを無効にする</translation>
    </message>
    <message>
        <source>Every service of this computer will be reachable from the network, and the blacklist will have no effect. Disable the firewall?</source>
        <translation>このコンピューターのすべてのサービスがネットワークから到達可能になり、ブラックリストも効かなくなります。ファイアウォールを無効にしますか？</translation>
    </message>
    <message>
        <source>The firewall is active. Verify that your connections still work. Without a confirmation, it is undone in %1 seconds.</source>
        <translation>ファイアウォールは有効です。接続が引き続き正常に動作することを確認してください。確認がない場合、%1 秒後に元に戻されます。</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>サービスを開始できませんでした。</translation>
    </message>
</context>
<context>
    <name>netguard::PortsPage</name>
    <message>
        <source>Ports</source>
        <translation>ポート</translation>
    </message>
    <message>
        <source>Programs that wait for connections, and what another computer can reach. The measure connects to each port from an isolated network of this computer, through the firewall. It cannot see what your router blocks.</source>
        <translation>接続を待ち受けているプログラムと、他のコンピューターから到達できる範囲を表示します。測定では、このコンピューター内の隔離されたネットワークから、ファイアウォールを通して各ポートに接続します。ルーターがブロックしているものは検出できません。</translation>
    </message>
    <message>
        <source>Measure from outside</source>
        <translation>外部から測定</translation>
    </message>
    <message>
        <source>Also show the ports of this computer only</source>
        <translation>このコンピューター専用のポートも表示</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>ポート</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>サービス</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>アドレス</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>プログラム</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>アカウント</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>ファイアウォール</translation>
    </message>
    <message>
        <source>Seen from outside</source>
        <translation>外部からの状態</translation>
    </message>
    <message>
        <source>Risk</source>
        <translation>リスク</translation>
    </message>
    <message>
        <source>Advice</source>
        <translation>アドバイス</translation>
    </message>
    <message>
        <source>No port waits for connections from the network.</source>
        <translation>ネットワークからの接続を待ち受けているポートはありません。</translation>
    </message>
    <message>
        <source>Measuring…</source>
        <translation>測定中…</translation>
    </message>
    <message>
        <source>Last measure: %1</source>
        <translation>最終測定: %1</translation>
    </message>
    <message>
        <source>Not measured since the service started</source>
        <translation>サービスの開始後は未測定</translation>
    </message>
</context>
<context>
    <name>netguard::RuleDialog</name>
    <message>
        <source>Add a rule</source>
        <translation>ルールの追加</translation>
    </message>
    <message>
        <source>Always</source>
        <translation>常時</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>サービスの再起動まで</translation>
    </message>
    <message>
        <source>For one hour</source>
        <translation>1 時間</translation>
    </message>
    <message>
        <source>For one day</source>
        <translation>1 日間</translation>
    </message>
    <message>
        <source>Any. For example 192.0.2.0/24 or 2001:db8::1</source>
        <translation>任意。例: 192.0.2.0/24、2001:db8::1</translation>
    </message>
    <message>
        <source>Any. For example 443 or 8000-8010</source>
        <translation>任意。例: 443、8000-8010</translation>
    </message>
    <message>
        <source>Any. For example eth0</source>
        <translation>任意。例: eth0</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>アクション</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>リモートコンピューター</translation>
    </message>
    <message>
        <source>Destination port</source>
        <translation>宛先ポート</translation>
    </message>
    <message>
        <source>Interface</source>
        <translation>インターフェース</translation>
    </message>
    <message>
        <source>Local account</source>
        <translation>ローカルアカウント</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>有効期間</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>コメント</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>追加</translation>
    </message>
</context>
<context>
    <name>netguard::RulesPage</name>
    <message>
        <source>Rules</source>
        <translation>ルール</translation>
    </message>
    <message>
        <source>What the firewall accepts and refuses. The blacklist has priority over the whitelist.</source>
        <translation>ファイアウォールが許可または拒否する対象です。ブラックリストはホワイトリストより優先されます。</translation>
    </message>
    <message>
        <source>Firewall</source>
        <translation>ファイアウォール</translation>
    </message>
    <message>
        <source>Incoming flows without a rule</source>
        <translation>ルールのない受信通信</translation>
    </message>
    <message>
        <source>Outgoing flows without a rule</source>
        <translation>ルールのない送信通信</translation>
    </message>
    <message>
        <source>Block the refused flows</source>
        <translation>拒否した通信をブロックする</translation>
    </message>
    <message>
        <source>Audit: record them without blocking</source>
        <translation>監査: ブロックせずに記録する</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>モード</translation>
    </message>
    <message>
        <source>Answer to ping</source>
        <translation>ping に応答する</translation>
    </message>
    <message>
        <source>Discover printers and devices of the local network (mDNS, SSDP)</source>
        <translation>ローカルネットワークのプリンターやデバイスを検出する (mDNS、SSDP)</translation>
    </message>
    <message>
        <source>Filtering engine</source>
        <translation>フィルタリングエンジン</translation>
    </message>
    <message>
        <source>Technique that applies the rules. A missing engine is installed when you choose it. The rules move to the new engine without any unprotected moment.</source>
        <translation>ルールを適用する技術です。未導入のエンジンは選択時にインストールされます。ルールは、保護が途切れることなく新しいエンジンに移行されます。</translation>
    </message>
    <message>
        <source>Show the generated configuration</source>
        <translation>生成された設定を表示</translation>
    </message>
    <message>
        <source>Generated configuration</source>
        <translation>生成された設定</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>リモートコンピューター</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>ポート</translation>
    </message>
    <message>
        <source>Validity</source>
        <translation>有効期間</translation>
    </message>
    <message>
        <source>Origin</source>
        <translation>作成元</translation>
    </message>
    <message>
        <source>State</source>
        <translation>状態</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>コメント</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>ホワイトリスト</translation>
    </message>
    <message>
        <source>No rule. The connections that you start yourself always work.</source>
        <translation>ルールはありません。このコンピューターから開始する接続は常に利用できます。</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>ブラックリスト</translation>
    </message>
    <message>
        <source>Nothing is explicitly refused.</source>
        <translation>明示的に拒否しているものはありません。</translation>
    </message>
    <message>
        <source>Add a rule…</source>
        <translation>ルールを追加…</translation>
    </message>
    <message>
        <source>Enable or disable</source>
        <translation>有効/無効の切り替え</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <source>The firewall is active.</source>
        <translation>ファイアウォールは有効です。</translation>
    </message>
    <message>
        <source>The firewall is not active. The rules are ready, but they have no effect.</source>
        <translation>ファイアウォールは無効です。ルールは準備できていますが、適用されていません。</translation>
    </message>
    <message>
        <source>Disable</source>
        <translation>無効にする</translation>
    </message>
    <message>
        <source>Activate</source>
        <translation>有効にする</translation>
    </message>
    <message>
        <source>recommended here</source>
        <translation>この環境で推奨</translation>
    </message>
    <message>
        <source>already active</source>
        <translation>使用中</translation>
    </message>
    <message>
        <source>installing…</source>
        <translation>インストール中…</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>インストール済み</translation>
    </message>
    <message>
        <source>installed when you choose it</source>
        <translation>選択時にインストール</translation>
    </message>
    <message>
        <source>not available</source>
        <translation>利用不可</translation>
    </message>
    <message>
        <source>Install %1</source>
        <translation>%1 のインストール</translation>
    </message>
    <message>
        <source>%1 is not installed. Install its package now with the package manager of the system?</source>
        <translation>%1 はインストールされていません。システムのパッケージマネージャーで今すぐインストールしますか？</translation>
    </message>
    <message>
        <source>Until %1</source>
        <translation>%1 まで</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>有効</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>無効</translation>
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
        <translation>監視、更新、SSH 通知文、外観の設定です。</translation>
    </message>
    <message>
        <source>Some settings were changed.</source>
        <translation>変更された設定があります。</translation>
    </message>
    <message>
        <source>Cancel the changes</source>
        <translation>変更を取り消す</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>Observation and defense</source>
        <translation>監視と防御</translation>
    </message>
    <message>
        <source>Examine the content of the unencrypted connections</source>
        <translation>暗号化されていない接続の内容を検査する</translation>
    </message>
    <message>
        <source>Recognizes the attacks against web servers and other services. Nothing is recorded except the attacks.</source>
        <translation>Web サーバーやその他のサービスに対する攻撃を認識します。攻撃以外は何も記録されません。</translation>
    </message>
    <message>
        <source>Look up the names of the remote computers</source>
        <translation>リモートコンピューターの名前を調べる</translation>
    </message>
    <message>
        <source>The name server of the network receives these questions</source>
        <translation>この問い合わせはネットワークのネームサーバーに送信されます</translation>
    </message>
    <message>
        <source>Record the accesses in both directions</source>
        <translation>両方向のアクセスを記録する</translation>
    </message>
    <message>
        <source>Also written in /var/log/networkguard-manager/access.log</source>
        <translation>/var/log/networkguard-manager/access.log にも書き込まれます</translation>
    </message>
    <message>
        <source>Keep the history during</source>
        <translation>履歴の保存期間</translation>
    </message>
    <message>
        <source> days</source>
        <translation> 日</translation>
    </message>
    <message>
        <source>Block the source of a serious attack during</source>
        <translation>重大な攻撃の送信元をブロックする時間</translation>
    </message>
    <message>
        <source> minutes</source>
        <translation> 分</translation>
    </message>
    <message>
        <source>Never</source>
        <translation>なし</translation>
    </message>
    <message>
        <source>Only an address that completed a connection is blocked, because the others can be forged. The router and the name servers are never blocked.</source>
        <translation>ブロックされるのは、接続を完了したアドレスのみです。それ以外のアドレスは偽装の可能性があるためです。ルーターとネームサーバーはブロックされません。</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>脆弱性</translation>
    </message>
    <message>
        <source>Sources: CISA for the attacks in progress, FIRST for the probabilities, and OSV or the package manager for your packages.</source>
        <translation>情報源: 進行中の攻撃は CISA、確率は FIRST、パッケージの情報は OSV またはパッケージマネージャーです。</translation>
    </message>
    <message>
        <source>Update every</source>
        <translation>更新間隔</translation>
    </message>
    <message>
        <source> hours</source>
        <translation> 時間</translation>
    </message>
    <message>
        <source>Compare the installed packages with the vulnerabilities</source>
        <translation>インストール済みパッケージを脆弱性情報と照合する</translation>
    </message>
    <message>
        <source>On Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the network packages are sent to osv.dev</source>
        <translation>Debian、Ubuntu、Mint、Rocky、Alma では、ネットワーク関連パッケージの名前とバージョンが osv.dev に送信されます</translation>
    </message>
    <message>
        <source>SSH notice</source>
        <translation>SSH 通知文</translation>
    </message>
    <message>
        <source>Tells the people who connect that this computer is monitored and protected in real time. The notice disappears when the service stops, so it stays true.</source>
        <translation>このコンピューターがリアルタイムで監視・保護されていることを、接続する人に知らせます。通知文はサービスが停止すると消えるため、常に事実と一致します。</translation>
    </message>
    <message>
        <source>Show the notice</source>
        <translation>通知文を表示する</translation>
    </message>
    <message>
        <source>Before the login</source>
        <translation>ログイン前</translation>
    </message>
    <message>
        <source>After the login</source>
        <translation>ログイン後</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <source>Like the system</source>
        <translation>システムに合わせる</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>ライト</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>ダーク</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>テーマ</translation>
    </message>
    <message>
        <source>Notify me of the events</source>
        <translation>イベントを通知する</translation>
    </message>
    <message>
        <source>Open a window for each new blocked flow</source>
        <translation>新しい通信をブロックするたびにウィンドウを開く</translation>
    </message>
    <message>
        <source>Keep running in the tray when the window is closed</source>
        <translation>ウィンドウを閉じてもトレイで動作を続ける</translation>
    </message>
    <message>
        <source>Start the tray icon when I log in</source>
        <translation>ログイン時にトレイアイコンを起動する</translation>
    </message>
    <message>
        <source>Without it, nobody asks you about a blocked flow until you open this window. It stays blocked.</source>
        <translation>無効の場合、このウィンドウを開くまで、ブロックした通信についての確認は行われません。通信はブロックされたままです。</translation>
    </message>
    <message>
        <source>The settings are saved.</source>
        <translation>設定を保存しました。</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>外観</translation>
    </message>
</context>
<context>
    <name>netguard::Texts</name>
    <message>
        <source>Information</source>
        <translation>情報</translation>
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
        <translation>重大</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>不明</translation>
    </message>
    <message>
        <source>low confidence</source>
        <translation>確度: 低</translation>
    </message>
    <message>
        <source>medium confidence</source>
        <translation>確度: 中</translation>
    </message>
    <message>
        <source>high confidence</source>
        <translation>確度: 高</translation>
    </message>
    <message>
        <source>To decide</source>
        <translation>未判断</translation>
    </message>
    <message>
        <source>Whitelist</source>
        <translation>ホワイトリスト</translation>
    </message>
    <message>
        <source>Blacklist</source>
        <translation>ブラックリスト</translation>
    </message>
    <message>
        <source>Allow</source>
        <translation>許可</translation>
    </message>
    <message>
        <source>Block silently</source>
        <translation>応答せずにブロック</translation>
    </message>
    <message>
        <source>Refuse with an answer</source>
        <translation>応答して拒否</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>受信</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>送信</translation>
    </message>
    <message>
        <source>Permanent</source>
        <translation>永続</translation>
    </message>
    <message>
        <source>Until the service restarts</source>
        <translation>サービスの再起動まで</translation>
    </message>
    <message>
        <source>Temporary</source>
        <translation>一時的</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>開放</translation>
    </message>
    <message>
        <source>Closed</source>
        <translation>閉鎖</translation>
    </message>
    <message>
        <source>Filtered</source>
        <translation>フィルター済み</translation>
    </message>
    <message>
        <source>Not measured</source>
        <translation>未測定</translation>
    </message>
    <message>
        <source>Protected</source>
        <translation>保護済み</translation>
    </message>
    <message>
        <source>To improve</source>
        <translation>要改善</translation>
    </message>
    <message>
        <source>Vulnerable</source>
        <translation>脆弱</translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation>不明</translation>
    </message>
    <message>
        <source>Not concerned</source>
        <translation>対象外</translation>
    </message>
    <message>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <source>Other</source>
        <translation>その他</translation>
    </message>
    <message>
        <source>IPv4 and IPv6</source>
        <translation>IPv4 と IPv6</translation>
    </message>
    <message>
        <source>Established</source>
        <translation>確立済み</translation>
    </message>
    <message>
        <source>Connecting</source>
        <translation>接続中</translation>
    </message>
    <message>
        <source>Closing</source>
        <translation>切断中</translation>
    </message>
    <message>
        <source>Layer 1, physical</source>
        <translation>第 1 層、物理層</translation>
    </message>
    <message>
        <source>Layer 2, data link</source>
        <translation>第 2 層、データリンク層</translation>
    </message>
    <message>
        <source>Layer 3, network</source>
        <translation>第 3 層、ネットワーク層</translation>
    </message>
    <message>
        <source>Layer 4, transport</source>
        <translation>第 4 層、トランスポート層</translation>
    </message>
    <message>
        <source>Layer 5, session</source>
        <translation>第 5 層、セッション層</translation>
    </message>
    <message>
        <source>Layer 6, presentation</source>
        <translation>第 6 層、プレゼンテーション層</translation>
    </message>
    <message>
        <source>Layer 7, application</source>
        <translation>第 7 層、アプリケーション層</translation>
    </message>
    <message>
        <source>Decision about a flow</source>
        <translation>通信に対する判断</translation>
    </message>
    <message>
        <source>Activation of the firewall</source>
        <translation>ファイアウォールの有効化</translation>
    </message>
    <message>
        <source>Port knocking</source>
        <translation>ポートノッキング</translation>
    </message>
    <message>
        <source>Automatic defense</source>
        <translation>自動防御</translation>
    </message>
    <message>
        <source>Added by hand</source>
        <translation>手動で追加</translation>
    </message>
    <message>
        <source>Active firewall</source>
        <translation>ファイアウォールが有効</translation>
    </message>
    <message>
        <source>Without a firewall, every program that waits for connections can be reached from the network.</source>
        <translation>ファイアウォールがないと、接続を待ち受けているすべてのプログラムにネットワークから到達できます。</translation>
    </message>
    <message>
        <source>Sensitive services reachable from the network</source>
        <translation>ネットワークから到達可能な注意が必要なサービス</translation>
    </message>
    <message>
        <source>Databases, shared folders and unencrypted services should only answer to this computer. The page &quot;Ports&quot; lists them.</source>
        <translation>データベース、共有フォルダー、暗号化されていないサービスは、このコンピューターにのみ応答するべきです。「ポート」ページに一覧があります。</translation>
    </message>
    <message>
        <source>Known vulnerabilities of the network programs</source>
        <translation>ネットワークプログラムの既知の脆弱性</translation>
    </message>
    <message>
        <source>Install the updates of the system. The page &quot;Threats&quot; gives the details.</source>
        <translation>システムの更新をインストールしてください。詳細は「脅威」ページで確認できます。</translation>
    </message>
    <message>
        <source>Protection against SYN floods</source>
        <translation>SYN フラッド対策</translation>
    </message>
    <message>
        <source>The kernel keeps accepting real connections during a flood of false ones.</source>
        <translation>偽の接続が大量に送られている間も、カーネルは本物の接続を受け付け続けます。</translation>
    </message>
    <message>
        <source>Redirections of routes refused</source>
        <translation>経路のリダイレクトを拒否</translation>
    </message>
    <message>
        <source>Another computer of the network could otherwise send your traffic through itself.</source>
        <translation>拒否しない場合、ネットワーク上の別のコンピューターが、あなたのトラフィックを自身に経由させるおそれがあります。</translation>
    </message>
    <message>
        <source>Source routing refused</source>
        <translation>ソースルーティングを拒否</translation>
    </message>
    <message>
        <source>The sender of a packet should never choose its path.</source>
        <translation>パケットの経路を送信者が選べるようにするべきではありません。</translation>
    </message>
    <message>
        <source>Forged source addresses refused</source>
        <translation>偽装された送信元アドレスを拒否</translation>
    </message>
    <message>
        <source>The kernel verifies that an answer would leave through the interface where the packet arrived.</source>
        <translation>パケットが到着したインターフェースから応答も送出されることを、カーネルが検証します。</translation>
    </message>
    <message>
        <source>No answer to broadcast pings</source>
        <translation>ブロードキャスト ping に応答しない</translation>
    </message>
    <message>
        <source>This computer cannot be used to amplify a Smurf attack.</source>
        <translation>このコンピューターが Smurf 攻撃の増幅に悪用されるのを防ぎます。</translation>
    </message>
    <message>
        <source>ARP answers limited to each interface</source>
        <translation>ARP 応答を各インターフェースに限定</translation>
    </message>
    <message>
        <source>Prevents another network from learning or taking the addresses of this computer.</source>
        <translation>別のネットワークが、このコンピューターのアドレスを知ったり奪ったりするのを防ぎます。</translation>
    </message>
    <message>
        <source>Rare network protocols disabled</source>
        <translation>まれなネットワークプロトコルを無効化</translation>
    </message>
    <message>
        <source>DCCP, TIPC, RDS and similar protocols had serious vulnerabilities, and almost nobody uses them.</source>
        <translation>DCCP、TIPC、RDS などのプロトコルには過去に深刻な脆弱性があり、使用する人もほとんどいません。</translation>
    </message>
    <message>
        <source>No routing between networks</source>
        <translation>ネットワーク間のルーティングなし</translation>
    </message>
    <message>
        <source>This computer passes traffic from one network to another. This is only useful for a router, a VPN server or containers.</source>
        <translation>このコンピューターは、あるネットワークから別のネットワークへトラフィックを転送しています。これが役立つのは、ルーター、VPN サーバー、コンテナーの場合だけです。</translation>
    </message>
    <message>
        <source>SSH: no direct login as root</source>
        <translation>SSH: root での直接ログインを禁止</translation>
    </message>
    <message>
        <source>An attacker knows this name. Log in with your account, then use sudo.</source>
        <translation>この名前は攻撃者に知られています。自分のアカウントでログインしてから sudo を使用してください。</translation>
    </message>
    <message>
        <source>SSH: keys instead of passwords</source>
        <translation>SSH: パスワードの代わりに鍵を使用</translation>
    </message>
    <message>
        <source>A password can be guessed by repeated attempts, a key cannot.</source>
        <translation>パスワードは試行を繰り返せば推測されるおそれがありますが、鍵は推測できません。</translation>
    </message>
    <message>
        <source>USBGuard active</source>
        <translation>USBGuard が有効</translation>
    </message>
    <message>
        <source>Without it, any USB device is accepted, including a false keyboard that types commands.</source>
        <translation>USBGuard がないと、コマンドを入力する偽のキーボードを含め、あらゆる USB デバイスが受け入れられます。</translation>
    </message>
    <message>
        <source>New USB devices wait for an authorization</source>
        <translation>新しい USB デバイスは承認待ちにする</translation>
    </message>
    <message>
        <source>Every controller accepts the new devices at once. USBGuard changes this safely, without blocking your keyboard.</source>
        <translation>現在、すべてのコントローラーが新しいデバイスを即座に受け入れます。USBGuard なら、キーボードをブロックすることなく安全に変更できます。</translation>
    </message>
    <message>
        <source>Rare USB drivers disabled</source>
        <translation>まれな USB ドライバーを無効化</translation>
    </message>
    <message>
        <source>A forged device can load these old drivers and attack their errors.</source>
        <translation>偽装されたデバイスが、これらの古いドライバーを読み込ませて不具合を悪用するおそれがあります。</translation>
    </message>
    <message>
        <source>No program starts from a USB drive</source>
        <translation>USB ドライブからのプログラム起動を禁止</translation>
    </message>
    <message>
        <source>The drives are mounted without the right to execute files.</source>
        <translation>ドライブは、ファイルの実行権限なしでマウントされます。</translation>
    </message>
    <message>
        <source>Limited actions for an injected keyboard</source>
        <translation>不正なキーボード入力による操作を制限</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel that an attack by USB can use.</source>
        <translation>USB 経由の攻撃に悪用されうるシステムキーとカーネル情報を制限します。</translation>
    </message>
    <message>
        <source>Thunderbolt devices controlled</source>
        <translation>Thunderbolt デバイスを制御</translation>
    </message>
    <message>
        <source>A Thunderbolt or USB4 device can otherwise read the memory directly.</source>
        <translation>制御しない場合、Thunderbolt または USB4 デバイスがメモリを直接読み取れます。</translation>
    </message>
    <message>
        <source>Memory protected by an IOMMU</source>
        <translation>IOMMU によるメモリ保護</translation>
    </message>
    <message>
        <source>Enable VT-d or AMD-Vi in the firmware. It limits the memory that a device can read.</source>
        <translation>ファームウェアで VT-d または AMD-Vi を有効にしてください。デバイスが読み取れるメモリが制限されます。</translation>
    </message>
    <message>
        <source>Kernel locked down</source>
        <translation>カーネルのロックダウン</translation>
    </message>
    <message>
        <source>Even an administrator cannot modify the running kernel. Secure Boot usually enables it.</source>
        <translation>管理者であっても、実行中のカーネルを変更できません。通常は Secure Boot によって有効になります。</translation>
    </message>
    <message>
        <source>Secure Boot active</source>
        <translation>Secure Boot が有効</translation>
    </message>
    <message>
        <source>The computer refuses to start from a modified system or from an unknown USB drive.</source>
        <translation>改ざんされたシステムや不明な USB ドライブからの起動を拒否します。</translation>
    </message>
    <message>
        <source>Safe values for the network stack of the kernel</source>
        <translation>カーネルのネットワークスタックに安全な値を設定</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare protocols</source>
        <translation>まれなプロトコルの読み込みを防止</translation>
    </message>
    <message>
        <source>Prevents the loading of the rare USB drivers</source>
        <translation>まれな USB ドライバーの読み込みを防止</translation>
    </message>
    <message>
        <source>Mounts the USB drives without the right to execute</source>
        <translation>USB ドライブを実行権限なしでマウント</translation>
    </message>
    <message>
        <source>Restricts the system keys and the information of the kernel</source>
        <translation>システムキーとカーネル情報を制限</translation>
    </message>
    <message>
        <source>Firewall activated, waiting for the confirmation</source>
        <translation>ファイアウォールを有効化、確認待ち</translation>
    </message>
    <message>
        <source>Firewall confirmed</source>
        <translation>ファイアウォールを確認</translation>
    </message>
    <message>
        <source>Firewall undone: nobody confirmed it</source>
        <translation>確認がなかったため、ファイアウォールを元に戻しました</translation>
    </message>
    <message>
        <source>Firewall disabled</source>
        <translation>ファイアウォールを無効化</translation>
    </message>
    <message>
        <source>The firewall could not be applied</source>
        <translation>ファイアウォールを適用できませんでした</translation>
    </message>
    <message>
        <source>Filtering engine changed</source>
        <translation>フィルタリングエンジンを変更</translation>
    </message>
    <message>
        <source>Installation of a filtering engine</source>
        <translation>フィルタリングエンジンのインストール</translation>
    </message>
    <message>
        <source>Rule added</source>
        <translation>ルールを追加</translation>
    </message>
    <message>
        <source>Rule removed</source>
        <translation>ルールを削除</translation>
    </message>
    <message>
        <source>Rule enabled</source>
        <translation>ルールを有効化</translation>
    </message>
    <message>
        <source>Rule disabled</source>
        <translation>ルールを無効化</translation>
    </message>
    <message>
        <source>Settings changed</source>
        <translation>設定を変更</translation>
    </message>
    <message>
        <source>The SSH notice could not be installed</source>
        <translation>SSH 通知文を設置できませんでした</translation>
    </message>
    <message>
        <source>Vulnerabilities updated</source>
        <translation>脆弱性情報を更新</translation>
    </message>
    <message>
        <source>The update of the vulnerabilities failed</source>
        <translation>脆弱性情報の更新に失敗</translation>
    </message>
    <message>
        <source>Correction applied</source>
        <translation>修正が適用されました</translation>
    </message>
    <message>
        <source>Correction undone</source>
        <translation>修正が元に戻されました</translation>
    </message>
    <message>
        <source>Port knocking sequence saved</source>
        <translation>ポートノッキングのシーケンスを保存</translation>
    </message>
    <message>
        <source>Port knocking sequence removed</source>
        <translation>ポートノッキングのシーケンスを削除</translation>
    </message>
    <message>
        <source>Port knocking sequence recognized</source>
        <translation>ポートノッキングのシーケンスを認識</translation>
    </message>
    <message>
        <source>Port knocking: the action failed</source>
        <translation>ポートノッキング: アクションに失敗</translation>
    </message>
    <message>
        <source>Only for this computer</source>
        <translation>このコンピューター専用</translation>
    </message>
    <message>
        <source>Reachable from the network</source>
        <translation>ネットワークから到達可能</translation>
    </message>
    <message>
        <source>Remote access: use keys rather than passwords</source>
        <translation>リモートアクセス: パスワードではなく鍵を使用してください</translation>
    </message>
    <message>
        <source>Unencrypted: passwords can be read on the network</source>
        <translation>暗号化なし: パスワードがネットワーク上で読み取られるおそれがあります</translation>
    </message>
    <message>
        <source>Internal service: it should only answer to this computer</source>
        <translation>内部サービス: このコンピューターにのみ応答するべきです</translation>
    </message>
    <message>
        <source>Useful on the local network, dangerous on the Internet</source>
        <translation>ローカルネットワークでは便利ですが、インターネットでは危険です</translation>
    </message>
    <message>
        <source>This computer already attacked yours during the last 7 days</source>
        <translation>このコンピューターは過去 7 日間にあなたのコンピューターを攻撃しています</translation>
    </message>
    <message>
        <source>The program is in a temporary directory, as malware often is</source>
        <translation>プログラムが一時ディレクトリにあります (マルウェアによく見られる特徴です)</translation>
    </message>
    <message>
        <source>The file of the program was deleted while it runs (this also happens after an update)</source>
        <translation>実行中にプログラムのファイルが削除されました (更新後にも発生します)</translation>
    </message>
    <message>
        <source>This port is often used by remote control tools</source>
        <translation>このポートはリモート操作ツールによく使用されます</translation>
    </message>
    <message>
        <source>This protocol should never leave the local network</source>
        <translation>このプロトコルはローカルネットワークの外に出るべきではありません</translation>
    </message>
    <message>
        <source>Attackers often look for this service</source>
        <translation>攻撃者がよく探すサービスです</translation>
    </message>
    <message>
        <source>The remote computer is on the Internet</source>
        <translation>リモートコンピューターはインターネット上にあります</translation>
    </message>
    <message>
        <source>Announcement to the whole network, usually harmless</source>
        <translation>ネットワーク全体へのアナウンスで、通常は無害です</translation>
    </message>
    <message>
        <source>nftables</source>
        <translation>nftables</translation>
    </message>
    <message>
        <source>Current engine of Linux. Every rule changes in one operation. All functions are available.</source>
        <translation>現在の Linux の標準エンジンです。すべてのルールを 1 回の操作で変更します。全機能を利用できます。</translation>
    </message>
    <message>
        <source>iptables</source>
        <translation>iptables</translation>
    </message>
    <message>
        <source>Older engine, for systems and tools that still use it.</source>
        <translation>旧来のエンジンです。現在も使用しているシステムやツールに適しています。</translation>
    </message>
    <message>
        <source>UFW</source>
        <translation>UFW</translation>
    </message>
    <message>
        <source>Usual firewall of Ubuntu and Linux Mint. Your existing UFW rules are kept. No audit mode.</source>
        <translation>Ubuntu と Linux Mint の標準的なファイアウォールです。既存の UFW ルールは保持されます。監査モードはありません。</translation>
    </message>
    <message>
        <source>firewalld</source>
        <translation>firewalld</translation>
    </message>
    <message>
        <source>Usual firewall of Fedora and Red Hat. Your zones are kept. No rule by interface or by account.</source>
        <translation>Fedora と Red Hat の標準的なファイアウォールです。既存のゾーンは保持されます。インターフェース別やアカウント別のルールは使用できません。</translation>
    </message>
    <message>
        <source>eBPF</source>
        <translation>eBPF</translation>
    </message>
    <message>
        <source>Program inside the kernel, before the other engines. At most 64 rules in each direction. Containers are filtered too.</source>
        <translation>カーネル内で、他のエンジンより先に動作するプログラムです。ルールは方向ごとに最大 64 個です。コンテナーもフィルタリングされます。</translation>
    </message>
    <message>
        <source>Administrator rights are required.</source>
        <translation>管理者権限が必要です。</translation>
    </message>
    <message>
        <source>The NetworkGuard Manager service does not answer.</source>
        <translation>NetworkGuard Manager サービスが応答しません。</translation>
    </message>
    <message>
        <source>This flow is not in the list anymore.</source>
        <translation>この通信はすでに一覧にありません。</translation>
    </message>
    <message>
        <source>Keep at least the address or the port: this rule would accept everything.</source>
        <translation>少なくともアドレスまたはポートを指定してください。このままでは、すべてを許可するルールになります。</translation>
    </message>
    <message>
        <source>This rule does not exist anymore.</source>
        <translation>このルールはすでに存在しません。</translation>
    </message>
    <message>
        <source>This sequence does not exist anymore.</source>
        <translation>このシーケンスはすでに存在しません。</translation>
    </message>
    <message>
        <source>The firewall is already active.</source>
        <translation>ファイアウォールはすでに有効です。</translation>
    </message>
    <message>
        <source>Nothing waits for a confirmation. The firewall may have been undone already.</source>
        <translation>確認待ちのものはありません。ファイアウォールはすでに元に戻された可能性があります。</translation>
    </message>
    <message>
        <source>The filtering engine is not installed.</source>
        <translation>フィルタリングエンジンがインストールされていません。</translation>
    </message>
    <message>
        <source>This engine has no audit mode. Choose nftables to use it.</source>
        <translation>このエンジンには監査モードがありません。使用するには nftables を選択してください。</translation>
    </message>
    <message>
        <source>Another change of the firewall is not finished.</source>
        <translation>ファイアウォールの別の変更が完了していません。</translation>
    </message>
    <message>
        <source>The engine is still missing after its installation.</source>
        <translation>インストール後もエンジンが見つかりません。</translation>
    </message>
    <message>
        <source>nftables refused the rules. The previous ones are still active.</source>
        <translation>nftables がルールを拒否しました。以前のルールが引き続き有効です。</translation>
    </message>
    <message>
        <source>iptables refused the rules. The previous ones are still active.</source>
        <translation>iptables がルールを拒否しました。以前のルールが引き続き有効です。</translation>
    </message>
    <message>
        <source>UFW has no audit mode. Choose nftables to use it.</source>
        <translation>UFW には監査モードがありません。使用するには nftables を選択してください。</translation>
    </message>
    <message>
        <source>The simulated external computer could not be created.</source>
        <translation>外部コンピューターのシミュレーションを作成できませんでした。</translation>
    </message>
    <message>
        <source>A measure is already running.</source>
        <translation>測定はすでに実行中です。</translation>
    </message>
    <message>
        <source>The update is already running.</source>
        <translation>更新はすでに実行中です。</translation>
    </message>
    <message>
        <source>The OpenSSH server is not installed on this computer.</source>
        <translation>このコンピューターには OpenSSH サーバーがインストールされていません。</translation>
    </message>
    <message>
        <source>sshd refused its new configuration, which was removed.</source>
        <translation>sshd が新しい設定を拒否したため、その設定は削除されました。</translation>
    </message>
    <message>
        <source>The program needs an absolute path.</source>
        <translation>プログラムは絶対パスで指定する必要があります。</translation>
    </message>
    <message>
        <source>Only root must be able to modify the program and its directories.</source>
        <translation>プログラムとそのディレクトリは、root だけが変更できる状態である必要があります。</translation>
    </message>
    <message>
        <source>The sequence needs a name of at most 60 characters.</source>
        <translation>シーケンスには 60 文字以内の名前が必要です。</translation>
    </message>
    <message>
        <source>A signed packet uses exactly one UDP port.</source>
        <translation>署名付きパケットで使用する UDP ポートは 1 つだけです。</translation>
    </message>
    <message>
        <source>A sequence needs between 3 and 10 steps.</source>
        <translation>シーケンスには 3～10 個のステップが必要です。</translation>
    </message>
    <message>
        <source>The ports must not be in ascending or descending order: a port scan would open the access.</source>
        <translation>ポートを昇順または降順に並べることはできません。ポートスキャンでアクセスが開放されてしまいます。</translation>
    </message>
    <message>
        <source>A duration or a port is out of range.</source>
        <translation>時間またはポートが範囲外です。</translation>
    </message>
    <message>
        <source>Choose a port to open, a program to start, or both.</source>
        <translation>開放するポート、起動するプログラム、またはその両方を選択してください。</translation>
    </message>
    <message>
        <source>The service could not be started.</source>
        <translation>サービスを開始できませんでした。</translation>
    </message>
    <message>
        <source>Another user runs this service.</source>
        <translation>このサービスは別のユーザーが実行しています。</translation>
    </message>
    <message>
        <source>The arguments must be a JSON object.</source>
        <translation>引数は JSON オブジェクトである必要があります。</translation>
    </message>
    <message>
        <source>The caller cannot be identified.</source>
        <translation>呼び出し元を識別できません。</translation>
    </message>
    <message>
        <source>The database could not be modified.</source>
        <translation>データベースを変更できませんでした。</translation>
    </message>
    <message>
        <source>The database is not usable.</source>
        <translation>データベースを使用できません。</translation>
    </message>
    <message>
        <source>The eBPF engine can block a flow, but not send a refusal.</source>
        <translation>eBPF エンジンは通信をブロックできますが、拒否応答は送信できません。</translation>
    </message>
    <message>
        <source>The eBPF engine was not built. Install clang and libbpf, then install the program again.</source>
        <translation>eBPF エンジンがビルドされていません。clang と libbpf をインストールしてから、このプログラムを再インストールしてください。</translation>
    </message>
    <message>
        <source>The measure of the ports is incomplete.</source>
        <translation>ポートの測定が不完全です。</translation>
    </message>
    <message>
        <source>The measure of the ports is not available.</source>
        <translation>ポートの測定を利用できません。</translation>
    </message>
    <message>
        <source>The rules of iptables could not be removed.</source>
        <translation>iptables のルールを削除できませんでした。</translation>
    </message>
    <message>
        <source>This engine cannot be installed automatically.</source>
        <translation>このエンジンは自動インストールできません。</translation>
    </message>
    <message>
        <source>Unknown correction.</source>
        <translation>不明な修正です。</translation>
    </message>
    <message>
        <source>Unknown filtering engine.</source>
        <translation>不明なフィルタリングエンジンです。</translation>
    </message>
</context>
<context>
    <name>netguard::ThreatsPage</name>
    <message>
        <source>Threats</source>
        <translation>脅威</translation>
    </message>
    <message>
        <source>Attacks seen on the network, and known vulnerabilities of the programs that use it. The content of encrypted connections cannot be examined.</source>
        <translation>ネットワーク上で検出された攻撃と、ネットワークを使用するプログラムの既知の脆弱性です。暗号化された接続の内容は検査できません。</translation>
    </message>
    <message>
        <source>Attacks</source>
        <translation>攻撃</translation>
    </message>
    <message>
        <source>Vulnerabilities</source>
        <translation>脆弱性</translation>
    </message>
    <message>
        <source>Severity</source>
        <translation>重大度</translation>
    </message>
    <message>
        <source>Attack</source>
        <translation>攻撃</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>送信元</translation>
    </message>
    <message>
        <source>Target</source>
        <translation>標的</translation>
    </message>
    <message>
        <source>Count</source>
        <translation>回数</translation>
    </message>
    <message>
        <source>Last time</source>
        <translation>最終日時</translation>
    </message>
    <message>
        <source>CVE</source>
        <translation>CVE</translation>
    </message>
    <message>
        <source>No attack detected.</source>
        <translation>攻撃は検出されていません。</translation>
    </message>
    <message>
        <source>Select an attack to read its details.</source>
        <translation>攻撃を選択すると詳細が表示されます。</translation>
    </message>
    <message>
        <source>Block this source for 24 hours</source>
        <translation>この送信元を 24 時間ブロック</translation>
    </message>
    <message>
        <source>Search a CVE or a package</source>
        <translation>CVE またはパッケージを検索</translation>
    </message>
    <message>
        <source>Update now</source>
        <translation>今すぐ更新</translation>
    </message>
    <message>
        <source>Identifier</source>
        <translation>識別子</translation>
    </message>
    <message>
        <source>Package</source>
        <translation>パッケージ</translation>
    </message>
    <message>
        <source>Attackers use it</source>
        <translation>悪用の有無</translation>
    </message>
    <message>
        <source>Listens on a port</source>
        <translation>ポートで待ち受け</translation>
    </message>
    <message>
        <source>Correction</source>
        <translation>修正</translation>
    </message>
    <message>
        <source>Probability</source>
        <translation>確率</translation>
    </message>
    <message>
        <source>Summary</source>
        <translation>概要</translation>
    </message>
    <message>
        <source>No known vulnerability, or no update yet.</source>
        <translation>既知の脆弱性がないか、まだ更新されていません。</translation>
    </message>
    <message>
        <source>Updating…</source>
        <translation>更新中…</translation>
    </message>
    <message>
        <source>The last update failed: %1</source>
        <translation>前回の更新に失敗しました: %1</translation>
    </message>
    <message>
        <source>Last update: %1</source>
        <translation>最終更新: %1</translation>
    </message>
    <message>
        <source>Observed: %1</source>
        <translation>検出内容: %1</translation>
    </message>
    <message>
        <source>Vulnerabilities: %1</source>
        <translation>脆弱性: %1</translation>
    </message>
    <message>
        <source>attackers use them today</source>
        <translation>現在、攻撃者に悪用されています</translation>
    </message>
    <message>
        <source>The source completed a connection, so its address is real.</source>
        <translation>送信元は接続を完了しているため、アドレスは本物です。</translation>
    </message>
    <message>
        <source>The address of the source can be forged. Blocking it can block somebody else.</source>
        <translation>送信元アドレスは偽装の可能性があります。ブロックすると、無関係な相手をブロックするおそれがあります。</translation>
    </message>
    <message>
        <source>The source was blocked automatically.</source>
        <translation>送信元は自動的にブロックされました。</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>はい</translation>
    </message>
    <message>
        <source>No</source>
        <translation>いいえ</translation>
    </message>
    <message>
        <source>None yet</source>
        <translation>まだなし</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>バージョン %1</translation>
    </message>
</context>
<context>
    <name>netguard::TrafficChart</name>
    <message>
        <source>Network traffic of the last two minutes</source>
        <translation>直近 2 分間のネットワークトラフィック</translation>
    </message>
    <message>
        <source>Received: %1, sent: %2</source>
        <translation>受信: %1、送信: %2</translation>
    </message>
    <message>
        <source>Received: %1</source>
        <translation>受信: %1</translation>
    </message>
    <message>
        <source>Sent: %1</source>
        <translation>送信: %1</translation>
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
        <translation>トラフィック</translation>
    </message>
    <message>
        <source>What enters and leaves this computer, accepted or refused.</source>
        <translation>このコンピューターに出入りする通信です。許可されたものと拒否されたものの両方を表示します。</translation>
    </message>
    <message>
        <source>Search an address, a port or a program</source>
        <translation>アドレス、ポート、プログラムを検索</translation>
    </message>
    <message>
        <source>Blocked flows</source>
        <translation>ブロックした通信</translation>
    </message>
    <message>
        <source>Connections in progress</source>
        <translation>現在の接続</translation>
    </message>
    <message>
        <source>Access log</source>
        <translation>アクセスログ</translation>
    </message>
    <message>
        <source>Decide or examine…</source>
        <translation>判断または確認…</translation>
    </message>
    <message>
        <source>Clear the list</source>
        <translation>一覧をクリア</translation>
    </message>
    <message>
        <source>The rules that you created are kept</source>
        <translation>作成したルールは保持されます</translation>
    </message>
    <message>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>プロトコル</translation>
    </message>
    <message>
        <source>Remote computer</source>
        <translation>リモートコンピューター</translation>
    </message>
    <message>
        <source>Service</source>
        <translation>サービス</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>プログラム</translation>
    </message>
    <message>
        <source>Account</source>
        <translation>アカウント</translation>
    </message>
    <message>
        <source>Local address</source>
        <translation>ローカルアドレス</translation>
    </message>
    <message>
        <source>State</source>
        <translation>状態</translation>
    </message>
    <message>
        <source>No connection.</source>
        <translation>接続はありません。</translation>
    </message>
    <message>
        <source>Both directions</source>
        <translation>両方向</translation>
    </message>
    <message>
        <source>Incoming</source>
        <translation>受信</translation>
    </message>
    <message>
        <source>Outgoing</source>
        <translation>送信</translation>
    </message>
    <message>
        <source>Accepted and blocked</source>
        <translation>許可とブロック</translation>
    </message>
    <message>
        <source>Accepted</source>
        <translation>許可済み</translation>
    </message>
    <message>
        <source>Blocked</source>
        <translation>ブロック済み</translation>
    </message>
    <message>
        <source>Export…</source>
        <translation>エクスポート…</translation>
    </message>
    <message>
        <source>Save the displayed lines in a text file</source>
        <translation>表示中の行をテキストファイルに保存</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>日時</translation>
    </message>
    <message>
        <source>Result</source>
        <translation>結果</translation>
    </message>
    <message>
        <source>Source</source>
        <translation>送信元</translation>
    </message>
    <message>
        <source>Destination</source>
        <translation>宛先</translation>
    </message>
    <message>
        <source>No access recorded yet.</source>
        <translation>アクセスはまだ記録されていません。</translation>
    </message>
    <message>
        <source>Older accesses</source>
        <translation>以前のアクセス</translation>
    </message>
    <message>
        <source>Export the access log</source>
        <translation>アクセスログのエクスポート</translation>
    </message>
    <message>
        <source>The file could not be written.</source>
        <translation>ファイルに書き込めませんでした。</translation>
    </message>
</context>
<context>
    <name>netguard::TrayController</name>
    <message>
        <source>Open NetworkGuard Manager</source>
        <translation>NetworkGuard Manager を開く</translation>
    </message>
    <message>
        <source>Traffic and access log</source>
        <translation>トラフィックとアクセスログ</translation>
    </message>
    <message>
        <source>Whitelist and blacklist</source>
        <translation>ホワイトリストとブラックリスト</translation>
    </message>
    <message>
        <source>Threats</source>
        <translation>脅威</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>About</source>
        <translation>情報</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>終了</translation>
    </message>
    <message>
        <source>Disable the firewall…</source>
        <translation>ファイアウォールを無効にする…</translation>
    </message>
    <message>
        <source>Activate the firewall…</source>
        <translation>ファイアウォールを有効にする…</translation>
    </message>
    <message>
        <source>Attack detected: %1</source>
        <translation>攻撃を検出: %1</translation>
    </message>
    <message>
        <source>Source: %1</source>
        <translation>送信元: %1</translation>
    </message>
    <message>
        <source>Incoming flow blocked</source>
        <translation>受信通信をブロックしました</translation>
    </message>
    <message>
        <source>Outgoing flow blocked</source>
        <translation>送信通信をブロックしました</translation>
    </message>
</context>
</TS>
