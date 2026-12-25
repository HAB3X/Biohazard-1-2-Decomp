# Lobby

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **lobby**

**This folder:** The online lobby: logging in, rooms, chat, mail.

## How it works

- The online lobby: logging in, choosing an area and a room, chat, friends and mail, the keyboards and the lobby's web pages.
- Every lobby message has a 12-byte heading (who sent it, query or answer, the command number, the length, a packet number), then its contents; about 90 commands are known (docs/NETWORK.md).
- Names, chat and passwords are scrambled with a key made from the packet number, not encrypted.
- The screens run one step a frame (30 a second); each folder below has one part of it.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [accounts_and_records/](accounts_and_records) | Accounts, players' records and results | 107 |
| [chat/](chat) | Chat | 25 |
| [friends_and_mail/](friends_and_mail) | Friend lists and messages | 159 |
| [japanese_typing/](japanese_typing) | Turning typed letters into Japanese | 17 |
| [keyboard/](keyboard) | The on-screen and USB keyboards | 110 |
| [menus/](menus) | The lobby's menus and options | 432 |
| [network_settings/](network_settings) | Setting up the network connection | 230 |
| [rooms_and_floors/](rooms_and_floors) | Choosing an area and a room, and waiting in it | 302 |
| [talking_to_the_server/](talking_to_the_server) | The messages to and from the lobby server | 496 |
| [web_pages/](web_pages) | The small web browser that shows the lobby's pages | 608 |

Made by `tools/signs.py`.
