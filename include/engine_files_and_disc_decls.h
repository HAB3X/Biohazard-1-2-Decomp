/* BOTH GAMES | include > engine_files_and_disc_decls.h */
#ifndef ENGINE_FILES_AND_DISC_DECLS_H
#define ENGINE_FILES_AND_DISC_DECLS_H

#include "common.h"
#include "model.h"
#include "task.h"

void apply_overlay_patch(s32 id);
void begin_resource_root_switch(s32 hdd);
void build_disc_path(char *dst, const char *name);
void build_hdd_file_path(char *dst, const char *name);
void build_model_from_nbd_header(Slot1468 *m, void *buf, u8 mode, s16 *tex);
void build_partition_name(char *dst, const char *name, s32 key);
void check_game_file_sizes(void);
s32 delete_game_partition(void);
s32 delete_hdd_partition(void);
void empty_adjacent_archive_startup_hook(void);
void empty_room_archive_hook(void);
void end_power_off_thread(void);
s32 find_data_archive_member(const char *path);
s32 get_file_length(const char *name);
/* What get_install_check_result answers about the hard disk. */
enum HddCheckResult {
    HDD_CHECK_INSTALLED = 0,
    HDD_CHECK_NO_DISK = -1,         /* missing or unusable */
    HDD_CHECK_NOT_FORMATTED = -2,
    HDD_CHECK_NOT_INSTALLED = -4,
    HDD_CHECK_OUT_OF_DATE = -6      /* the game has its place on the disk, but what is there is not right */
};
s32 get_install_check_result(void);
s32 is_overlay_loaded(s32 id, s32 slot);
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags);
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 id, s32 mode, u32 flags, s32 motion);
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base);
void load_nested_archive_partition(const char *name, void *ptinfo, s32 ptid, s32 afs);
void load_netbio_partitions(void);
void load_netdnas_overlay(void);
#ifdef VERSION_F1_US
void load_online_overlay(s32 second);   /* 0: overlay 4, else overlay 5 */
#endif
void load_overlay(u32 ovl);
void load_overlay_5_and_record(void);
void load_room_nbd_bundle(u8 scenario, u8 room, u8 variant);
s32 mount_hdd_partition_pfs0(s32 mode);
void ps2HddPowerOffSet(void);
s32 read_default_archive_member(const char *name, void *buf);
s32 read_room_file_by_number(s32 n, void *buf);
void reset_host_file_system(const char *host, const char *prefix);
s32 run_hdd_check_screen(Task *t);
/* What run_hdd_install_step answers about the copy to the hard disk. */
enum HddInstallResult {
    HDD_INSTALL_RUNNING = 1,
    HDD_INSTALL_DONE = 0,
    HDD_INSTALL_NO_ROOM = -3,       /* no layout of partitions fits the disk */
    HDD_INSTALL_DISK_ERROR = -5,    /* a read or write failed */
    HDD_INSTALL_FAILED = -99        /* any other error */
};
s32 run_hdd_install_step(f32 *out);
void select_room_archive(u32 scenario);
s32 service_resource_root_switch(void);
void set_up_files_and_sound(void);
void set_up_hdd_driver_stack(void);
void switch_file_source_hdd_or_disc(s32 hdd);
s32 unmount_pfs0(void);

#endif
