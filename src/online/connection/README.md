# Connection

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **connection**

**This folder:** Talking to the online servers: the network connection itself.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ave_rpc_bind.c](ave_rpc_bind.c)

| Function | What it does |
|---|---|
| `Ave_SifBindRpc` | Ave_SifBindRpc: links the game to the network program ("AVE") on the console's second processor (Ave: AVE TCP network module; Sif: processor link (SIF); Rpc: ... |
| `Ave_SifCallRpc` | Ave_SifCallRpc: asks the network program to do one thing and waits for its answer (Ave: AVE TCP network module; Sif: processor link (SIF); Rpc: remote call ... |
| `Ave_SifCallRpcNb` | Ave_SifCallRpcNb: asks the network program to do one thing without waiting for the answer; the game looks for it later |

### [ave_rpc_receive.c](ave_rpc_receive.c)

| Function | What it does |
|---|---|
| `Ave_TcpRecv` | Ave_TcpRecv: takes the bytes that have arrived on one internet connection |

### [ave_rpc_semaphore.c](ave_rpc_semaphore.c)

| Function | What it does |
|---|---|
| `Ave_SifCallRpcSemaWait` | Ave_SifCallRpcSemaWait: waits for a turn with the block of memory the game shares with the network program (Ave: AVE TCP network module; Sif: processor link ... |
| `Ave_SifCallRpcSemaSignal` | Ave_SifCallRpcSemaSignal: gives the turn back, so the next part of the game waiting can go (Ave: AVE TCP network module; Sif: processor link (SIF); Rpc: remote ... |
| `Ave_TcpClose` | Ave_TcpClose: asks the network program to close one internet connection (Ave: AVE TCP network module) |

### [ave_tcp_send.c](ave_tcp_send.c)

| Function | What it does |
|---|---|
| `Ave_TcpSend` | Ave_TcpSend: sends a run of bytes over one internet connection (Ave: AVE TCP network module) |

### [ave_wrap.c](ave_wrap.c)

| Function | What it does |
|---|---|
| `Ave_SifUnBindRpc` | Forgets the RPC binding by clearing Ave_wrap_sif |
| `Ave_SifCallRpcEnd` | Returns 1 when no call to the wrapper is in progress, 0 while one is |
| `Ave_TcpInitialize` | Brings the network interface up: sends ifFlag and ifKind in the first two argument words of the buffer (AVE_FN_TCP_INITIALIZE) |
| `Ave_TcpTerminate` | Takes the network interface down (AVE_FN_TCP_TERMINATE) |
| `Ave_Ifconfig` | Gives the interface its address, netmask and broadcast address (AVE_FN_IFCONFIG) |
| `Ave_Ifdown` | Removes the address of the interface (AVE_FN_IFDOWN) |
| `Ave_SetOpt` | Sets option number option of TCP connection sock to the len bytes at src (AVE_FN_SET_OPT; at most 256 bytes fit) |
| `Ave_TcpOpen` | Opens a TCP connection to address addr, port port (AVE_FN_TCP_OPEN) |
| `Ave_TcpAbort` | Aborts TCP connection sock (AVE_FN_TCP_ABORT) |
| `Ave_TcpDelete` | Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE) |
| `Ave_RouteAdd` | Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0, the default route) |
| `Ave_RouteDel` | Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL) |
| `Ave_PppInit` | Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT) |
| `Ave_PppDisp` | Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP) |
| `Ave_PppStart` | Dials with the connection settings: phyMode, isPppoe and lineMode go in the three argument words; the payload (AveConfigArgs) gets the two modem chat scripts, ... |
| `Ave_PppFinish` | Hangs up the PPP connection (AVE_FN_PPP_FINISH) |
| `Ave_PppSetOption` | Sets PPP option number option to the len bytes at src (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen: option 1 with a 4-byte value) |
| `Ave_NdgInit` | Starts the Ethernet layer of the wrapper (AVE_FN_NDG_INIT) |
| `Ave_NdgDisp` | Stops the Ethernet layer of the wrapper (AVE_FN_NDG_DISP) |
| `Ave_NdgStart` | Starts the Ethernet link in mode phyMode (sent in the first argument word; AVE_FN_NDG_START) |
| `Ave_NdgPolling` | Asks whether the Ethernet link is up (AVE_FN_NDG_POLLING) |
| `Ave_NdgFinish` | Stops the Ethernet link (AVE_FN_NDG_FINISH) |
| `Ave_DhcpInit` | Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT) |
| `Ave_DhcpDisp` | Stops the DHCP client of the wrapper (AVE_FN_DHCP_DISP) |
| `Ave_DhcpTimer` | Returns the state of the DHCP client (AVE_FN_DHCP_TIMER); seen: the connect steps take 3 as address obtained and negative as failed |
| `Ave_DhcpReleaseNb` | When the PlayStation 2 goes online, the network lends it an address (its number on the network) for a while; the service that lends addresses is called DHCP. ... |
| `Ave_DnsDisp` | Stops the resolver (AVE_FN_DNS_DISP) |
| `Ave_DnsGetTicket` | Starts looking up host name name (copied with at most 511 characters and always terminated; AVE_FN_DNS_GET_TICKET) |
| `Ave_DnsReleaseTicket` | Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET) |
| `Ave_DnsLookUp` | Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP); when the result is not negative stores the address found in \*addr |
| `Ave_DgGetDeviceInfo` | Reads device record number selector from the AVE module (AVE_FN_DG_GET_DEVICE_INFO; the game always asks for record 0) and stores its first three words in ... |
| `Ave_DgSelectDevice` | Tells the AVE module to use the device with this id, the one Ave_DgGetDeviceInfo read (AVE_FN_DG_SELECT_DEVICE) |

### [ave_wrap_results.c](ave_wrap_results.c)

