/* Boot: the hard disk check, and the job that installs the game onto the HDD (the game can run from there):
   it creates the game's partition and copies the files in D_00217390. */
#include "task.h"
#include "options.h"

typedef struct HddFile {
    char *name;         /* 0x0 */
    s32 discSize;       /* 0x4 */
    s32 hddSize;        /* 0x8 */
} HddFile;

/* The install job: one step of D_00217420 a frame, by unk0. */
typedef struct {
    s32 unk0;           /* 0x00: step */
    s32 unk4;           /* 0x04: step within the file copy */
    s32 unk8;           /* 0x08: result: 1 busy, 0 done, else an error */
    u8 *unkC;           /* 0x0C: work buffer, right after the job */
    s32 unk10;          /* 0x10: the partition's cluster size */
    s32 unk14;          /* 0x14: bytes copied a call */
    HddFile *files;     /* 0x18 */
    s32 count;          /* 0x1C: files */
    s32 sectors;        /* 0x20: sectors the files need */
    s32 unk24;          /* 0x24: file being copied */
    s32 unk28;          /* 0x28: file read from */
    s32 unk2C;          /* 0x2C: file written to */
    s32 unk30;          /* 0x30: bytes done of this file; before the copy, the first loaded file's size */
    s32 unk34;          /* 0x34: bytes of clusters done */
    f32 unk38;          /* 0x38: percentage done */
    u8 *unk3C;          /* 0x3C: the second loaded file */
    s32 unk40;          /* 0x40: its size */
} HddJob;               /* 0x44 */

typedef struct {
    s32 unk0;           /* 0x00: partitions of this size */
    s32 unk4;           /* 0x04: one more fits in the free space */
    u32 unk8;           /* 0x08: both */
    u32 sectors;        /* 0x0C */
    char name[0x10];    /* 0x10: the size as hdd0: takes it, "128M" or "2G" */
} HddPartSize;

/* sceDread's entry (the fields used) */
typedef struct {
    u32 mode;           /* 0x00 */
    u32 attr;           /* 0x04 */
    u32 size;           /* 0x08 */
    u8 unkC[0x40 - 0xC];
    char name[0x100];   /* 0x40 */
    u32 unk140;
} IoDirent;

extern HddJob *D_0023BBBC;
extern void (*D_00217420[])(HddJob *job);
extern HddFile D_00217390[];
extern HddPartSize D_00306690[26];
extern u32 D_0023BBCC;          /* sizes counted */
extern s8 *D_002173B0[];        /* layouts: partitions needed per size, -1 ends each */
extern s8 *D_002173E0[];        /* layouts: sub-partitions to add per size */
extern char *D_00217408[];      /* names of the files written from the second loaded pack */
extern char *D_00239FD8, *D_00239FDC;   /* the two files loaded off the disc */
extern s32 D_0023BBC4;          /* largest partition size of the chosen layout */
extern s32 D_0023BBC8;          /* chosen layout */
extern char D_00232180[];       /* "hdd0:" */
extern char D_00232188[];       /* "pfs:" */
extern char D_002321A0[], D_002321A8[];     /* "%dG", "%dM" */
extern char D_002321B0[];       /* the game's partition */
extern char D_002321C8[], D_002321D8[];

extern s32 D_00239FE0;      /* HDD found by the IOP set-up: 0 yes, 1 unformatted?, 2/3 none */
extern s32 D_0023BBB4;      /* the game's partition: 0 none, 1 ok, 2 broken */
extern u16 D_003064D0[];    /* player 1's buttons pressed (Ctrl.pressed) */
extern u32 *D_002180B0[];   /* messages */

