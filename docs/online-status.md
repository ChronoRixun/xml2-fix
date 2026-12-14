# Online play status

[OpenSpy](https://openspy.net/) shut down on **10 December 2026**. The community service had kept
retail X-Men Legends II online after GameSpy closed. Retail public hosting and the server list
are now unavailable.

**For online co-op, use Legends Classic through Ultimate Legends.** Legends Classic uses Ultimate
Legends' own online service and is unaffected by the OpenSpy shutdown. See [online rooms](online-rooms.md)
and [drop-in](join-in-progress.md).

## Self-hosted OpenSpy for retail XML2

The Fix leaves GameSpy lookups unchanged by default. If you run your own OpenSpy server, set
`[Online] Domain=<host>` in `xml2-fix.ini`. The Fix keeps the hostname prefix and replaces
`gamespy.com` with your domain. Set `[Online] Server=<IPv4>` if you use a single address without
DNS. `Server` takes precedence over `Domain`. See the [OpenSpy self-hosting project](https://github.com/openspy/compose).

The retail game uses `xmenlegpc.available` and `xmenlegpc.master` for availability and host
registration (UDP 27900), `xmenlegpc.ms<N>` for the server list (TCP 28910), and `natneg1` and
`natneg2` for NAT negotiation (UDP 27901). It binds gameplay to its LocalIP on UDP 5165. The PC
server browser has no separate region selection, and the game makes no GameSpy chat-server connection.

Use `[Online] LocalIP=auto` to prefer the PC's default-route address, `first` to keep Windows'
address order, or enter the PC's LAN IPv4 address. Publish the server's ports on a reachable
address. `[Debug] LogNetwork=1` logs the game's network traffic for diagnosis.

Earlier private-stack tests covered hosting and two copies joining a campaign on the same PC.
Retail also has explicit IP and LAN broadcast paths. Those are separate from the public server
list. For current online co-op with matchmaking and private rooms, use Legends Classic.