| Function | What it does |
|---|---|
| `Ave_GetOpt` | Reads option number option of connection sock (AVE_FN_GET_OPT) |
| `Ave_TcpStat` | Reads the state of connection sock (AVE_FN_TCP_STAT): its state, the room left to send and the bytes waiting to be read, into \*state, \*sendSpace and \*recvLen |
| `Ave_PppStatus` | Reads the dial-up link's state (AVE_FN_PPP_STATUS) into \*out: its phase, speed, error, and the DNS servers it was given |
| `Ave_PppGetUsbDeviceId` | Reads the USB id of the dial-up device (the modem; AVE_FN_PPP_GET_USB_DEVICE_ID) into \*out |
| `Ave_DhcpGetDns` | Reads what DHCP gave for name lookup (AVE_FN_DHCP_GET_DNS): the domain name into domain and the two DNS server addresses into \*primaryDns and \*secondaryDns |
| `Ave_DhcpGetGateway` | Reads the router (gateway) address DHCP gave into \*out (AVE_FN_DHCP_GET_GATEWAY) |
| `Ave_DhcpGetIfInfo` | Reads the address and netmask DHCP gave, and a third word (its caller drops it), into \*address, \*netmask and broadcast (AVE_FN_DHCP_GET_IF_INFO) |
| `Ave_DnsInit` | Starts name lookup with domain name domain (an empty one when NULL) and the DNS servers primaryDns and secondaryDns (AVE_FN_DNS_INIT) |
| `Ave_DgGetDeviceInfoNum` | Asks the AVE module how many network device records it has (AVE_FN_DG_GET_DEVICE_INFO_NUM) and, when the result is not below 0, stores the first word of the ... |
| `Ave_DgGetOption` | Reads the network adapter's option number option (AVE_FN_DG_GET_OPTION) |
| `Ave_DhcpRequestNb` | Starts a DHCP request (asking the network for an address) without waiting for the answer (AVE_FN_DHCP_REQUEST_NB) |

### [byte_swap_buffer.c](byte_swap_buffer.c)

| Function | What it does |
|---|---|
| `swapb` | swapb: turns a run of bytes back to front (the first byte becomes the last) |

### [byte_swap_halfword.c](byte_swap_halfword.c)

| Function | What it does |
|---|---|
| `CngNetSwapByteU16` | CngNetSwapByteU16: turns a two-byte number round |

### [cnlbsh.c](cnlbsh.c)

| Function | What it does |
|---|---|
| `write_col_numeric` | write_col_numeric: writes a number as text with a fixed count of digits, filling with zeros in front (5 digits: "00042") |

### [connect_disconnect_step.c](connect_disconnect_step.c)

| Function | What it does |
|---|---|
| `prot_02` | Connection handler 2, the disconnect: one step a call |
| `InetDisconnectAll` | Takes the network down, one step a call (step and timer belong to the caller) |

### [connection_setup.c](connection_setup.c)