s32 sceOpen(const char *name, s32 flag, ...);
s32 sceClose(s32 fd);
s32 sceLseek(s32 fd, s32 offset, s32 whence);
s32 sceRead(s32 fd, void *buf, s32 size);
s32 sceWrite(s32 fd, const void *buf, s32 size);
s32 sceMkdir(const char *name, s32 mode);
s32 sceFormat(const char *name, const char *blockdev, void *arg, s32 len);
s32 sceIoctl2(s32 fd, s32 cmd, void *arg, u32 arglen, void *buf, u32 buflen);
s32 sceDevctl(const char *name, s32 cmd, void *arg, u32 arglen, void *buf, u32 buflen);
s32 sceDopen(const char *name);
s32 sceDread(s32 fd, IoDirent *buf);
s32 sceDclose(s32 fd);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
void format_disc_resource_path_and_uppercase_filename_suffix(char *dst, const char *name);
void format_pfs_zero_resource_path(char *dst, const char *name);
void format_hdd_partition_path_with_deterministic_eight_character_suffix(char *dst, const char *name, s32 key);
s32 clear_hdd_install_state_and_translate_partition_probe_errors(void);
s32 probe_deterministically_named_hdd_partition_path_operation_six(void);
s32 mount_named_hdd_partition_at_pfs_zero_with_original_mode_bits(s32 mode);
s32 unmount_pfs_zero_through_file_rpc_path_operation_twenty_one(void);
void set_active_font_draw_order_word78_candidate(s32 z);
void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
void set_active_font_palette_index_word_candidate(s32 clut);
void func_001BC600(s32 install);
void draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(u32 *msg, s32 x, s32 y);
void latch_hdd_install_minus_five_or_generic_error_and_cleanup(HddJob *job, s32 err);
void abort_hdd_install_close_nonzero_global_handles_and_reprobe(HddJob *job, s32 err);

/* Notes the size of each of the game's files on the disc and, when the HDD partition mounts, on it:
   D_0023BBB4 becomes 2 when one differs. */
void func_001BB6F0(void) {
    char path[0x100];
    HddFile *f = D_00217390;
    s32 fd;

    if (mount_named_hdd_partition_at_pfs_zero_with_original_mode_bits(1) >= 0) {
        D_0023BBB4 = 1;
    }
    for (; f->name != NULL; f++) {
        format_disc_resource_path_and_uppercase_filename_suffix(path, f->name);
        while ((fd = sceOpen(path, 1, 0)) < 0) {
        }
        f->discSize = sceLseek(fd, 0, 2);
        sceClose(fd);
        if (D_0023BBB4 == 1) {
            format_pfs_zero_resource_path(path, f->name);
            if ((fd = sceOpen(path, 1, 0)) >= 0) {
                f->hddSize = sceLseek(fd, 0, 2);
                sceClose(fd);
            }
            if (f->hddSize != f->discSize) {
                D_0023BBB4 = 2;
            }
        }
    }
    if (D_0023BBB4 != 0) {
        unmount_pfs_zero_through_file_rpc_path_operation_twenty_one();
    }
}

/* Counts the HDD's partitions by size (from 128 MB up to the largest allowed) and how many more of each
   would fit in the free space. */
s32 func_001BB800(void) {
    IoDirent ent;
    s32 dir;
    s32 total;
    u32 max;
    u32 used;
    u32 *entSize;
    u32 count;
    HddPartSize *p;
    u32 i;
    u32 size;
    u32 last;
    u32 n;

    D_0023BBCC = 0;
    memset(D_00306690, 0, sizeof(D_00306690));
    if ((total = sceDevctl(D_00232180, 0x4802, NULL, 0, NULL, 0)) < 0) {
        return total;
    }
    if ((s32)(max = sceDevctl(D_00232180, 0x4801, NULL, 0, NULL, 0)) < 0) {
        return max;
    }
    for (size = 0x40000; size <= max; size <<= 1) {
        D_00306690[D_0023BBCC].sectors = size;
        if (size >= 0x200000) {
            sprintf(D_00306690[D_0023BBCC].name, D_002321A0, size >> 21);
        } else {
            sprintf(D_00306690[D_0023BBCC].name, D_002321A8, size >> 11);
        }
        D_0023BBCC++;
    }
    if ((dir = sceDopen(D_00232180)) < 0) {
        return dir;
    }
    used = 0;
    /* match: through a pointer, so its address stays in a register across the loop */
    entSize = &ent.size;
    while (sceDread(dir, &ent) > 0) {
        used += *entSize;
        if (ent.mode == 0) {
            count = D_0023BBCC;
            for (i = 0; i < count; i++) {
                p = &D_00306690[i];
                if (*entSize == p->sectors) {
                    p->unk0++;
                    p->unk8++;
                }
            }
        }
    }
    sceDclose(dir);
    last = D_0023BBCC - 1;
    do {
        for (n = last, size = max; size >= 0x40000; n--, size >>= 1) {
            if (used % size == 0 && used + size < total) {
                used += size;
                D_00306690[n].unk4++;
                D_00306690[n].unk8++;
                break;
            }
        }
    } while (size >= 0x40000);
    return 0;
}

