/* Disc file helpers: build "cdrom0:\NAME;1" paths and query file sizes. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_349E20 func_00349E20
#endif
#include "common.h"

extern char D_00224268[];   /* "cdrom0:" */
extern char D_00224270[];   /* ";1" */
extern char D_00232210[];   /* "cdrom0:\\%s;1" */
extern char D_00232220[];   /* "pfs0:%s" */
extern s32 D_0023BAF4;      /* non-zero: hold the disc lock around file access */

#include "sce.h"
#include "options.h"

extern s32 D_00306678[];
extern u8 D_003065A1[];
typedef struct {
    u8 state;
    u8 unk1[3];
    s32 wait;
} HddSwitch;
void stop_three_stream_channels_in_status_three_candidate(void);
void func_349E20(void);
void func_001BC600(s32 hdd);
extern s32 D_0023BBB8;
extern u8 D_00306670[], D_00306671[], D_00306672[], D_00306673[];
void ADXM_Lock(void);                              /* disc lock */
void ADXM_Unlock(void);                              /* disc unlock */

extern char D_002321B0[];   /* "PP.SLPM-65428..NETBIO" (the HDD partition) */
extern char D_00232208[];   /* "pfs0:" */
s32 sceUmount(const char *name);
s32 sceMount(const char *dev, const char *blockdev, s32 flag, void *arg, s32 len);
extern char D_00232228[];   /* "hdd0:%s," */
s32 sceRemove(const char *path);
extern s32 D_00239FE0;      /* hdd0: status (0: there) */
extern s32 D_0023BBB4;      /* the game's partition: 0 none, 1 ok, 2 broken */
extern s32 D_0023BBB8;      /* files come from the HDD */
extern char D_002321E8[];   /* "HST:" */
extern char D_002321F0[];   /* a backslash */
extern char D_002321F8[];   /* "HST:pfs0:" */
extern u8 D_00306647[];     /* (D_00306590 + 0xB7, past the struct as the header has it) */
s32 unmount_pfs_zero_through_file_rpc_path_operation_twenty_one(void);
void func_001A7F90(const char *host, const char *prefix);
void func_001A8BD0(void);

/* Size in bytes of a file on the disc, 0 if it doesn't exist. */
/* likely: flFileLength (medium; MH1 flFileLength with an optional disc lock added) */
s32 func_001A8300(const char *name) {
    char path[0x800];
    char *p;
    s32 fd, size;

    strcpy(path, D_00224268);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, D_00224270);
    if (D_0023BAF4 != 0) {
        ADXM_Lock();
    }
    if ((fd = sceOpen(path, 1)) < 0) {
        if (D_0023BAF4 != 0) {
            ADXM_Unlock();
        }
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    if (D_0023BAF4 != 0) {
        ADXM_Unlock();
    }
    return size;
}

/* "cdrom0:\NAME;1", with NAME upper-cased */
void format_disc_resource_path_and_uppercase_filename_suffix(char *dst, const char *name) {
    sprintf(dst, D_00232210, name);
    strupr(dst + 8);
}

/* "pfs0:NAME" (HDD install) */
void format_pfs_zero_resource_path(char *dst, const char *name) {
    sprintf(dst, D_00232220, name);
}

/* "hdd0:<name>," and an 8-character password made from key (digits and letters). */
void format_hdd_partition_path_with_deterministic_eight_character_suffix(char *dst, const char *name, s32 key) {
    s32 n;
    char *p;
    u16 k;
    u16 c;

    sprintf(dst, D_00232228, name);
    p = dst + strlen(dst);
    k = key;
    for (n = 0; n < 8;) {
        if (k == 0) {
            k = 1;
        }
        k = k * 0xB0 % 0xFF53;
        c = k & 0x7F;
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)) {
            *p++ = c;
            n++;
        }
    }
    *p = 0;
}

