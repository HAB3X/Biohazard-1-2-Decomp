# Connection

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **connection**

**This folder:** Talking to the online servers: the network connection itself.

## How it works

- The network connection itself: opening internet connections, looking up names and sending bytes.
- The work is done by AVE, a network program on the console's second processor; the game reaches it through remote calls and waits for each to finish.
- Numbers sent over the network are turned round byte by byte (the network's byte order) and some are written as fixed-length text with zeros in front.
- docs/NETWORK.md has the servers' names and ports.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ave_rpc_bind.c](ave_rpc_bind.c)

| Function | What it does |
|---|---|
| `Ave_SifBindRpc` | Ave_SifBindRpc: links the game to the network program ("AVE") on the console's second processor (Ave: AVE TCP network module; Sif: processor link (SIF); Rpc: ... |
| `Ave_SifCallRpc` | Calls the network library through RPC and waits for the answer |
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
| `Ave_SifUnBindRpc` | Forgets the link to AVE (the record Ave_SifBindRpc filled in so that requests can reach the network program on the second processor) by clearing it |
| `Ave_SifCallRpcEnd` | Returns 1 when no request to AVE (the network program on the second processor) is in progress, 0 while one is |
| `Ave_TcpInitialize` |  |
| `Ave_TcpTerminate` | Takes the network interface down (AVE_FN_TCP_TERMINATE) |
| `Ave_Ifconfig` | Gives the interface its address, netmask and broadcast address (AVE_FN_IFCONFIG) |
| `Ave_Ifdown` | Removes the address of the interface (AVE_FN_IFDOWN) |
| `Ave_TcpAbort` | Aborts TCP connection sock (AVE_FN_TCP_ABORT) |
| `Ave_TcpDelete` | Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE) |
| `Ave_RouteAdd` | Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0, the default route) |
| `Ave_RouteDel` | Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL) |
| `Ave_PppInit` | Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT) |
| `Ave_PppDisp` | Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP) |
| `Ave_PppStart` | Starts the dial-up connection |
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
| `Ave_DhcpReleaseNb` | Gives the leased address back (AVE_FN_DHCP_RELEASE_NB); dhcpArg is sent as given (seen: 5) |
| `Ave_DnsDisp` | Stops the resolver (AVE_FN_DNS_DISP) |
| `Ave_DnsGetTicket` | Starts looking up host name name (copied with at most 511 characters and always terminated; AVE_FN_DNS_GET_TICKET) |
| `Ave_DnsReleaseTicket` | Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET) |
| `Ave_DnsLookUp` | Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP); when the result is not negative stores the address found in \*addr |
| `Ave_DgGetDeviceInfo` | Copies the records of the network devices to dst: the result is their count, and each record is 0x30C bytes |
| `Ave_DgSelectDevice` | Tells the AVE module to use the device with this id, the one Ave_DgGetDeviceInfo read (AVE_FN_DG_SELECT_DEVICE) |
| `Ave_SetOpt` | Changes one setting (option number `option`) of internet connection sock to the len bytes at src (AVE_FN_SET_OPT; at most 256 bytes fit, so the request carries ... |
| `Ave_TcpOpen` | Opens an internet connection (TCP: the internet's way of sending data that arrives whole and in order) to address addr, port port (the number that picks which ... |

### [ave_wrap_results.c](ave_wrap_results.c)

| Function | What it does |
|---|---|
| `Ave_PppStatus` |  |
| `Ave_PppGetUsbDeviceId` | Reads the USB device id of the PPP (modem) device (AVE_FN_PPP_GET_USB_DEVICE_ID) into \*out |
| `Ave_DhcpGetDns` | Reads what DHCP gave for name resolution (AVE_FN_DHCP_GET_DNS): copies the domain name string to domain and the two DNS server addresses to \*primaryDns and ... |
| `Ave_DhcpGetGateway` | Reads the router (gateway) address DHCP gave into \*out (AVE_FN_DHCP_GET_GATEWAY) |
| `Ave_DhcpGetIfInfo` | Reads the address and netmask DHCP gave, and a third word (seen: its caller drops it), into \*address, \*netmask and \*broadcast (AVE_FN_DHCP_GET_IF_INFO) |
| `Ave_DnsInit` | Starts the resolver with domain name domain (an empty string when NULL) and the DNS servers primaryDns and secondaryDns (AVE_FN_DNS_INIT) |
| `Ave_DgGetDeviceInfoNum` | Asks the AVE module how many device records it has for the network devices (AVE_FN_DG_GET_DEVICE_INFO_NUM) and, when the result is not negative, stores the ... |
| `Ave_DgGetOption` | Here it sends nothing and copies nothing out: only the call's result comes back |
| `Ave_DhcpRequestNb` | Starts a DHCP request without waiting for the answer (AVE_FN_DHCP_REQUEST_NB) |
| `Ave_GetOpt` | Reads one setting (option number `option`) of internet connection sock (AVE_FN_GET_OPT) |
| `Ave_TcpStat` | Reads the state of connection sock (AVE_FN_TCP_STAT): its state, the room left to send and the bytes waiting to be read, into the places state, sendSpace and ... |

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
| `InetConnectInitialize` | Clears the connection's state (the first 16 of InetSys's 18 bytes, the game's session numbers kept in InetGame, the 4,096-byte buffer, the modem status and ... |
| `LobbyToMcsInitSocket` | Keeps sock, the connection to the lobby server, for the online game session and sets two of its connection settings through CpInetTcpGetOption and ... |
| `LobbyToMcsInit` | Gets the online game session ready after the lobby: keeps the number of players (num) and this console's player number (me), the line speed (from the modem ... |
| `InetDnsSetAll` | Starts the name look-up with two name servers (the machines that turn a server's name into its address): the ones the player set by hand (MyDns1, MyDns2), or ... |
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
| `CpInetTcpDelayCloseReset` | Sets back to 0 the count of connections waiting to close after a short delay (TCP: the set of rules that carries the game's data over a connection) |

### [cpinet_ndg_up.c](cpinet_ndg_up.c)

| Function | What it does |
|---|---|
| `CpInetNdgIfUp` | CpInetNdgIfUp: notes that the network cable connection has come up (CpInet: network layer; Ndg: Ethernet (NDG)) |

### [cpinet_own.c](cpinet_own.c)

| Function | What it does |
|---|---|
| `CpInetTcpAbort` | CpInetTcpAbort: cuts one internet connection off at once, without the polite goodbye a normal close sends (CpInet: network layer) |
| `CpInetTcpDelete` | CpInetTcpDelete: hands a closed internet connection's place back to the network program, so a new connection can use it (CpInet: network layer) |
| `http_wait_thread` | http_wait_thread: the web page fetcher's short rest between two looks at the network, so the rest of the game can run |
| `CpInetHttpSignalThread` | CpInetHttpSignalThread: despite the name, it only waits: 64 ticks (lines the TV draws, about 4 thousandths of a second), so the web page fetcher's own job gets ... |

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
| `CpInetTcpInitialize` | The US and PAL builds' wrapper takes no interface pair, so the device type and driver are not read |
| `CpInetPppInitialize` | Starts the dial-up (PPP) module and notes that it is started |
| `CpInetTcpGetOption` | Reads two settings of connection sock (AVE setting numbers 0x2008 and 0x2001, 4 bytes each; what they do is not known yet) into buf; answers the first error, ... |
| `CpInetTcpSetOption` | Sets the same two settings of connection sock (0x2008 and 0x2001; what they do is not known yet) from buf; answers the first error, else the second write's ... |
| `CpInetTcpGetStatus` | Asks the IOP (the console's second processor, which runs the network program) for connection sock's state, with the room left to send and the bytes waiting to ... |
| `CpInetPppGetStatus` | Reads the dial-up link's state into o: its addresses, its phase (0 to 9; any other code becomes 8), its speed and its error (0 to 13; any other code becomes ... |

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
| `mcsls_app_push` | Adds a game message (n bytes, at most 4,095) to the send queue, behind a two-byte head that holds our player number and the message's length (kept as player ... |
| `mcsls_app_que_send` | Moves waiting game messages into one packet (200 bytes at most) and sends it, when the sending budget, the server connection's buffer and our own receive queue ... |
| `mcsls_app_que_recv_is_stock` | Says whether any live player has packets waiting in their own line of received messages (1 yes, 0 no) |
| `mcsls_calc_master_id` | Finds the master player (the one whose console leads the session from then on): the first player still in the game |
| `mcsls_app_que_recv_rot` | Hands each player's next waiting packet on to the game's receive queue, joining the pieces of a long message, and lets a player who left go once their last ... |
| `mcsls_app_pull` | Takes the next game message from the game's receive queue: \*data is set to where the message sits in the queue (it is not copied) and \*tag to the sender's ... |
| `mcsls_app_purge` | Removes the game messages already read from the game's line of received messages and moves what is left to the front |
| `mcsls_r0_user_drop` | The handler for a player dropping out: does nothing |
| `mcsls_r0_error` | The handler for an error: does nothing |
| `mcsls_r0_close` | The handler for closing the session: does nothing |
| `mcsls_send` | Sends what is waiting for the server, as many whole packets as mcsls_send_size_get allows; first a keep-alive packet (kind 0xF0, a tiny message that only says ... |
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
| `mcsls_check_syncflag` | Answers 1 when every player still in the session has reached start-up point `flag`, else 0 |
| `mcsls_send_command_syncfrag` | Tells the other players this console has reached sync point `flag` (a point every console must reach before the session goes on) and marks the flag as sent for ... |
| `mcsls_send_command_ping` | Sends a ping (a short message the other side answers at once, so the game can time the round trip) with its number id and the session's clock (mcsls_w.time), ... |
| `mcsls_send_command_app_data` | Sends n bytes of game data to the other players, and also puts a copy in our own player's line of received messages, so this console reads its own data the ... |

### [mcs_session_update.c](mcs_session_update.c)

| Function | What it does |
|---|---|
| `CCnNetMsgBob_CnReadU16` | Reads a two-byte number (0 to 65,535) from a byte-swapped message, putting its two bytes back in the right order |
| `CCnNetMsgBob_CnReadU8` | Reads one byte from a byte-swapped message (a single byte has no order to undo, so it is a plain read) |
| `mcsls_get_execute_state` | Answers 1 while the session is still starting up, 0 once the game runs |
| `mcsls_run_game_move` | Lets the session start: clears the hold that mcsls_r0_wait_start waits on |
| `mcsls_preinit` | Readies the session before it starts; it does nothing |
| `mcsls_move` | One frame of the session, run each frame of an online game (CngNetMcsP2PPoll): moves the clock on, takes in what came, runs the current state's step, sends, ... |
| `mcsls_init` | Sets the mcs session (the part that keeps the players' consoles in step) up over the network link sock for num players (this console is me): every state ... |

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
| `CngNet_MSG_WriteU8` | CngNet_MSG_WriteU8: adds a one-byte number to a network message being built, for sending to the other players in online play (through CCnNetMsg_CnWriteU8) |
| `CngNet_MSG_ReadU8` | CngNet_MSG_ReadU8: reads the next one-byte number from a message another player's console sent in online play |
| `CngNet_MSG_ReadU32` | CngNet_MSG_ReadU32: reads the next four-byte number from a message another player's console sent (the packet queue reads its commands with it) |
| `CngNet_MSG_WriteU16` | CngNet_MSG_WriteU16: adds a two-byte number to a network message being built for the other players, lowest byte first (the way the PlayStation 2 stores ... |
| `CngNet_MSG_ReadU16` | CngNet_MSG_ReadU16: reads the next two-byte number from a message another player's console sent, lowest byte first (the way the PlayStation 2 stores numbers; ... |

### [net_connection.c](net_connection.c)

| Function | What it does |
|---|---|
| `InetDnsCacheInitialize` | Empties the game's short memory of server names it has already turned into number addresses (the last eight that InetDnsGetIPAddress looked up), so they are ... |
| `InetDnsGetIPAddress` | Turns a server's name (such as the lobby server's) into its number address, the form the internet sends data to |
| `_device_check` | Checks the network adapter at the start of each frame of connecting (prot_00 and prot_01) |
| `InetConnectAllCore` | Does one frame of connecting: runs whichever of the three connection jobs is current (\*handler: 0 dial-up, prot_00; 1 Ethernet, prot_01; 2 hang up, prot_02) ... |
| `prot_00` | One frame of a dial-up connection, while the "connecting" window and its bar show |
| `prot_01` | One frame of an Ethernet (network cable) connection, while the "connecting" window and its bar show |

### [net_devices.c](net_devices.c)

| Function | What it does |
|---|---|
| `DeviceGetOptionalStatus` | Tells the lobby about the device in use, at login (LobbyLogin_RunStep): its maker and product numbers, whether the USB keyboard is ready (1) or not (0), and ... |
| `DeviceSelectInitialize` | Clears the list of network devices (modems and adapters) when none is in use, so the next DeviceUpdateStatus reads them again: the list's first 32 bytes are ... |
| `DeviceRollbackDriver` | Takes the Ethernet driver in use back out, when the connection is closed (shutdown_net_interface) or from CnInetNetworkAveTcpPoll, and notes that it did ... |

### [net_if.c](net_if.c)

| Function | What it does |
|---|---|
| `CpInetTcpOpen` | CpInetTcpOpen (CpInet: the game's set of internet calls, each passed on to AVE, Capcom's network program on the PlayStation 2's input/output chip) |
| `CpInetPppSetOption` | CpInetPppSetOption (CpInet: the game's internet calls; Ppp: dial-up, PPP) |
| `CpInetPppGetUsbDeviceID` | CpInetPppGetUsbDeviceID (CpInet: the game's internet calls; Ppp: dial-up, PPP) |
| `CpInetNdgSetConfig` | Sets the console's network address and netmask (which addresses count as the same home network) from addrMask (the address first, then the mask), with a ... |
| `CpInetNdgGetStatus` | In the US and PAL builds the wrapper's result is the value itself: \*buf gets it, and a negative one is an error |
| `CpInetDhcpGetIfInfo` | Reads the address and netmask that DHCP (the router handing out an address) gave the console: the address into addrMask[0], the netmask (which addresses count ... |
| `CpInetDhcpGetDns` | Reads the name servers DHCP gave (the computers that turn a name, such as a web site's, into the number needed to reach it): the home network's own name (its ... |
| `CpInetDhcpReleaseNb` | Hands back the address the network lent the console |
| `CpInetDevSelect` | Tells AVE to use the network adapter with this number |
| `CpInetPppIfUp` | CpInetPppIfUp (CpInet: the game's internet calls; Ppp: dial-up, PPP) |

### [net_interface_ave.c](net_interface_ave.c)

| Function | What it does |
|---|---|
| `CpInetTerminate` | Shuts the game's internet calls down: forgets a noted adapter swap (see CpInetDevChanged), marks the connection down, turns problem checks back on and drops ... |
| `common_error` | Passes AVE's answer back unchanged |
| `CpInetTcpNbCallEnd` | Answers nonzero when AVE (the network program on the input/output chip) has finished the last request the main chip sent it, so CpInetInterfaceProblem never ... |
| `CpInetInterfaceProblemEnable` | CpInetInterfaceProblemEnable (CpInet: the game's internet calls) |
| `CpInetInterfaceProblem` | CpInetInterfaceProblem (CpInet: the game's internet calls) |
| `CpInetTcpTerminate` | Stops AVE's network code (TCP, the internet's way of sending data) when the game disconnects (InetDisconnectAll), marks it not started and the connection down, ... |
| `CpInetTcpSend` | CpInetTcpSend (CpInet: the game's internet calls) |
| `CpInetDnsInitialize` | Starts AVE's name lookup (DNS: asking a name server to turn a server's name into its number address), with the home network's own name (its domain) and the ... |
| `CpInetDnsDispose` | CpInetDnsDispose (CpInet: the game's internet calls) |
| `CpInetDnsLookUp` | CpInetDnsLookUp (CpInet: the game's internet calls) |
| `CpInetPppGetDns` | CpInetPppGetDns (CpInet: the game's internet calls; Ppp: dial-up, PPP) |
| `CpInetPppGetATScript` | The US and PAL builds have no modem scripts: both are the same empty text |
| `CpInetPppIfDown` | CpInetPppIfDown (CpInet: the game's internet calls; Ppp: dial-up, PPP) |
| `CpInetNdgStart` | CpInetNdgStart (CpInet: the game's internet calls; Ndg: the network cable, Ethernet) |
| `CpInetNdgIfDown` | CpInetNdgIfDown (CpInet: the game's internet calls; Ndg: the network cable, Ethernet) |
| `CpInetRouteAdd` | CpInetRouteAdd (CpInet: the game's internet calls) |
| `CpInetRouteDel` | Takes away the route CpInetRouteAdd set (data for dest going out through gateway, the router) when the game disconnects (InetDisconnectAll), and marks the ... |
| `CpInetDhcpDispose` | CpInetDhcpDispose (CpInet: the game's internet calls; Dhcp: the router handing out addresses, DHCP) |
| `CpInetDhcpTimer` | CpInetDhcpTimer (CpInet: the game's internet calls; Dhcp: the router handing out addresses, DHCP) |
| `CpInetDevChanged` | Checks whether the network adapter changed (AVE has new details about an adapter: one plugged in or out) |
| `CpInetDevGetStatus` | The US and PAL builds read every device's record (up to four) and give the id of record number query |
| `wait_http_static_sema` | Takes the lock on the game's sockets (the BSD-style network calls the web-page code, HTTP, uses: hence "http" in the name) |
| `signal_http_static_sema` | Gives the lock on the game's sockets (the web-page code's network calls) back so a waiting job can take it |
| `CpInetInterfaceGetStatus` | CpInetInterfaceGetStatus (CpInet: the game's internet calls) |
| `CpInetGetStatus` | CpInetGetStatus (CpInet: the game's internet calls) |

### [net_path_and_log.c](net_path_and_log.c)

| Function | What it does |
|---|---|
| `SlashToBackslash` | SlashToBackslash: changes every "/" in a file's path into "\", the form the console's disc-reading code wants |
| `InetDbgPrint` | InetDbgPrint: does nothing |

### [net_sockets.c](net_sockets.c)

| Function | What it does |
|---|---|
| `sceNetGlueHtons` | sceNetGlueHtons: turns a two-byte number round for the network (the internet's standard "htons") |
| `sceNetGlueInetAton` | sceNetGlueInetAton: turns an internet address written as text ("192.168.0.1") into the four-byte number the network code uses (the internet's standard ... |

### [net_sockets_bsd.c](net_sockets_bsd.c)

| Function | What it does |
|---|---|
| `ipaddr_from_string` | Turns an address written as four numbers with dots ("192.168.0.1") into one 4-byte number, the four numbers in the order the network sends them |
| `sceNetGlueInetAddr` | The number address of host: read directly when host is written as numbers with dots, else looked up by DNS (sceNetGlueGethostbyname; DNS is the internet's ... |
| `CpInetHttpResolvCacheInitialize` | Empties the sockets' short memory of the last eight server names looked up and their number addresses (2,464 bytes: eight slots of 308 bytes), while it holds ... |
| `__sceNetGlueErrnoLoc` | Answers the place in memory that holds the number of the last socket error, so Sony's and RSA's libraries can read why a call failed (the standard "errno") |
| `__sceNetGlueHErrnoLoc` | Answers the place in memory that holds the number of the last name lookup's error (the standard "h_errno") |
| `sceNetGlueAbortResolver` | Does nothing and answers -1: stopping a name lookup this way is not supported (sceNetGlueAbort does it) |
| `sceNetGlueThreadInit` | Does nothing and answers 0 |
| `sceNetGlueThreadTerminate` | Does nothing and answers 0: the closing partner of sceNetGlueThreadInit, kept because Sony's web library calls it |
| `sceNetGlueAbort` | Asks a socket (fd: its number, 0 to 2, one of the three socket places) to stop: its next wait in sceNetGlueConnect, sceNetGlueRecv or sceNetGlueGethostbyname ... |
| `sceNetGlueSocket` | Opens a socket (a numbered line to one computer on the network: see the top of the file): takes the first free one of the three socket places and marks it ... |
| `sceNetGlueConnect` | Connects socket fd to the computer at addr (its address and port, the numbered door on that computer): opens an AVE connection and asks AVE again and again ... |
| `sceNetGlueGethostbyname` | Looks the server name up and answers its address record (a "hostent": the name and its number addresses, the form Sony's library reads), or nothing (NULL) with ... |
| `sceNetGlueRecv` | Receives up to len bytes from socket fd into buf |
| `sceNetGlueSend` | Sends len bytes from data on socket fd |
| `sceNetGlueShutdown` | Closes socket fd (its number, 0 to 2): a socket that never connected is just freed; a connected one has its AVE connection stopped and deleted first |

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
| `rpc_initialize` | rpc_initialize: gets the game's internet calls ready (CpInetInitialize), which talk to the network program by remote calls (RPC: asking a program on the ... |

### [netdev_search_module.c](netdev_search_module.c)

| Function | What it does |
|---|---|
| `search_sif_call_rpc` | search_sif_call_rpc: sends a command to the small program on the console's second processor that looks for USB network devices (the name: SIF is the link ... |
| `set_device_no` | set_device_no: works out what a plugged-in USB network device is |

### [netppp.c](netppp.c)

| Function | What it does |
|---|---|
| `CpInetPppStart` | The US and PAL builds pass the settings to the wrapper one by one, and send no modem options |

### [netstate.c](netstate.c)

| Function | What it does |
|---|---|
| `CpInetTcpConnected` | CpInetTcpConnected: says whether the console is connected to the network right now (CpInet: network layer) |

### [network_modules.c](network_modules.c)

| Function | What it does |
|---|---|
| `module_unload_00232D00` | Stops a module (a small program loaded on the IOP, the PlayStation 2's input/output chip, which runs the network devices), then unloads it, trying each step ... |
| `module_load_00232F60` | Loads the module (a small program for the IOP, the input/output chip) in file path, with len bytes of start-up settings for it (args); with result given it ... |
| `module_loadhigh` | Loads and starts the module (a small program for the IOP, the input/output chip) in file path through the high-memory loader (gHighLoaderPath: a helper module ... |

### [network_wrapper_short_f2.c](network_wrapper_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flush_dma_and_frames` | flush_dma_and_frames: lets the graphics hardware finish and then forgets every picture in video memory |

### [online_library_address.c](online_library_address.c)

| Function | What it does |
|---|---|
| `CpInetSetLocalIpAddr` | Keeps this console's own IP address (a: its number address on the internet, the one other consoles send to) |
| `CnInetNetworkAveTcpEnvSet` | Sets the step CnInetNetworkAveTcpPoll runs next |
| `CnInetNetworkAveTcpPoll` | Runs one step of the network connection and answers the step it is now on |
| `CngNetPS2ModuleBootInitialize` | CngNetPS2ModuleBootInitialize (Cng: Capcom's online library) |
| `InetSramInitialize` | Clears the online library's device table and the player's connection settings: the device, the server's name, address and port (the number that picks which ... |

### [online_library_start.c](online_library_start.c)

| Function | What it does |
|---|---|
| `CnInetNetworkInitialize_online` | CnInetNetworkInitialize_online: switches the game's online library on (CnInet: Capcom's internet code), as an online game's session starts ... |

### [online_library_start_stop.c](online_library_start_stop.c)

| Function | What it does |
|---|---|
| `CnInetNetworkCleanup_online` | CnInetNetworkCleanup_online: switches the game's online library off as an online game's session ends (CngExitSession_online; CnInet: Capcom's internet code) |
| `CnInetNetworkStatusCheck` | CnInetNetworkStatusCheck: asks how the online connection is doing (CnInet: Capcom's internet code), by running one step of CnInetNetworkAveTcpPoll |
| `CngNet_MSG_Init` | CngNet_MSG_Init: gets a network message ready: points it at the memory it will be built in and empties it (CngNet: Capcom's online library) |
| `CngNet_MSG_Clear` | CngNet_MSG_Clear: empties a network message: nothing written, nothing read (CngNet: Capcom's online library) |
| `CngNet_MSG_GetReadSize` | CngNet_MSG_GetReadSize: says how many bytes of a network message have been written but not yet read (CngNet: Capcom's online library) |

### [p2p_poll_f2.c](p2p_poll_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CngNetMcsP2PPoll` | CngNetMcsP2PPoll: keeps an online game's link between the players' consoles going, once a frame |

### [packet_queue_commands.c](packet_queue_commands.c)

| Function | What it does |
|---|---|
| `AQGetFreeNode` | AQGetFreeNode (AQ: the message queue between consoles) |
| `CngNetAQdataToObj` | Reads one received command from the message m and puts it at the end of one of the queue's two lists of received commands: the first, or the second when mode ... |
| `CngNetAQcommandExec` | Takes the next command that is due from the first list of received commands, or the second when mode has its top mark set (0x80), and answers it (0 when none ... |
| `AQListHasRoom` | AQListHasRoom (AQ: the message queue between consoles) |
| `CngNetAQcommandSort` | Puts a list of received commands in order of time stamp, earliest first: makes a plain list of its places (at most 256), sorts that and links the places again ... |
| `MakePointerList` | Copies the places of a list of received commands, from first to last, into the plain list v, for the sort |
| `UpdateAQcommandList` | Links the places of a list of received commands again in v's sorted order: the first in v becomes the list's first, the last its last, and each is linked to ... |
| `AQQuickSort` | AQQuickSort (AQ: the message queue between consoles) |
| `AQQuickSortSub` | Sorts the part of the list from place lo to place hi by time stamp, around the time of the command in the middle: moves the earlier ones to the front and the ... |

### [packet_queue_send_receive.c](packet_queue_send_receive.c)

| Function | What it does |
|---|---|
| `CngNetAQPacketSend` | CngNetAQPacketSend (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQImageTrans` | Copies the packet just built (the bytes in the send buffer, the memory where packets are put together) into the outgoing message |
| `CngNetAQPacketReceive` | CngNetAQPacketReceive (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQDataSearch` | CngNetAQDataSearch (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQDataTrans2Work` | Reads one received command from the queue's message into the second list of received commands when mode has its top mark set (0x80), else the first |
| `CngReceiveBuffAdjust` | Moves the unread bytes of a receive message to the start of its buffer (the memory the message is kept in), making room for the next message |
| `CngNetAQIsHost` | CngNetAQIsHost (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQConnectIdGet` | CngNetAQConnectIdGet (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQJoinNumGet` | CngNetAQJoinNumGet (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQBuffCheck` | Answers how much room is left in the store of commands waiting to be sent, from 0 (full) to 5 (empty) |
| `CngNetAQBuffInit` | Sets up the store of commands waiting to be sent (size bytes at buf, each command esize bytes) and clears it |
| `CngNetAQSendBuffInit` | Sets up the send buffer (size bytes at buf: the memory where packets are put together) and clears it |
| `CngNetAQHostIPSet` | CngNetAQHostIPSet (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQDropOutSet` | CngNetAQDropOutSet (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQNetTimeGet` | CngNetAQNetTimeGet (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQDisconnectUserIDGet` | CngNetAQDisconnectUserIDGet (Cng: Capcom's online library; AQ: the message queue between consoles) |

### [packet_queue_session.c](packet_queue_session.c)

| Function | What it does |
|---|---|
| `CngNetAQSendBuffReset` | CngNetAQSendBuffReset: empties the store of data waiting to be sent to the other players, ready for the next frame's data |
| `CngNetAQSessionInit_online` | CngNetAQSessionInit_online: starts the online game's session, the link between the players' consoles (Cng: Capcom's online library; AQ: the message queue ... |
| `CngNetAQSessionExit` | CngNetAQSessionExit: leaves the game's session (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQSessionExit_online` | CngNetAQSessionExit_online: leaves the online game's session and switches off the code that runs it (Cng: Capcom's online library; AQ: the message queue ... |
| `CngNetAQSessionWait` | CngNetAQSessionWait: asks whether the online game's session is up and running; it does not wait, despite its name (Cng: Capcom's online library; AQ: the ... |
| `CngNetAQSessionCheck` | CngNetAQSessionCheck: asks the same question as CngNetAQSessionWait (is the session running?) and gives the same answer (Cng: Capcom's online library; AQ: the ... |
| `CngNetAQPoll` | CngNetAQPoll (Cng: Capcom's online library; AQ: the message queue between consoles; Poll: a regular check) |

### [packet_queue_swap.c](packet_queue_swap.c)

| Function | What it does |
|---|---|
| `AQSwap` | AQSwap: swaps two entries in the plain list the queue sorts its received commands with (AQ: the message queue between consoles) |

### [saved_options_copy_f2.c](saved_options_copy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `copy_saved_option_bytes` | copy_saved_option_bytes: copies the player's 16 saved option settings (one byte each) to where the caller wants them, as File 2 builds the block it saves to ... |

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
| `CngIsHost` | CngIsHost (Cng: Capcom's online library) |
| `CngGetConnectID` | CngGetConnectID (Cng: Capcom's online library) |
| `CngGetSessionInfo` | Answers the place in memory of the session's count of joined players, so CngNetAQJoinNumGet can read the count there |
| `CngHostIPSet` | CngHostIPSet (Cng: Capcom's online library) |
| `CngSessionTimeGet` | CngSessionTimeGet (Cng: Capcom's online library) |
| `CngNetAQInit` | CngNetAQInit (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQDataPut` | CngNetAQDataPut (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetAQPacketMake` | CngNetAQPacketMake (Cng: Capcom's online library; AQ: the message queue between consoles) |
| `CngNetTimeGet` | CngNetTimeGet (Cng: Capcom's online library) |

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
| `CnInetStreamRecv` | Receives up to 900 bytes from the socket (the numbered line to the other computer) into the message, no more than it has room for, and answers the byte count ... |
| `CnInetMcsInitialize` | Remembers the session's socket (the numbered line to the server) and empties its 1,024-byte receive buffer (the memory where what arrives waits to be read) |
| `CnInetMcsReceive` | Takes every whole packet (block of data) that has come in from the server into out (at most max bytes) |
| `CnInetCheckMcsPacket2` | Looks at the first packet waiting in the receive buffer without taking it, and sets len to its size in bytes |
| `CCnNetMsg_CnGetReadSize` | Answers how many unread bytes a message holds |
| `CCnNetMsg_CnGetMsgSize` | Answers how many bytes have been written into a message |
| `CCnNetMsg_CnGetBuffSizeLeft` | Answers how many more bytes fit in a message |
| `CCnNetMsg_CnGetReadTopPtr` | Answers the place in memory of a message's next unread byte, so the session code (mcsls_\*) can read it there |
| `CCnNetMsgBob_Construct` | Copies a message's 20 bytes of notes (where its bytes are, its sizes and its read place) into another, so the copy can read ahead without moving the first one |
| `CCnNetMsgBob_CnGetReadSize` | Answers how many unread bytes a copy of a message's notes (made by CCnNetMsgBob_Construct) still has |
| `CCnNetMsg_CnReadTop` | Moves a message's read place back to its start and clears its 4-byte value at 0x14 (use not known yet) |
| `CCnNetMsg_CnClear` | Empties a message and clears its 4-byte value at 0x14 (use not known yet) |
| `CCnNetMsg_CnRead` | Copies the next n bytes of a message into dst and moves the read place on |
| `CCnNetMsg_CnWriteU16` | Adds a 2-byte number to the end of a message |
| `CCnNetMsg_CnWriteU8` | Adds one byte to the end of a message |
| `CCnNetMsg_CnWriteNetTime` | Adds the network time (the session's shared clock, in seconds, as a 4-byte number with a fraction) to a message |
| `CCnNetMsg_CnReadU16` | Reads the next 2-byte number from a message |
| `CCnNetMsg_CnReadU8` | Reads the next byte from a message |
| `CCnNetMsg_CnReadNetTime` | Reads the network time (the session's shared clock, in seconds, as a 4-byte number with a fraction) from a message |
| `CCnNetMsg_CnPurgeData` | Drops the first n bytes of a message (all it has read when n is 0 or less) and moves the rest to the front; a message with nothing left is emptied |
| `CpInetTcpSelect2` | CpInetTcpSelect2 (CpInet: the game's internet calls) |

### [session_state_get.c](session_state_get.c)

| Function | What it does |
|---|---|
| `CngSessionStatGet` | CngSessionStatGet: asks how the online game session is doing |

### [session_traffic.c](session_traffic.c)

| Function | What it does |
|---|---|
| `CngGetTrafficLevel` | CngGetTrafficLevel: says whether the online game can send more data right now (Cng: Capcom's online library) |
| `CngSendMsg` | CngSendMsg: puts a message in the line of data waiting to be sent to the other players (Cng: Capcom's online library) |
| `CngRecvMsg` | CngRecvMsg: takes the next message that has arrived from the other players |

Made by `tools/signs.py`.
