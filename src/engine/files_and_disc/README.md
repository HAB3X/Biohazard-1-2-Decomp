# Files and disc

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **files and disc**

**This folder:** Reading files from the disc and the hard drive.

## How it works

- Reads the game's files from the DVD, or from the hard disk when the game is installed there.
- Almost every file sits inside an AFS archive: one big file that holds many smaller ones, found by number or by name.
- At start-up the game opens the three big NETBIO files: NETBIO00.DAT (the game's data), NETBIO01.DAT (the sound) and, in File 1, NETBIO02.DAT (the movies). Archives inside them are opened as numbered partitions.
- ROMDATA.AFS holds the files every scenario uses (1344 names in File 1, 1397 in File 2); each scenario has its own rNNN.afs. Music is in BGM.AFS (96 files), voices in PL00_VO.AFS (1024 files), sound effects in ADXSND.AFS.
- During an online game, waiting for a file keeps the network connection alive.
- The archive layout is in docs/FORMATS.md, Where the files are.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [archive_files.c](archive_files.c)

| Function | What it does |
|---|---|
| `find_archive_member_index_by_name` | Finds a file's number in an archive from its name |
| `service_online_file_load` | Keeps an online game's connection alive while the game waits for a file: during an online game (session mode 1) it lets the network code run once (func_822180, ... |
| `read_whole_file` | Reads a whole file of an archive into memory |
| `read_partition_file` | Reads file number fid of an archive into memory at buf, waiting until it is in (online, keeping the connection alive) |
| `select_room_archive` | Makes the scenario's archive the one the room files are read from (gRoomArchive) |
| `empty_room_archive_hook` | Does nothing in the release |
| `read_room_file_by_number` | Reads file number n of the current scenario's archive (the room files) into buf and returns its length in bytes |
| `read_room_file` | Reads the named file of the current scenario's archive (the room files) into buf and returns its length in bytes |
| `read_default_archive_member` | Reads the named file of ROMDATA.AFS (the default archive) into buf and returns its length in bytes |
| `gfx_decode_image_dispatch` | Reads a file into buf: with the setting 0x10000 in flags from the room archive, else from ROMDATA.AFS. With none of the settings 0x1 to 0x8000 in flags it ... |

### [archives.c](archives.c)

| Function | What it does |
|---|---|
| `load_netbio_partitions` | Opens the three NETBIO files when the game starts: NETBIO00.DAT (the game's data), NETBIO01.DAT (the sound) and, in File 1, NETBIO02.DAT (the movies) |
| `find_data_archive_member` | Finds an archive inside NETBIO00.DAT by its file name: the path's last part in capitals with the dot made an underscore ("r001.afs" is looked up as "R001_AFS") |
| `load_nested_archive_partition` | Opens one archive (name: its file name) from inside one of the big NETBIO files (afs: 0 NETBIO00, 1 NETBIO01, 2 NETBIO02) as partition number ptid (the slot ... |
| `find_audio_archive_member` | As find_data_archive_member, for the sound archives inside NETBIO01.DAT (gNetbio01Names) |
| `find_movie_archive_member` | As find_data_archive_member, for the movie archives inside NETBIO02.DAT (gNetbio02Names) |
| `load_room_part_partition` | Opens the archive holding a room part's files (name, from inside NETBIO00.DAT) as that part's partition (the slot the file library reads it through) |
| `start_default_room_archive` | Opens ROMDATA.AFS as the room partition, with the list of the file names inside it (gRoomPartNames, 1344 names in File 1, 1397 in File 2), then the sound ... |
| `initialize_adxsnd_archive_descriptor` | Opens the sound effects archive, ADXSND.AFS, as partition 3 (the file library's slot for it) |
| `init_bgm_and_voice_archives` | Opens the music archive BGM.AFS (96 files) and the voice archive PL00_VO.AFS (1024 files) as partitions 0 and 1 (the file library's slots for them) |
| `empty_adjacent_archive_startup_hook` | Does nothing in the shipped game |

### [debug_file_write.c](debug_file_write.c)

| Function | What it does |
|---|---|
| `File_Write` | File_Write: writes a block of memory out as a file, for the developers |

### [disc_files.c](disc_files.c)

| Function | What it does |
|---|---|
| `empty_hook_before_file_open` | Does nothing |
| `flFileRead` | Reads size bytes of disc file name into buf |
| `flFileAppend` | Adds size bytes from buf to the end of file name |
| `flFileLength` | Answers the size in bytes of disc file name, or 0 when it cannot be opened |
| `get_file_length` | Answers the size in bytes of a file on the disc, or 0 when there is none |

### [file_systems.c](file_systems.c)

| Function | What it does |
|---|---|
| `set_up_file_systems` | Sets up where the game reads its files from |
| `reset_host_file_system` | Sets the host file system up again with root host (prefix for the room files), and the DVD one again when it has a root |
| `unload_host_file_list` | Unloads the host file system's file list (the host is a developer's computer linked to the console; the shipped game reads from the disc) and forgets its name, ... |
| `unload_dvd_file_list` | Unloads the DVD's file list and forgets its name, so the next request reads it again |
| `load_numbered_file_list` | Loads file list rNNN.dir for number n (-1: the main list, 0flist.dir; -2: the one on the hard disk) |
| `adx_error_callback` | Does nothing: the game gives it to the ADX library as the function to tell about errors, so errors are ignored |
| `set_up_files_and_sound` | At start-up (start_boot_systems): starts the DVD file system, the movie player and ADX sound, then loads the main file list and the archive list (the game's ... |

### [hdd_install.c](hdd_install.c)

| Function | What it does |
|---|---|
| `check_game_file_sizes` | Notes the size of each of the game's files on the disc and, when the game's partition (its own part of the hard disk drive, the HDD) can be opened, on it; ... |
| `count_hdd_partitions_by_size` | Counts the HDD's partitions by size (from 128 MB up to the largest the disk allows) and how many more of each size would fit in the free space |
| `get_install_check_result` | Turns the install check's state into a result code: -2 when the HDD is not formatted, -1 when it is unusable or missing, -6 when the game's partition is out of ... |
| `init_hdd_install_job` | Sets up the HDD install job in job, when the player starts the install from the title menu |
| `get_hdd_install_msg_group` | Returns the group of install messages with this number, in the game's language |
| `run_hdd_check_screen` | The start-up task's hard disk screen: notes in the options whether the game can run from the HDD, and when the HDD is not formatted or the installed files are ... |
| `run_hdd_install_step` | Runs the install job's current step; gives the percentage done in out and returns the job's result (-1: no job) |
| `latch_hdd_install_error` | Records the install error in the job, then aborts the install |
| `install_delete_old_partition` | Install step: deletes the partition of an earlier install; -2 (there was none) is no error |
| `pick_hdd_install_layout` | Install step: counts the HDD's partitions, then picks the first layout in gHddLayoutPartitions whose counts of each size (-1 ends the list) fit them |
| `install_load_two_disc_files` | Install step: loads hddrc.bin and gcres.bin off the disc into the job's copy memory |
| `install_create_game_partition` | Install step: creates the game's partition from the largest size chosen, adds the others as sub-partitions and writes hddrc.bin into it |
| `format_and_mount_hdd_partition` | Install step: formats the partition (writes Sony's PFS file layout onto it, so it can hold files) and mounts it (opens it as pfs0:, the name the game's file ... |
| `install_write_resource_files` | Install step: makes the folder pfs0:/res and writes into it each file packed in gcres.bin |
| `copy_disc_files_to_hdd` | Install step: copies the game's files from the disc onto the HDD, one block a call, keeping the share done |
| `complete_hdd_install` | Install step: done; nothing is left to do |
| `abort_hdd_install` | Marks the install as failed, closes the job's two open files, unmounts the partition and deletes it |

### [hdd_source.c](hdd_source.c)

| Function | What it does |
|---|---|
| `delete_hdd_partition` | Deletes the game's HDD partition and forgets it |
| `switch_file_source_hdd_or_disc` | Switches where the game reads its files from: the HDD (hdd 1) or the disc (0), when an HDD with the game's partition is there |
| `delete_game_partition` | Deletes the game's HDD partition (gGamePartitionName, with its password) |
| `mount_hdd_partition_pfs0` | Mounts (opens for use) the game's HDD partition as pfs0: (the name the game's file paths use), with its password |
| `unmount_pfs0` | Unmounts pfs0:, the game's HDD partition |
| `build_disc_path` | Writes a file's disc path into dst: "cdrom0:\NAME;1", with NAME in capitals |
| `build_hdd_file_path` | Writes a file's path on the installed game into dst: "pfs0:NAME". Name: worked out from what it does (first given by a fan's label list) |
| `build_partition_name` | Writes the partition's full name into dst: "hdd0:" and name, a comma, then an 8-letter password made from key (each letter a digit or a letter, from the same ... |
| `begin_resource_root_switch` | Asks for the files' source to change (hdd 0 the disc, 1 the HDD) and starts the switch from its first step; service_resource_root_switch does it over the next ... |
| `service_resource_root_switch` | Runs the switch begin_resource_root_switch asked for, one step a frame |

### [iop_modules.c](iop_modules.c)

| Function | What it does |
|---|---|
| `flPS2IopModuleLoad` | flPS2IopModuleLoad: loads one driver program from the disc, trying again if it fails (flPS2: Capcom's PS2 hardware code; Iop: second processor (IOP)) |
| `set_up_hdd_driver_stack` | set_up_hdd_driver_stack: gets the PlayStation 2's hard disk ready, if the console has one |
| `load_and_start_iop_module` | load_and_start_iop_module: loads one driver program from the disc and starts it, for the hard disk set-up above (iop: second processor (IOP)) |

### [log_file.c](log_file.c)

| Function | What it does |
|---|---|
| `flLogOut` | (Capcom's low-level library: Capcom's own base code, shared by its games, whose names start with fl.) Writes one line to the developers' log file |

### [nbd_loading.c](nbd_loading.c)

| Function | What it does |
|---|---|
| `load_room_nbd_bundle` | Loads a room's bundle (one .NBD file holding a room's pictures and models), from the room's archive |
| `load_actor_nbd_textures_and_model` | Loads a character's bundle from COMMON\\ in ROMDATA.AFS: its textures (numbers 0x1000 + 8 \* slot, or 0x1100 + 8 \* slot for form 1), its model and motion, its ... |
| `Viewer_LoadCharacterNbd` | The model viewer's load of a character's bundle: as load_actor_nbd_textures_and_model, but the textures go on from the current texture number, only the ... |
| `load_nbd_bundle_by_name` | Loads the bundle NAME.NBD (from the room's archive when flags holds the setting 0x10000, else from COMMON\\ in ROMDATA.AFS), or, with no name, the bundle of ... |
| `load_nbd_texture_bundle` | Loads the pictures of COMMON\\name.NBD as textures, each under the number written inside it; ids gets the numbers registered (up to 7, ended by -1) |
| `load_nbd_model_sections` | Loads a model from COMMON\\name.NBD (its textures from number id): its parts, unless the number in the low part of flags (flags & 0x7F, 0 to 127) is below 2; ... |
| `build_model_from_nbd_header` | Builds the model of a bundle already in memory, without its motion |

### [overlay_patch.c](overlay_patch.c)

| Function | What it does |
|---|---|
| `apply_overlay_patch` | apply_overlay_patch: applies the game's downloaded update to a program part that has just been loaded |

### [overlay_startup.c](overlay_startup.c)

| Function | What it does |
|---|---|
| `MWo3_Init` | MWo3_Init: gets a program part that has just been loaded ready to run |

### [overlays.c](overlays.c)

| Function | What it does |
|---|---|
| `load_mwo_image_and_init` | Copies an overlay (a program part loaded from the disc only while it is needed, as the game moves between its big parts) just read from the disc to the address ... |
| `read_whole_file_polled` | Reads a whole file from the disc into buf, waiting until it is open and then until it is read (no other work goes on meanwhile) |
| `load_overlay` | Loads overlay ovl (the numbers are at the top of this file) into its memory range and notes it there |
| `is_overlay_loaded` | Answers 1 when overlay id is in the range slot names (0 the one at 0x540000, 1 the one at 0x820000, 2 the network overlay last loaded), else 0 |
| `load_netdnas_overlay` | Loads overlay 4 (NETDNAS, the online disc check) and notes it as the network overlay to come back to |
| `load_overlay_5_and_record` | Loads overlay 5 (NETHTTP, the web pages) and notes it as the network overlay to come back to |

### [power_off.c](power_off.c)

| Function | What it does |
|---|---|
| `ps2HddPowerOffSet` | Sets up the safe power-off: makes the semaphore (a signal one thread waits on and another gives), starts PowerOffThread waiting on it, and asks the CD/DVD ... |
| `PowerOffThread` | File 2's power-off thread |
| `PowerOffHandler` | Wakes the power-off thread; the CD/DVD library calls it when the player presses the power button |
| `end_power_off_thread` | Takes the safe power-off down again before the game leaves for the disc's network settings program (yn_scecom_reboot): stops the library's call, ends the ... |

Made by `tools/signs.py`.