void begin_deferred_disc_or_pfs_resource_root_transition(s32 a) {
    D_00306678[0] = a;
    D_00306670[0] = 0;
    D_00306671[0] = 0;
    D_00306672[0] = 0;
    D_00306673[0] = 0;
}

/* Switches the files' source to D_00306678 (0 disc, 1 HDD): 0 when there's nothing to switch or it's done,
   1 while switching, -1 when it failed. */
s32 service_deferred_resource_root_switch_with_twenty_call_delay_and_result_latch(void) {
    HddSwitch *s = (HddSwitch *)D_00306670;

    switch (D_00306670[0]) {
    case 0:
        if (D_00306678[0] == 1 && D_003065A1[0] == 2) {
            return 0;
        }
        if (D_00306678[0] == 0 && D_003065A1[0] == 3) {
            return 0;
        }
        s->state = 2;
        break;
    case 1:
        break;
    case 2:
        stop_three_stream_channels_in_status_three_candidate();
        func_349E20();
        s->wait = 0x14;
        s->state++;
        break;
    case 3:
        if (--s->wait == 0) {
            func_001BC600(D_00306678[0]);
            if (D_0023BBB8 != D_00306678[0]) {
                s->state = 0x63;
            } else {
                s->wait = 0x14;
                s->state++;
            }
        }
        break;
    case 4:
        return 0;
    case 0x63:
        return -1;
    }
    return 1;
}

/* Mounts the game's HDD partition as pfs0: (flag 4 added to mode). */
s32 mount_named_hdd_partition_at_pfs_zero_with_original_mode_bits(s32 mode) {
    char path[0x100];

    format_hdd_partition_path_with_deterministic_eight_character_suffix(path, D_002321B0, 0x1234);
    return sceMount(D_00232208, path, mode | 4, NULL, 0);
}

s32 unmount_pfs_zero_through_file_rpc_path_operation_twenty_one(void) {
    return sceUmount(D_00232208);
}

/* Deletes the game's HDD partition. */
s32 probe_deterministically_named_hdd_partition_path_operation_six(void) {
    char path[0x100];

    format_hdd_partition_path_with_deterministic_eight_character_suffix(path, D_002321B0, 0x1234);
    return sceRemove(path);
}

/* Deletes the game's HDD partition and forgets it: 0 done, -4 for sceRemove's -2, -1 for -0x13, else -0x63. */
s32 clear_hdd_install_state_and_translate_partition_probe_errors(void) {
    D_0023BBB4 = 0;
    switch (probe_deterministically_named_hdd_partition_path_operation_six()) {
    case 0:
        break;
    case -2:
        return -4;
    case -0x13:
        return -1;
    default:
        return -0x63;
    }
    return 0;
}

/* Switches the files' source to the HDD (hdd 1) or back to the disc (0), when an HDD with the game's partition is
   there: mounts or unmounts it, sets the file system up again, and notes the result in the options (unk10[1]:
   0 no HDD, 1 no partition, 2 from the HDD, 3 from the disc). */
void func_001BC600(s32 hdd) {
    if (D_00239FE0 == 0) {
        if (D_0023BBB4 == 1) {
            if (D_0023BBB8 != hdd) {
                if (hdd == 0) {
                    if (unmount_pfs_zero_through_file_rpc_path_operation_twenty_one() < 0) {
                        return;
                    }
                    func_001A7F90(NULL, D_002321E8);
                } else {
                    if (mount_named_hdd_partition_at_pfs_zero_with_original_mode_bits(1) < 0) {
                        return;
                    }
                    func_001A7F90(D_002321F0, D_002321F8);
                }
                func_001A8BD0();
                D_0023BBB8 = hdd;
                D_00306647[0] = hdd;
                if (hdd == 0) {
                    D_00306590.unk10[1] = 3;
                } else {
                    D_00306590.unk10[1] = 2;
                }
                return;
            }
        } else {
            D_00306590.unk10[1] = 1;
            D_00306647[0] = 0;
        }
    } else {
        D_00306590.unk10[1] = 0;
        D_00306647[0] = 0;
    }
}