| Function | What it does |
|---|---|
| `InetConnectInitialize` | Clears the connection's state (the first 16 of InetSys's 18 bytes, the game's numbers, the 4,096-byte buffer, the modem status and ConnWork) and marks the ... |
| `LobbyToMcsInitSocket` | Keeps sock, the connection to the lobby server, for the online game session and sets two of its TCP options: 0x2008 to 1 and 0x2001 to 0 (what the two options ... |
| `LobbyToMcsInit` | Gets the online game session ready after the lobby: keeps the number of players (num) and this console's player number (me), the line speed in hundreds of bits ... |
| `InetDnsSetAll` | Starts the name lookup with two name servers: the ones the player set by hand (MyDns1, MyDns2), or else the ones the modem link (PPP) or the cable's DHCP gave |
| `InetConnectStart` | Always answers 1 |

### [cpinet_connect.c](cpinet_connect.c)

| Function | What it does |
|---|---|
| `InetConnectAll` | InetConnectAll: does one small piece of the work of connecting the console to the internet |

### [cpinet_dns_ticket.c](cpinet_dns_ticket.c)

| Function | What it does |
|---|---|
| `CpInetDnsGetTicket` | CpInetDnsGetTicket: starts looking up a server's internet address from its name (a "DNS" lookup) and gives back a ticket number to ask for the answer with ... |
| `CpInetDnsReleaseTicket` | CpInetDnsReleaseTicket: gives a lookup ticket back when the answer has been read or is no longer wanted (CpInet: network layer) |

### [cpinet_http_tables.c](cpinet_http_tables.c)

| Function | What it does |
|---|---|
| `CpInetHttpInitialize` | CpInetHttpInitialize: gets the web-page part of the network layer ready (CpInet: network layer) |

### [cpinet_layers.c](cpinet_layers.c)

| Function | What it does |
|---|---|
| `CpInetPppFinish` | Ends the dial-up connection and marks the connection as stopping |
| `CpInetPppCleanup` | Lets go of the dial-up part and notes it as no longer started |
| `CpInetNdgInitialize` | Starts the network cable's layer and notes it as started |
| `CpInetNdgPolling` | Asks the network cable's layer whether the link is up yet; not 0 is up |
| `CpInetNdgFinish` | Stops the network cable's link and marks the connection as stopping |
| `CpInetNdgCleanup` | Lets go of the network cable's layer and notes it as no longer started |
| `CpInetDhcpInitialize` | Starts the DHCP part and notes it as started |
| `CpInetDhcpRequestNb` | Asks the network for an address for this console without waiting for the answer ("Nb", non-blocking: the game goes on and looks for the answer later) |
| `CpInetDhcpGetGateway` | Reads the gateway address DHCP gave (the machine that links the home network to the internet) into \*out |
| `CpInetTcpDelayCloseReset` | Sets the count of TCP connections closing after a delay back to 0 |

### [cpinet_ndg_up.c](cpinet_ndg_up.c)

| Function | What it does |
|---|---|
| `CpInetNdgIfUp` | CpInetNdgIfUp: notes that the network cable connection has come up (CpInet: network layer; Ndg: Ethernet (NDG)) |

### [cpinet_own.c](cpinet_own.c)

| Function | What it does |
|---|---|
| `CpInetTcpAbort` | CpInetTcpAbort: cuts one internet connection off at once, without the polite goodbye a normal close sends (CpInet: network layer) |
| `CpInetTcpDelete` | CpInetTcpDelete: frees an internet connection's slot after it has been closed (CpInet: network layer) |
| `http_wait_thread` | http_wait_thread: the web page fetcher's short rest between two looks at the network (64 ticks of the alarm clock), so the rest of the game can run |
| `CpInetHttpSignalThread` | CpInetHttpSignalThread: despite the name, it only waits: 64 ticks (lines the TV draws), so the web page fetcher's own job gets a turn while this one sleeps ... |

### [cpinet_sleep.c](cpinet_sleep.c)

| Function | What it does |
|---|---|
| `al_cbfunc` | al_cbfunc: the alarm that ends a wait started by CpInetDelayThread, below |
| `CpInetDelayThread` | CpInetDelayThread: makes the network code wait for a short time without holding the rest of the game up (CpInet: network layer) |

### [cpinet_startup.c](cpinet_startup.c)

| Function | What it does |
|---|---|
| `CpInetInitialize` | CpInetInitialize: gets the network layer ready before the console goes online (CpInet: network layer) |

### [cpinet_tcp_and_ppp.c](cpinet_tcp_and_ppp.c)

| Function | What it does |
|---|---|
| `CpInetTcpInitialize` | Brings the network up for the adapter in use: its type (NET_DEV_\*: a modem or another dial-up device, or an Ethernet adapter) and its driver pick the pair of ... |
| `CpInetPppInitialize` | Starts the dial-up (PPP) module and notes that it is started |
| `CpInetTcpGetOption` | Reads two options of connection sock (AVE options 0x2008 and 0x2001, 4 bytes each) into buf; answers the first error, else the second read's result |
| `CpInetTcpSetOption` | Sets the same two options of connection sock from buf; answers the first error, else the second write's result |
| `CpInetTcpGetStatus` | Asks the IOP for connection sock's state, with the room left to send and the bytes waiting (in st[2] and st[3]) |
| `CpInetPppGetStatus` | Reads the dial-up link's state into o: its addresses, its phase (0 to 9; any other code becomes 8), its speed and its error (0 to 13; any other code becomes 11) |

### [cpinet_tcp_close.c](cpinet_tcp_close.c)

| Function | What it does |
|---|---|
| `CpInetTcpClose` | CpInetTcpClose: closes one internet connection (CpInet: network layer) |

### [cpinet_tcp_receive.c](cpinet_tcp_receive.c)

| Function | What it does |
|---|---|
| `CpInetTcpRecv` | CpInetTcpRecv: takes the bytes that have arrived on one internet connection |

### [device_and_session_start.c](device_and_session_start.c)

| Function | What it does |
|---|---|
| `DeviceModuleInitialize_blocking` | DeviceModuleInitialize_blocking: gets the network devices ready when the online side starts |
| `CngNetMcsP2PInit` | CngNetMcsP2PInit: gets the link between the players' consoles ready for a new online game: three empty message stores of 8 KB each (received, to send, and ... |
| `CngSessionStart_online` | CngSessionStart_online: starts the online game's session once the lobby server has put the players together (Cng: in-game network library) |

### [ipstr.c](ipstr.c)

| Function | What it does |
|---|---|
| `parse_ipv4_string` | parse_ipv4_string: turns an internet address written as text, such as "192.168.0.1", into one four-byte number |

### [mcs_session_attend.c](mcs_session_attend.c)

| Function | What it does |
|---|---|
| `mcsls_r0_init` | Moves the session on to waiting for the players to attend (status 1, MCSLS_ST_WAIT_ATTEND) |
| `mcsls_r0_wait_attend` | Waits for every player to attend: sends this console's attend mark (sync flag 0) on its first poll and then every 30th (step 0 runs on into step 1), until ... |
| `mcsls_r0_pingpong` | Sends eight rounds of pings, one round at a time, each when every player still in has answered the last |

### [mcs_session_drop.c](mcs_session_drop.c)

| Function | What it does |
|---|---|
| `mcsls_syssend_command_drop2` | mcsls_syssend_command_drop2: tells this console's own game that a player has dropped out of the online game |
| `mcsls_get_error_code` | mcsls_get_error_code: gives the number of the error that ended the online game, for the error screen and the game's report to the lobby (record_battle_result) ... |
| `mcsls_critical_error` | mcsls_critical_error: records a serious error that ends the online game, such as a broken message (mcsls: keeping online players in step) |
| `CCnNetMsg_CnShareMSGDAT` | CCnNetMsg_CnShareMSGDAT: copies a message list's 20-byte notes (where it is and how far it has been read), not the messages themselves |
| `CCnNetMsg_Construct` | CCnNetMsg_Construct: makes a second set of notes for a message list, so a reader can look ahead without moving the original's place (CCnNetMsg: in-game network ... |

### [mcs_session_start.c](mcs_session_start.c)

| Function | What it does |
|---|---|
| `mcsls_r0_wait_start` | The session's start: once the start hold is let go (mcsls_run_game_move, right after mcsls_init), tells the others once (sync flag 2), then waits until every ... |
| `mcsls_r0_start_init` | Marks the session as past its start and moves it to status 5 (the game is running) |
| `mcsls_r0_game_move` | Sends the queued game messages, at most every fifteenth of a second; when the send window has no room it tries again the next frame |
| `mcsls_app_push_is_ready` | Says whether the send queue has room for n more bytes of game messages (during a game, also no more than 200 bytes waiting) |
| `mcsls_app_push` | Adds a game message (n bytes) to the send queue, behind a 2-byte head with our player number (top 4 bits) and its length; a full queue is error 5 (the ... |
| `mcsls_app_que_send` | Moves waiting game messages into one packet (200 bytes at most) and sends it, when the sending budget, the server connection's buffer and our own receive queue ... |
| `mcsls_app_que_recv_is_stock` | Says whether any live player has packets waiting in their receive queue |
| `mcsls_calc_master_id` | Finds the master player: the first one still in the game |
| `mcsls_app_que_recv_rot` | Hands each player's next waiting packet on to the game's receive queue, joining the pieces of a long message, and lets a player who left go once their last ... |
| `mcsls_app_pull` | Takes the next game message from the game's receive queue: \*data points at it inside the queue and \*tag gets its 4-bit tag (the sender's player number) |
| `mcsls_app_purge` | Removes the game messages already read from the receive queue and moves what is left to the front |
| `mcsls_r0_user_drop` | The handler for a player dropping out: does nothing |
| `mcsls_r0_error` | The handler for an error: does nothing |
| `mcsls_r0_close` | The handler for closing the session: does nothing |
| `mcsls_send` | Sends what is waiting for the server, as many whole packets as mcsls_send_size_get allows; first a keep-alive packet (kind 0xF0) when nothing has gone out for ... |
| `mcsls_recv` | Reads what came in from the server and sorts it |

### [mcs_session_state.c](mcs_session_state.c)

| Function | What it does |
|---|---|
| `mcsls_set_status` | mcsls_set_status: moves the online game's session to a new state (connecting, running, error...) and starts that state from its first step: the step, the ... |
| `mcsls_set_error` | mcsls_set_error: records what went wrong with the online game and puts the session in its error state (mcsls: keeping online players in step) |
| `mcsls_send_size_get` | mcsls_send_size_get: works out how much of the waiting data can be sent to the other players right now (mcsls: keeping online players in step) |

### [mcs_session_sync.c](mcs_session_sync.c)

| Function | What it does |
|---|---|
| `mcsls_check_syncflag` | Answers 1 when every player still in the session has sent sync flag `flag`, else 0 |
| `mcsls_send_command_syncfrag` | Tells the other players this console has reached sync point `flag` (command 3, tag 0x90 and our player number) and marks the flag as sent for our own player; ... |
| `mcsls_send_command_ping` | Sends a ping (command 7, tag 0x20 and our player number) with its number id and the session's clock (mcsls_w.time), and keeps id to match the answer |
| `mcsls_send_command_app_data` | Sends n bytes of game data with its tag to the other players, and also puts a copy in our own player's queue of received data, so this console reads its own ... |

### [mcs_session_update.c](mcs_session_update.c)

| Function | What it does |
|---|---|
| `CCnNetMsgBob_CnReadU16` | Reads a 16-bit value from a byte-swapped message (its bytes in the other order) |
| `CCnNetMsgBob_CnReadU8` | Reads one byte from a byte-swapped message |
| `mcsls_get_execute_state` | Answers 1 while the session is still starting up, 0 once the game runs |
| `mcsls_run_game_move` | Lets the session start: clears the hold that mcsls_r0_wait_start waits on |
| `mcsls_preinit` | Readies the session before it starts; it does nothing |
| `mcsls_move` | One frame of the session, run each frame of an online game (CngNetMcsP2PPoll): moves the clock on, takes in what came, runs the current state's step, sends, ... |
| `mcsls_init` | Sets the mcs session up over the network link sock for num players (this console is me): every state cleared, every player marked as still in the game, the ... |

### [message_buffer_append.c](message_buffer_append.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_Write` | CngNet_MSG_Write: adds bytes to the end of a network message that is being built (CngNet: in-game network library) |

### [message_buffer_big_endian.c](message_buffer_big_endian.c)

| Function | What it does |
|---|---|
| `CngNet_MSGBOB_ReadU16` | CngNet_MSGBOB_ReadU16: reads the next two-byte number from a network message ("BOB": byte order big, the network's order) |

### [message_buffer_float.c](message_buffer_float.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_WriteFloat32` | CngNet_MSG_WriteFloat32: adds a number with a decimal point (a "float", four bytes) to a network message being built (CngNet: in-game network library) |
| `CngNet_MSG_ReadFloat32` | CngNet_MSG_ReadFloat32: reads the next number with a decimal point (four bytes) from a network message (CngNet: in-game network library) |

### [message_buffer_read_write.c](message_buffer_read_write.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_Read` | CngNet_MSG_Read: reads the next bytes from a network message (CngNet: in-game network library) |
| `CngNet_MSG_ReadTop` | CngNet_MSG_ReadTop: goes back to the start of a network message, so it can be read again from the beginning (CngNet: in-game network library) |
| `CngNet_MSG_WriteU8` | CngNet_MSG_WriteU8: adds a one-byte number to a network message being built |
| `CngNet_MSG_ReadU8` | CngNet_MSG_ReadU8: reads the next one-byte number from a network message |
| `CngNet_MSG_ReadU32` | CngNet_MSG_ReadU32: reads the next four-byte number from a network message, bytes in the PlayStation 2's own order |
| `CngNet_MSG_WriteU16` | CngNet_MSG_WriteU16: adds a two-byte number to a network message being built, bytes in the PlayStation 2's own order |
| `CngNet_MSG_ReadU16` | CngNet_MSG_ReadU16: reads the next two-byte number from a network message, bytes in the PlayStation 2's own order |

### [net_connection.c](net_connection.c)

| Function | What it does |
|---|---|
| `InetDnsCacheInitialize` | Empties the cache of the last eight host names InetDnsGetIPAddress looked up |
| `InetDnsGetIPAddress` | Resolves name to an address, a step a call: a dotted address or one of the last eight looked up at once, else a DNS query |
| `_device_check` | Checks the network adapter each frame of connecting |
| `InetConnectAllCore` | Logs (InetDbgPrint, compiled out) and runs the connection handler for \*handler (NET_HANDLER_\*: prot_00 to prot_02), passing it the connection's step, ... |
| `prot_00` | One frame of the dial-up (PPP) connection, by a modem or PPPoE on an Ethernet adapter |
| `prot_01` | One frame of the Ethernet connection, with a fixed address or by DHCP. Starts the network code and the Ethernet link, sets the address (fixed) or waits for ... |

### [net_devices.c](net_devices.c)

| Function | What it does |
|---|---|
| `DeviceGetOptionalStatus` | Tells the lobby about the device in use, at login (LobbyLogin_RunStep): its maker and product numbers, whether the USB keyboard is ready (1) or not (0), and ... |
| `DeviceSelectInitialize` | Clears the list of devices when none is in use, so the next DeviceUpdateStatus reads them again: the first 32 bytes of the list become 255 and both counts -1 ... |
| `DeviceRollbackDriver` | Takes the Ethernet driver in use back out, when the connection is closed (shutdown_net_interface) or from CnInetNetworkAveTcpPoll, and notes that it did ... |

### [net_if.c](net_if.c)

| Function | What it does |
|---|---|
| `CpInetTcpOpen` | Opens a TCP connection to dest's address and port |
| `CpInetPppSetOption` | Sets the dial-up connection's option 1 (4 bytes) from \*src; the dial-up passes 10 |
| `CpInetPppGetUsbDeviceID` | Answers the USB modem's device number from AVE, or -1 when AVE cannot give one |
| `CpInetNdgSetConfig` | Sets the console's network address and netmask (which addresses count as the same network) from the pair in addrMask, with a broadcast address (the address ... |
| `CpInetNdgGetStatus` | Reads the cable connection's status (AVE's interface option 8, 4 bytes) into buf |
| `CpInetDhcpGetIfInfo` | Reads the address and netmask DHCP gave the console into the pair in addrMask; the third value AVE gives (a broadcast address) is dropped |
| `CpInetDhcpGetDns` | Reads the name servers DHCP gave (the computers that turn a name, such as a web site's, into the number needed to reach it): the network's own name into domain ... |
| `CpInetDhcpReleaseNb` | Hands back the address the network lent the console |
| `CpInetDevSelect` | Tells AVE to use the network device with this number |
| `CpInetPppIfUp` | Notes the dial-up connection as up, with no problem |

### [net_interface_ave.c](net_interface_ave.c)

| Function | What it does |
|---|---|
| `CpInetTerminate` | Shuts the network layer down when the game leaves online play: clears the kept device change, marks the connection down, turns problem checks back on and drops ... |
| `common_error` | Passes AVE's answer through unchanged; the CpInet calls hand AVE's answer back through it |
| `CpInetTcpNbCallEnd` | Answers nonzero when AVE has no request still running on the IOP, so CpInetInterfaceProblem never waits on a busy driver |
| `CpInetInterfaceProblemEnable` | Turns CpInetInterfaceProblem's checks on (enable nonzero) or off |
| `CpInetInterfaceProblem` | Checks that the connection still works and answers its problem code (0 for none, else NET_IF_ERR_\*) |
| `CpInetTcpTerminate` | Stops AVE's network part when the game disconnects, marks it not started and the connection down, and forgets any kept problem |
| `CpInetTcpSend` | Sends len bytes of data on AVE connection sock |
| `CpInetDnsInitialize` | Starts AVE's name lookup with the network's domain name and two DNS servers (number addresses), and marks DNS started |
| `CpInetDnsDispose` | Stops AVE's name lookup when the game disconnects or the disc check ends, and marks DNS not started |
| `CpInetDnsLookUp` | Asks whether lookup id has its answer yet; when it has, the address is in \*addr |
| `CpInetPppGetDns` | Reads the dial-up link's details (Ave_PppStatus) into out[0] to out[5]: the console's address, a second word of the same size, the two DNS servers and two more ... |
| `CpInetPppGetATScript` | Gives the two modem scripts for a device (the second is always empty) |
| `CpInetPppIfDown` | Marks the dial-up connection closed when the game hangs up: clears the "connected" flag and sets the status to NET_IF_CLOSED. Answers 0 |
| `CpInetNdgStart` | Starts the Ethernet link in link mode phyMode (the cable's speed setting) and marks the connection as connecting |
| `CpInetNdgIfDown` | Closes the Ethernet connection when the game disconnects: clears the console's address (Ave_Ifdown), clears the "connected" flag and marks it closed |
| `CpInetRouteAdd` | Adds a route to dest through gateway (the connection steps pass 0, every address, and the gateway the router gave) and marks the route set |
| `CpInetRouteDel` | Deletes the route to dest through gateway when the game disconnects, and marks the route not set |
| `CpInetDhcpDispose` | Stops AVE's DHCP part (the one that asks the router for an address) and marks it not started |
| `CpInetDhcpTimer` | Answers AVE's DHCP state: negative on a failure, 3 once the router has given an address (the cable connection steps wait for 3) |
| `CpInetDevChanged` | Checks for a device change (AVE has a new device record: a cable or adaptor plugged in or out) |
| `CpInetDevGetStatus` | Forgets the kept device change and reads AVE's device record (Ave_DgGetDeviceInfo): the device's id goes in deviceId; the other two words are not kept |
| `wait_http_static_sema` | Takes the socket layer's lock (a semaphore: only one job at a time may hold it), waiting if another job has it |
| `signal_http_static_sema` | Gives the socket layer's lock back so a waiting job can take it |
| `CpInetInterfaceGetStatus` | Answers the connection's status (down, started, connecting, connected, closed or stopping: NET_IF_\*); the connection steps read it while they connect and ... |
| `CpInetGetStatus` | Answers the connection's kept problem code (0 when there is none); the screens that watch the connection read it to show "connection lost". ... |

### [net_path_and_log.c](net_path_and_log.c)

| Function | What it does |
|---|---|
| `SlashToBackslash` | SlashToBackslash: changes every "/" in a file's path into "\", the form the console's disc code wants |
| `InetDbgPrint` | InetDbgPrint: does nothing |

### [net_sockets.c](net_sockets.c)

| Function | What it does |
|---|---|
| `sceNetGlueHtons` | sceNetGlueHtons: turns a two-byte number round for the network (the internet's standard "htons") |
| `sceNetGlueInetAton` | sceNetGlueInetAton: turns an internet address written as text ("192.168.0.1") into the four-byte number the network code uses (the internet's standard ... |

### [net_sockets_bsd.c](net_sockets_bsd.c)

| Function | What it does |
|---|---|
| `ipaddr_from_string` | Turns an address written as four numbers with dots ("192.168.0.1") into one 32-bit number, the four numbers in the order the network sends them |
| `sceNetGlueInetAddr` | The number address of host: read directly when host is written as numbers with dots, else looked up by DNS (sceNetGlueGethostbyname) |
| `CpInetHttpResolvCacheInitialize` | Empties the cache of the last eight names looked up (2,464 bytes: eight slots of 308), holding the socket lock |
| `__sceNetGlueErrnoLoc` | Gives where the last socket error number is kept, so Sony's and RSA's libraries can read why a call failed |
| `__sceNetGlueHErrnoLoc` | Gives where the last name lookup's error number is kept |
| `sceNetGlueAbortResolver` | Does nothing and answers -1: stopping a name lookup this way is not supported (sceNetGlueAbort does it) |
| `sceNetGlueThreadInit` | Does nothing and answers 0: these sockets need no set-up per job |
| `sceNetGlueThreadTerminate` | Does nothing and answers 0 |
| `sceNetGlueAbort` | Asks socket fd to stop: its next wait in sceNetGlueConnect, sceNetGlueRecv or sceNetGlueGethostbyname gives up with the error "connection aborted". Sony's web ... |
| `sceNetGlueSocket` | Opens a socket: takes the first free one of the three slots and marks it opened |
| `sceNetGlueConnect` | Connects socket fd to the computer at addr (its address and port, the numbered door on that computer): opens an AVE connection and polls it while AVE says it ... |
| `sceNetGlueGethostbyname` | Looks the server name up and answers its address record (a "hostent", the form Sony's library reads), or NULL with the lookup error set |
| `sceNetGlueRecv` | Receives up to len bytes from socket fd into buf |
| `sceNetGlueSend` | Sends len bytes from data on socket fd |
| `sceNetGlueShutdown` | Closes socket fd: a slot that never connected is just freed; a connected one has its AVE connection stopped and deleted first |

### [netdev_dial_parameter.c](netdev_dial_parameter.c)

| Function | What it does |
|---|---|
| `_reset_dialtype` | _reset_dialtype: after a telephone modem call has failed, switches to the other way of dialling (tones or pulses) for one more try |

### [netdev_dial_type.c](netdev_dial_type.c)

| Function | What it does |
|---|---|
| `_decide_dialtype` | _decide_dialtype: remembers which way of dialling worked |

### [netdev_load_driver.c](netdev_load_driver.c)

| Function | What it does |
|---|---|
| `DeviceLoadDriver2` | DeviceLoadDriver2: loads the driver program for the network device the player's console uses |

### [netdev_load_selected_driver.c](netdev_load_selected_driver.c)

| Function | What it does |
|---|---|
| `DeviceLoadDriver` | DeviceLoadDriver: loads the driver programs the player's network device needs, before connecting |

### [netdev_ppp_recognition.c](netdev_ppp_recognition.c)

| Function | What it does |
|---|---|
| `_reset_recognize` | _reset_recognize: after a telephone modem log-in has failed, moves on to the next way of proving who the player is to the internet provider |

### [netdev_rpc_init.c](netdev_rpc_init.c)

| Function | What it does |
|---|---|
| `DeviceUpdateStatus` | DeviceUpdateStatus: looks again at which USB network devices are plugged in, in case the player has plugged one in or pulled one out |
| `bind_rpc_blocking` | bind_rpc_blocking: links the game to a helper program on the console's second processor, trying again and again until that program is there |
| `rpc_initialize` | rpc_initialize: gets the network layer ready (CpInetInitialize), which talks to the network helper program by remote calls (RPC: asking a program on the ... |

### [netdev_search_module.c](netdev_search_module.c)

| Function | What it does |
|---|---|
| `search_sif_call_rpc` | search_sif_call_rpc: sends a command to the small program on the console's second processor that looks for USB network devices (sif: processor link (SIF); rpc: ... |
| `set_device_no` | set_device_no: works out what a plugged-in USB network device is |

### [netppp.c](netppp.c)

| Function | What it does |
|---|---|
| `CpInetPppStart` | Starts a dial-up connection: copies the player's dial-up settings in arg (whether it is PPPoE, the line, the modem's dialling scripts, the login name and ... |

### [netstate.c](netstate.c)

| Function | What it does |
|---|---|
| `CpInetTcpConnected` | CpInetTcpConnected: says whether the console is connected to the network right now (CpInet: network layer) |

### [network_modules.c](network_modules.c)

| Function | What it does |
|---|---|
| `module_unload_00232D00` | Stops module id on the IOP, then unloads it, trying each step again until it works |
| `module_load_00232F60` | Loads the module in file path, with len bytes of args for it; with result given it also starts it and keeps its start answer there |
| `module_loadhigh` | Loads and starts the module in file path through the high-memory loader (gHighLoaderPath), passing the path and its len bytes of args in one buffer of 251 ... |

### [network_wrapper_short_f2.c](network_wrapper_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flush_dma_and_frames` | flush_dma_and_frames: lets the graphics hardware finish and then forgets every picture in video memory (dma: DMA copy) |

### [online_library_address.c](online_library_address.c)

| Function | What it does |
|---|---|
| `CpInetSetLocalIpAddr` | Keeps this console's own IP address (a) |
| `CnInetNetworkAveTcpEnvSet` | Sets the step CnInetNetworkAveTcpPoll runs next (2 goes straight to watching the link, 5 closes) |
| `CnInetNetworkAveTcpPoll` | Runs one step of the network connection and answers the step it is now on |
| `CngNetPS2ModuleBootInitialize` | Loads the network modules (the programs that drive the network hardware) and reads the list of network devices, waiting for each step ... |
| `InetSramInitialize` | Clears the online library's device table and the player's connection settings: the device, the server's name, address and port, the dial-up number and login, ... |

### [online_library_start.c](online_library_start.c)

| Function | What it does |
|---|---|
| `CnInetNetworkInitialize_online` | CnInetNetworkInitialize_online: switches the game's online library on, as play goes online (CnInet: in-game network) |

### [online_library_start_stop.c](online_library_start_stop.c)

| Function | What it does |
|---|---|
| `CnInetNetworkCleanup_online` | CnInetNetworkCleanup_online: switches the game's online library off, as play leaves online (CnInet: in-game network) |
| `CnInetNetworkStatusCheck` | CnInetNetworkStatusCheck: asks how the online connection is doing (CnInet: in-game network) |
| `CngNet_MSG_Init` | CngNet_MSG_Init: gets a network message ready: points it at the memory it will be built in and empties it (CngNet: in-game network library) |
| `CngNet_MSG_Clear` | CngNet_MSG_Clear: empties a network message: nothing written, nothing read (CngNet: in-game network library) |
| `CngNet_MSG_GetReadSize` | CngNet_MSG_GetReadSize: says how many bytes of a network message have been written but not yet read (CngNet: in-game network library) |

### [p2p_poll_f2.c](p2p_poll_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CngNetMcsP2PPoll` | CngNetMcsP2PPoll: keeps an online game's link between the players' consoles going, once a frame |

### [packet_queue_commands.c](packet_queue_commands.c)

| Function | What it does |
|---|---|
| `AQGetFreeNode` | Answers the first free node in the list's pool (0 when all are in use; bit 0x20 of a node's flag marks it in use) |
| `CngNetAQdataToObj` | Reads one received command from the message m and puts it at the end of list a, or list b when bit 7 of mode is set |
| `CngNetAQcommandExec` | Takes the next command that is due from list a, or list b when bit 7 of mode is set, and answers it (0 when none is due by now) |
| `AQListHasRoom` | Answers 1 while the list that flag's bit 7 picks has room for another command, else 0 |
| `CngNetAQcommandSort` | Puts a command list in order of time stamp, earliest first: makes a list of its nodes (at most 256), sorts that and links the nodes again in the new order |
| `MakePointerList` | Copies the list's nodes, in chain order, into v, for the sort |
| `UpdateAQcommandList` | Links the list's nodes again in v's order: the first is the head, the last the tail, each linked to its neighbours |
| `AQQuickSort` | Sorts n command nodes by time stamp, earliest first (a quick sort: split the list around a middle value, then sort each side the same way) |
| `AQQuickSortSub` | Sorts v[lo] to v[hi] by time stamp around the middle node's time: moves the earlier ones left and the later ones right, then sorts each side the same way |

### [packet_queue_send_receive.c](packet_queue_send_receive.c)

| Function | What it does |
|---|---|
| `CngNetAQPacketSend` | Builds the queued commands into one packet |
| `CngNetAQImageTrans` | Copies the packet just built (the send buffer, up to its end) into the outgoing message |
| `CngNetAQPacketReceive` | Receives one message from the session and answers what came: 0 nothing; 1 game data (added to the receive message); 4 a player left (their id kept in ... |
| `CngNetAQDataSearch` | Answers where the unread part of the receive message starts, or 0 when it is all read |
| `CngNetAQDataTrans2Work` | Reads one received command from the queue's message into list b of w when mode's top bit is set, else list a |
| `CngReceiveBuffAdjust` | Moves the unread bytes of a receive message to the start of its buffer, making room for the next message |
| `CngNetAQIsHost` | Answers whether this console hosts the online game (CngIsHost) |
| `CngNetAQConnectIdGet` | Answers this console's number in the session (CngGetConnectID) |
| `CngNetAQJoinNumGet` | Answers how many players have joined the session |
| `CngNetAQBuffCheck` | Answers how much room is left in the buffer of commands to send, from 0 (full) to 5 (empty) |
| `CngNetAQBuffInit` | Sets up the buffer of commands to send (size bytes at buf, each command esize bytes) and clears it |
| `CngNetAQSendBuffInit` | Sets up the send buffer (size bytes at buf, where packets are built) and clears it |
| `CngNetAQHostIPSet` | Sets the host's address (its IP, as text) to connect to, when one is given |
| `CngNetAQDropOutSet` | Sets how many polls may pass without a send before CngNetAQPacketReceive reports the link as dropped (n), and restarts that count |
| `CngNetAQNetTimeGet` | Answers the session's clock in milliseconds (its seconds times 1,000) |
| `CngNetAQDisconnectUserIDGet` | Answers the id of the player who last left the session |

### [packet_queue_session.c](packet_queue_session.c)

| Function | What it does |
|---|---|
| `CngNetAQSendBuffReset` | CngNetAQSendBuffReset: empties the store of data waiting to be sent to the other players, ready for the next frame's data |
| `CngNetAQSessionInit_online` | CngNetAQSessionInit_online: starts the online game's session, the link between the players' consoles (Cng: in-game network library; AQ: online packet queue) |
| `CngNetAQSessionExit` | CngNetAQSessionExit: leaves the game's session (Cng: in-game network library; AQ: online packet queue) |
| `CngNetAQSessionExit_online` | CngNetAQSessionExit_online: leaves the online game's session and switches off the code that runs it (Cng: in-game network library; AQ: online packet queue) |
| `CngNetAQSessionWait` | CngNetAQSessionWait: asks whether the online game's session is up and running; it does not wait, despite its name (Cng: in-game network library; AQ: online ... |
| `CngNetAQSessionCheck` | CngNetAQSessionCheck: asks the same question as CngNetAQSessionWait (is the session running?) and gives the same answer (Cng: in-game network library; AQ: ... |
| `CngNetAQPoll` | Does one frame's work of the online game's session, and adds one to the count of frames since our data last went out (dropPolls) |

### [packet_queue_swap.c](packet_queue_swap.c)

| Function | What it does |
|---|---|
| `AQSwap` | AQSwap: swaps two entries of the list of network packets waiting to be sent (AQ: online packet queue) |

### [saved_options_copy_f2.c](saved_options_copy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `copy_saved_option_bytes` | copy_saved_option_bytes: copies the player's 16 saved option settings (one byte each) to where the caller wants them |

### [session_exit_f1.c](session_exit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CngExitSession` | CngExitSession: does nothing (Cng: in-game network library) |
| `CngExitSession_online` | CngExitSession_online: switches the game's online library off as play leaves online (Cng: in-game network library) |
| `CngNetMcsP2PPoll` | CngNetMcsP2PPoll: keeps an online game's link between the players' consoles going, once a frame |

### [session_getters.c](session_getters.c)

| Function | What it does |
|---|---|
| `CngIsHost` | Answers whether this console hosts the online game (s->isHost) |
| `CngGetConnectID` | Answers this console's number in the session (s->me) |
| `CngGetSessionInfo` | Answers where the session's join count is (s->num), for CngNetAQJoinNumGet |
| `CngHostIPSet` | Copies the host's address (its IP, as text) into the session |
| `CngSessionTimeGet` | Answers the session's clock in seconds (s->elapsed) |
| `CngNetAQInit` | Sets the command queue q up: its receive and send messages (8,192 bytes each, in aq_receive_buff and aq_send_buff; the queue itself is its receive message, its ... |
| `CngNetAQDataPut` | Adds one command (a message to the other players) to the queue of commands to send: copies pkt into the next slot (each slot is q->esize bytes) and marks it ... |
| `CngNetAQPacketMake` | Builds the packet to send from the queued commands, each rounded up to 4 bytes |
| `CngNetTimeGet` | Answers the seconds since its first call, from the console's timer 1 |

### [session_message_seek.c](session_message_seek.c)

| Function | What it does |
|---|---|
| `CCnNetMsg_CnReadSeek` | CCnNetMsg_CnReadSeek: skips part of a network message that is being read |

### [session_message_setup.c](session_message_setup.c)

| Function | What it does |
|---|---|
| `tmplCCnNetMsg_CnClear` | tmplCCnNetMsg_CnClear: gets a network message ready to be written |

### [session_message_write.c](session_message_write.c)

| Function | What it does |
|---|---|
| `CCnNetMsg_CnWrite` | CCnNetMsg_CnWrite: adds data to the end of a message |

### [session_messages.c](session_messages.c)

| Function | What it does |
|---|---|
| `CnInetStreamRecv` | Receives up to 900 bytes from the socket into the message, no more than it has room for, and answers the byte count (below 0 for a socket error) |
| `CnInetMcsInitialize` | Remembers the session's socket and empties its 1,024-byte receive buffer |
| `CnInetMcsReceive` | Takes every whole packet that has come in from the server into out (at most max bytes): a type-1 packet (12 bytes or more) gets a 2-byte front (its length and ... |
| `CnInetCheckMcsPacket2` | Looks at the first packet waiting in the receive buffer without taking it, and sets len to its size in bytes |
| `CCnNetMsg_CnGetReadSize` | Answers how many unread bytes a message holds |
| `CCnNetMsg_CnGetMsgSize` | Answers how many bytes have been written into a message |
| `CCnNetMsg_CnGetBuffSizeLeft` | Answers how many more bytes fit in a message |
| `CCnNetMsg_CnGetReadTopPtr` | Answers the place of a message's next unread byte |
| `CCnNetMsgBob_Construct` | Copies a message's 20-byte header (its buffer, sizes and read place) into another, so the copy can read ahead without moving the first one |
| `CCnNetMsgBob_CnGetReadSize` | Answers how many unread bytes a header copy (CCnNetMsgBob_Construct) still has |
| `CCnNetMsg_CnReadTop` | Moves a message's read place back to its start and clears its extra word |
| `CCnNetMsg_CnClear` | Empties a message and clears its extra word |
| `CCnNetMsg_CnRead` | Copies the next n bytes of a message into dst and moves the read place on |
| `CCnNetMsg_CnWriteU16` | Adds a 2-byte number to the end of a message |
| `CCnNetMsg_CnWriteU8` | Adds one byte to the end of a message |
| `CCnNetMsg_CnWriteNetTime` | Adds the network time (a 4-byte decimal number, the session's shared clock) to a message |
| `CCnNetMsg_CnReadU16` | Reads the next 2-byte number from a message |
| `CCnNetMsg_CnReadU8` | Reads the next byte from a message |
| `CCnNetMsg_CnReadNetTime` | Reads the network time (a 4-byte decimal number) from a message |
| `CCnNetMsg_CnPurgeData` | Drops the first n bytes of a message (all it has read when n is 0 or less) and moves the rest to the front; a message with nothing left is emptied |
| `CpInetTcpSelect2` | Answers 1 when the socket is ready for kind: 0 connected, 2 something to read, 3 room to send (kind 1 never is) |

### [session_state_get.c](session_state_get.c)

| Function | What it does |
|---|---|
| `CngSessionStatGet` | CngSessionStatGet: asks how the online game session is doing |

### [session_traffic.c](session_traffic.c)

| Function | What it does |
|---|---|
| `CngGetTrafficLevel` | CngGetTrafficLevel: says whether the online game can send more data right now (Cng: in-game network library) |
| `CngSendMsg` | CngSendMsg: puts a message in the line of data waiting to be sent to the other players (Cng: in-game network library) |
| `CngRecvMsg` | CngRecvMsg: takes the next message that has arrived from the other players |

Made by `tools/signs.py`.