s32 func_001BBA60(void) {
    switch (D_00239FE0) {
    case 1:
        return -2;
    case 2:
    case 3:
        return -1;
    }
    switch (D_0023BBB4) {
    case 2:
        return -6;
    case 0:
        return -4;
    }
    return 0;
}

/* Sets up the HDD install job in job: counts the files and the sectors they need, in clusters of unk10
   bytes, plus room for four more. */
void initialize_hdd_install_context_and_sector_progress_denominator(HddJob *job) {
    HddFile *f;

    D_0023BBBC = job;
    memset(job, 0, sizeof(HddJob));
    job->unk8 = 1;
    job->unkC = (u8 *)job + 0x100;
    job->files = D_00217390;
    job->unk10 = 0x20000;
    job->unk14 = 0x20000;
    for (f = job->files; f->name != NULL; f++) {
        job->count++;
        job->sectors += job->unk10 / 512;
        job->sectors += (f->discSize + job->unk10 - 1) / job->unk10 * job->unk10 / 512;
    }
    job->sectors += job->unk10 / 512;
    job->sectors += job->unk10 / 512;
    job->sectors += job->unk10 / 512;
    job->sectors += job->unk10 / 512;
}

#ifdef VERSION_F2
extern u8 D_003065CD[];         /* (Options) the language */
extern u32 **D_0021ECA0[];      /* per language */

u32 *get_hdd_install_message_pointer_group_unchecked_candidate(s32 id) {
    return D_0021ECA0[D_003065CD[0]][id];
}
#else
u32 *get_hdd_install_message_pointer_group_unchecked_candidate(s32 id) {
    return D_002180B0[id];
}
#endif

/* 0: carry on, 1: still here */
s32 func_001BB210(Task *t) {
    u16 pressed = D_003064D0[0];

    set_active_font_draw_order_word78_candidate(-2);
    set_active_font_line_and_glyph_advance_size_candidate(20);
    set_active_font_palette_index_word_candidate(0);
    switch (t->count) {
    case 0:
        switch (func_001BBA60()) {
        case 0:
            t->count++;
            t->unkB[0] = 0;
            break;
        case -1:
            D_00306590.unk10[1] = 0;
            return 0;
        case -4:
            D_00306590.unk10[1] = 1;
            return 0;
        case -2:
            D_00306590.unk10[1] = 0;
            t->count = 0x5A;
            t->unkB[0] = 0x20;
            break;
        case -6:
            D_00306590.unk10[1] = 1;
            t->count = 0x5B;
            t->unkB[0] = 0x20;
            break;
        }
        break;
    case 1:
        func_001BC600(1);
        D_00306590.unk10[1] = 2;
        return 0;
    case 0x5A:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
                return 0;
            }
            draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(get_hdd_install_message_pointer_group_unchecked_candidate(2), 0x30, 0x188);
        }
        draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(get_hdd_install_message_pointer_group_unchecked_candidate(7), 0x30, 0x138);
        break;
    case 0x5B:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
                return 0;
            }
            draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(get_hdd_install_message_pointer_group_unchecked_candidate(2), 0x30, 0x188);
        }
        draw_message_line_list_expanding_fixed_space_token_and_truncating_return_marker_candidate(get_hdd_install_message_pointer_group_unchecked_candidate(6), 0x30, 0x138);
        break;
    }
    return 1;
}

/* Runs the current job's step (D_00217420 by its state); its +0x38 to out, its +8 returned. -1: no job. */
s32 service_hdd_install_phase_and_export_progress_and_status(f32 *out) {
    HddJob *job = D_0023BBBC;

    if (job == NULL) {
        return -1;
    }
    D_00217420[job->unk0](job);
    *out = job->unk38;
    return job->unk8;
}

