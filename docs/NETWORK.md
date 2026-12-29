# Online play

[Obsrv](https://www.obsrv.org/) runs the Japanese online service for PS2 and PCSX2. The protocol below comes from the
published server, ghostline's BioServer 1 and 2 (AGPL-3.0, mirrored at
[corbin-zip/bioserver](https://github.com/corbin-zip/bioserver)), and the [Obsrv wiki](https://wiki.obsrv.org). The live
server may differ. The USA and European games used another service (SNAP), which nobody emulates.

| | File 1 | File 2 |
|---|---|---|
| Disc | SLPM-65428 (v1.00; the server sends v1.01) | SLPM-65692 |
| KDDI title directory | `/00000002/` | `/00000010/` |
| Lobby (TCP) | 8300 | 8200 |
| Game relay (TCP) | 8690 | 8590 |

## Connection

1. DNS. The game looks up `gate1.jp.dnas.playstation.org` (DNAS), and `www01.kddi-mmbb.jp` and `kddi-mmbb.jp` (login and
   lobby). Obsrv players point them at 153.121.44.150 and 208.72.237.15. These have changed before.
2. DNAS, HTTPS 443. The PS2 offers `EDH-RSA-DES-CBC3-SHA` and `EDH-DSS-DES-CBC3-SHA`, sends the User-Agent
   `open sesame asdfjkl` and needs an HTTP/1.0 reply. Endpoints under `/gai-gw/`: `v2.5_i-connect`, `v2.5_d-connect`,
   `v2.5_others`.
3. KDDI login pages, HTTPS 443, self-signed certificate accepted. The answers are CSV in HTML comments, in EUC-JP:
   `<!--CRS-game-start-->` gives `"OK","<8-digit session>",<next URLs>`, and `<!--CRS-lbs-info-get-->` gives the lobby's
   `host:port`.
4. Lobby, plain TCP. Header below, then the payload. Names, chat and passwords are XORed with a key made from the packet
   id. The session id is sent as two 5-digit halves offset by the packet id.
5. Game relay, plain TCP. The first packet is GSLOGIN 0x1031 with the session. After that the server copies every packet
   unchanged to the others in the game and never reads it.

Lobby header, 12 bytes, big-endian:

| Field | Bytes | Values |
|---|---|---|
| `who` | 1 | 0x18 server, 0x81 client, 0x28 game server, 0x82 game client |
| `qsw` | 1 | 0x01 query, 0x02 answer, 0x10 broadcast |
| `cmd` | 2 | command |
| length | 2 | payload length |
| packet id | 2 | |
| `err` | 1 | |
| | 3 | `FF FF FF` |

About 90 commands are known, for example LOGIN 0x6101, HEARTBEAT 0x6202 (every 30 s), CONNCHECK 0x6001 (every 60 s),
CHATIN 0x6701, CHATOUT 0x6702 and GSINFO 0x6916.

File 1's server sends a 0x7AA0-byte code patch in 0x100-byte pieces when the client reports an old patch level.

## Rules for a port

- Other consoles read the game packets directly, so keep the game's own message code and its 30 Hz tick.
- Replace only the transport under it: Sony's network library and the HTTPS client, with the old ciphers.
- File 1 has to behave as v1.01.
- Obsrv bans cheating. Test on a local server first and ask the Obsrv admins before testing on theirs.

## The lobby client in the code

`src/online/lobby/talking_to_the_server/`. It is Capcom's and shared with Monster Hunter 1 and 2.

- `CnetSys_w` (0x64B6B0 in File 1) is the work area. Its layout differs from Monster Hunter 1's:
  `include/online/cnet_outbreak.h`.
- `SetSendCommand(&send_work, index)` sends a request. The index selects a row of `lbs_command_tbl_h`,
  `lbs_command_tbl_l` (the command's bytes) and `lbs_category_tbl` (`qsw`). `gLobbyCmdHandler` has the receive handlers.
- Index 0x0C is LOGIN and 0xAB is GSINFO. The indices are not Monster Hunter 1's.