void latch_hdd_install_minus_five_or_generic_error_and_cleanup(HddJob *job, s32 err) {
    if (err == -5) {
        job->unk8 = -5;
    } else {
        job->unk8 = -99;
    }
    abort_hdd_install_close_nonzero_global_handles_and_reprobe(job, err);
}

/* Steps the job: an answer other than 0 and -2 ends it with that error, otherwise the step counts on. */
void advance_hdd_install_after_partition_probe_zero_or_minus_two(HddJob *job) {
    s32 r;

    switch (r = probe_deterministically_named_hdd_partition_path_operation_six()) {
    case 0:
    case -2:
        break;
    default:
        latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
        return;
    }
    job->unk0++;
}

/* Install step: counts the HDD's partitions, then picks the first layout in D_002173B0 whose counts of each
   size (-1 ends the list) fit them; -3 when none does. */
void func_001BBDC0(HddJob *job) {
    s32 r;
    s8 **list;
    s8 *p;
    s32 i;
    s32 n;

    if ((r = func_001BB800()) != 0) {
        latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
        return;
    }
    D_0023BBC8 = 0;
    for (list = D_002173B0;; D_0023BBC8++) {
        if ((p = *list++) == NULL) {
            job->unk8 = -3;
            return;
        }
        for (i = 0;; i++) {
            if ((n = *p++) < 0) {
                break;
            }
            if (n > D_00306690[i].unk8) {
                break;
            }
        }
        D_0023BBC4 = i - 1;
        if (n < 0) {
            break;
        }
    }
    job->unk0++;
}

/* Install step: loads two files off the disc into the job's buffer, the second on the next 64 bytes. */
void func_001BBE80(HddJob *job) {
    char path[0x100];
    s32 fd;
    s32 size;
    s32 size2;
    s32 fd2;
    s32 r;

    format_disc_resource_path_and_uppercase_filename_suffix(path, D_00239FD8);
    if ((fd = sceOpen(path, 1, 0)) >= 0) {
        size = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        sceRead(fd, job->unkC, size);
        sceClose(fd);
        job->unk30 = size;
        job->unk3C = job->unkC + (size + 0x3F) / 64 * 64;
        format_disc_resource_path_and_uppercase_filename_suffix(path, D_00239FDC);
        /* match: the first uses read the call's result, later ones the saved descriptor */
        if ((r = fd2 = sceOpen(path, 1, 0)) < 0) {
            latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
            return;
        }
        size2 = sceLseek(r, 0, 2);
        sceLseek(fd2, 0, 0);
        sceRead(fd2, job->unk3C, size2);
        sceClose(fd2);
        job->unk40 = size2;
        job->unk0++;
    }
}

/* Install step: creates the game's partition from the largest size chosen, adds the others as sub-partitions
   and writes the first loaded file into it. */
void func_001BBFC0(HddJob *job) {
    char arg[0x80];
    char name[0x80];
    s8 *counts = D_002173E0[D_0023BBC8];
    s32 i = D_0023BBC4;
    s32 fd;
    s32 n;
    char *sub;
    s32 r;

    format_hdd_partition_path_with_deterministic_eight_character_suffix(name, D_002321B0, 0x1234);
    sprintf(arg, D_002321C8, name, D_00306690[i].name);
    if ((r = sceOpen(arg, 0x203)) < 0) {
    fail:
        latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
        return;
    }
    fd = r;
    while (--i >= 0) {
        n = counts[i];
        sub = D_00306690[i].name;
        for (; n > 0; n--) {
            if ((r = sceIoctl2(fd, 0x6801, sub, strlen(sub) + 1, NULL, 0)) < 0) {
                sceClose(fd);
                goto fail;
            }
        }
    }
    sceWrite(fd, job->unkC, job->unk30);
    sceClose(fd);
    job->unk0++;
}

/* Install step: formats the partition and mounts it, then starts the file copy. */
void format_created_hdd_partition_mount_it_and_reset_copy_progress(HddJob *job) {
    char path[0x100];
    s32 r;

    format_hdd_partition_path_with_deterministic_eight_character_suffix(path, D_002321B0, 0x1234);
    if ((r = sceFormat(D_00232188, path, &job->unk10, 4)) < 0) {
    fail:
        latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
        return;
    }
    if (mount_named_hdd_partition_at_pfs_zero_with_original_mode_bits(0) < 0) {
        goto fail;
    }
    job->unk0++;
    job->unk4 = 0;
    job->unk24 = 0;
    job->unk28 = 0;
    job->unk2C = 0;
    job->unk34 = 0;
    job->unk38 = 0.0f;
}

/* Install step: makes a directory and writes into it each file of the second loaded pack. */
void create_installed_resource_directory_and_write_bundle_descriptor_files(HddJob *job) {
    char path[0x80];
    s32 i;
    s32 count;
    s32 offset;
    s32 size;
    s32 *e;
    s32 r;

    strcpy(path, D_002321D8);
    r = sceMkdir(path, 0x1FF);
    if (r < 0) {
    fail:
        latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
        return;
    }
    e = (s32 *)job->unk3C;
    i = 0;
    count = e[1];
    for (e += 2; i < count; i++) {
        offset = *e++;
        size = *e++;
        format_pfs_zero_resource_path(path, D_00217408[i]);
        if ((r = sceOpen(path, 0x602, 0x1B6)) < 0) {
            goto fail;
        }
        job->unk2C = r;
        sceWrite(job->unk2C, job->unk3C + offset, size);
        sceClose(job->unk2C);
    }
    job->unk0++;
}

/* Install step: copies the game's files from the disc, one block of unk14 bytes a call, keeping the
   percentage done in unk38. */
void copy_disc_resource_files_to_hdd_in_chunks_and_publish_percentage(HddJob *job) {
    char path[0x100];
    HddFile *f;
    s32 r;
    s32 n;

    switch (job->unk4) {
    case 0:
        f = &job->files[job->unk24];
        format_disc_resource_path_and_uppercase_filename_suffix(path, f->name);
        if ((r = sceOpen(path, 1, 0)) < 0) {
        fail:
            latch_hdd_install_minus_five_or_generic_error_and_cleanup(job, r);
            break;
        }
        job->unk28 = r;
        format_pfs_zero_resource_path(path, f->name);
        if ((r = sceOpen(path, 0x602, 0x1B6)) < 0) {
            goto fail;
        }
        job->unk2C = r;
        job->unk4++;
        job->unk30 = 0;
        break;
    case 1:
        f = &job->files[job->unk24];
        if ((r = sceRead(job->unk28, job->unkC, job->unk14)) < 0) {
            goto fail;
        }
        n = r;
        if ((r = sceWrite(job->unk2C, job->unkC, n)) < 0) {
            goto fail;
        }
        job->unk30 += n;
        job->unk34 += n;
        job->unk38 = 100.0f * ((f32)job->unk34 / (f32)(job->sectors << 9));
        if (job->unk30 >= f->discSize) {
            f->hddSize = f->discSize;
            job->unk34 = (job->unk34 + job->unk10 - 1) / job->unk10 * job->unk10;
            job->unk4++;
        }
        break;
    case 2:
        sceClose(job->unk28);
        sceClose(job->unk2C);
        job->unk28 = 0;
        job->unk2C = 0;
        if (++job->unk24 < job->count) {
            job->unk4 = 0;
        } else {
            if ((r = unmount_pfs_zero_through_file_rpc_path_operation_twenty_one()) < 0) {
                goto fail;
            }
            job->unk0++;
        }
        break;
    }
}

/* Install step: done. */
void complete_hdd_install_and_publish_status_zero_progress_hundred(HddJob *job) {
    D_0023BBB4 = 1;
    job->unk8 = 0;
    job->unk38 = 100.0f;
}

void abort_hdd_install_close_nonzero_global_handles_and_reprobe(HddJob *arg, s32 err) {
    HddJob *job;

    D_0023BBB4 = 2;
    job = D_0023BBBC;
    if (job != NULL) {
        if (job->unk28 != 0) {
            sceClose(job->unk28);
        }
        if (job->unk2C != 0) {
            sceClose(job->unk2C);
        }
        unmount_pfs_zero_through_file_rpc_path_operation_twenty_one();
        clear_hdd_install_state_and_translate_partition_probe_errors();
    }
}
