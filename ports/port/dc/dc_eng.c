/*
 * dc_eng.c  The Dreamcast version in English, from Derek Pascarella's English patch (release 1.2) as the player
 * has it: its .dcp, a zip of VCDIFF deltas, applied once to the disc's own files and packed beside them in
 * CVS2ENG.PAK. Nothing of the patch is in the port: only the sizes and CRC-32s that say it is the one these tables
 * are for, and where its program changes the game's text and tables (dc_eng_program)
 */

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"

int host_english;
int host_english_found;

/* the game's files the patch changes: its delta's size and CRC in the .dcp, the disc's file and the result (sizes
   and CRC-32s); the rest of the .dcp is the disc's web browser's, which the port doesn't run. The mode select's
   textures (DC10TEX) are made and checked but not packed: they name the patch's Bonus Mode, and the port keeps the
   network menu, as the disc names it */
#define KEPT "DC10TEX.BIN"
static const struct {
    const char* name;
    uint32_t delta_size, delta_crc, src_size, src_crc, out_size, out_crc;
} files[] = {
    { "1ST_READ.BIN", 13440, 0x4423A738u, 2387249, 0xC949640Fu, 2387249, 0x8ED7A371u },
    { KEPT, 41878, 0x30A7C0DFu, 42180, 0xD520F18Au, 45076, 0xA5DDD2A2u },
    { "DC12ETEX.BIN", 381856, 0x6AC1E470u, 473414, 0x77855E30u, 385720, 0x3E14B2D7u },
    { "DC14POL.BIN", 35, 0xC4ABC1E4u, 61096, 0x47FF4CEBu, 61096, 0xBF94EFA9u },
    { "DM01ETEX.BIN", 156442, 0x2AF8E5E7u, 200516, 0x0C705138u, 200516, 0xFC683C6Bu },
    { "DM02ETEX.BIN", 98279, 0x36BA3EDEu, 102730, 0xD27CA173u, 101438, 0xBE3F6E9Du },
    { "DM03ETEX.BIN", 671069, 0x885C09F5u, 780186, 0x4DCCCE17u, 780012, 0xF98FDA82u },
    { "DM04POL.BIN", 49, 0x1C4E4AB7u, 156368, 0x8C6918B8u, 156368, 0x810891DDu },
    { "DM40POL.BIN", 43, 0x91B8134Eu, 156448, 0xB553D3DEu, 156448, 0x5D3ABABEu },
    { "MESE_DM.BIN", 4816, 0xB4982126u, 17044, 0xCC447101u, 16916, 0xF45C1471u },
    { "MESE_WIN.BIN", 161097, 0x20FEBA9Fu, 25676, 0x30B61D15u, 242024, 0x4655685Eu },
    { "MESJ_WIN.BIN", 177254, 0x7F91E3EEu, 357888, 0xA625AB56u, 261288, 0x284248ABu },
    { "SPR_FSH.BIN", 33011, 0xF78A333Au, 79504, 0x1AEF8101u, 33174, 0x87F2170Au },
};
#define FILES (int)(sizeof files / sizeof files[0])

static uint32_t crc32_of(const uint8_t* p, uint32_t n) {
    static uint32_t table[256];
    uint32_t c = 0xFFFFFFFFu, i;
    int k;
    if (table[1] == 0) {
        for (i = 0; i < 256; i++) {
            uint32_t v = i;
            for (k = 0; k < 8; k++) {
                v = v & 1 ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            }
            table[i] = v;
        }
    }
    for (i = 0; i < n; i++) {
        c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

/* a member's name in the .dcp, as naomi_zip matches it: in lower case */
static const char* delta_name(int i) {
    static char name[40];
    int k;
    snprintf(name, sizeof name, "%s.xdelta", files[i].name);
    for (k = 0; name[k] != 0; k++) {
        if (name[k] >= 'A' && name[k] <= 'Z') {
            name[k] = (char)(name[k] + 32);
        }
    }
    return name;
}

/* the zip is release 1.2's .dcp: each of the game's deltas there with its size and CRC */
static int is_patch(const NAOMI_ZIP* z) {
    int i;
    for (i = 0; i < FILES; i++) {
        if (!naomi_zip_has(z, delta_name(i), files[i].delta_size) || naomi_zip_crc(z, delta_name(i)) != files[i].delta_crc) {
            return 0;
        }
    }
    return 1;
}

static int ends_dcp(const char* name) {
    size_t n = strlen(name);
    return n > 4 && name[n - 4] == '.' && (name[n - 3] | 32) == 'd' && (name[n - 2] | 32) == 'c' && (name[n - 1] | 32) == 'p';
}

/* the first .dcp in dir that is the patch, into path */
static int find_in(const char* dir, char* path, size_t size) {
    DIR* d = opendir(dir);
    struct dirent* e;
    int found = 0;
    while (d != NULL && !found && (e = readdir(d)) != NULL) {
        NAOMI_ZIP* z;
        if (!ends_dcp(e->d_name) || snprintf(path, size, "%s/%s", dir, e->d_name) >= (int)size) {
            continue;
        }
        if ((z = naomi_zip_open(path)) != NULL) {
            found = is_patch(z);
            naomi_zip_close(z);
        }
    }
    if (d != NULL) {
        closedir(d);
    }
    return found;
}

const char* dc_eng_find(const char* disc_path) {
    static char path[1200];
    return find_in(disc_path, path, sizeof path) || find_in(host_save_path("."), path, sizeof path) ? path : NULL;
}

/* the disc's file read whole into buf (the game's RAM, before the game starts); its size, or -1 */
static long disc_file(const char* name, uint8_t* buf, long max) {
    long size;
    DC_FILE* f = dc_file_open(dc_gd_path(name), &size);
    long got;
    if (f == NULL) {
        return -1;
    }
    got = size <= max ? (long)dc_file_read(f, 0, buf, (size_t)size) : -1;
    dc_file_close(f);
    return got == size ? size : -1;
}

/* where the work is done: main RAM, which the game hasn't started in yet, cleared after */
#define OUT_AT 0x0C100000u      /* the files made, one after another (4.8 MB) */
#define SRC_AT 0x0C800000u      /* a disc file (up to 2.4 MB) */
#define DELTA_AT 0x0CC00000u    /* its delta (up to 0.7 MB) */
#define WORK_END 0x0D000000u

const char* dc_eng_install(const char* disc_path, const char* dcp, void (*progress)(uint32_t done, uint32_t total)) {
    static char why[300];
    const char* names[FILES];
    const uint8_t* data[FILES];
    uint32_t sizes[FILES], out = OUT_AT, total = 0, done = 0;
    int packed = 0;
    uint8_t* src = HOST_RAM(SRC_AT);
    uint8_t* delta = HOST_RAM(DELTA_AT);
    const char* err = NULL;
    NAOMI_ZIP* z = naomi_zip_open(dcp);
    int i;
    if (z == NULL || !is_patch(z)) {
        naomi_zip_close(z);
        return "it is not the English patch 1.2's .dcp";
    }
    dc_eng_unmount();       /* the disc's own files, not a pack made before */
    dc_gd_open(disc_path);
    for (i = 0; i < FILES; i++) {
        total += files[i].out_size;
    }
    for (i = 0; i < FILES && err == NULL; i++) {
        long n = disc_file(files[i].name, src, (long)(DELTA_AT - SRC_AT));
        const char* bad;
        if (n != (long)files[i].src_size || crc32_of(src, (uint32_t)n) != files[i].src_crc) {
            snprintf(why, sizeof why, "the disc's %s is not the one the patch is for (the Japanese disc, 1.001)",
                     files[i].name);
            err = why;
        } else if (files[i].delta_size > WORK_END - DELTA_AT || out + files[i].out_size > SRC_AT ||
                   !naomi_zip_read(z, delta_name(i), delta, files[i].delta_size, NULL)) {
            snprintf(why, sizeof why, "the patch's %s could not be read", delta_name(i));
            err = why;
        } else if ((bad = dc_vcdiff(src, (uint32_t)n, delta, files[i].delta_size, HOST_RAM(out), files[i].out_size)) !=
                       NULL ||
                   crc32_of(HOST_RAM(out), files[i].out_size) != files[i].out_crc) {
            snprintf(why, sizeof why, "the patch's %s did not apply (%s)", files[i].name, bad != NULL ? bad : "its CRC");
            err = why;
        } else {
            if (strcmp(files[i].name, KEPT) != 0) {
                names[packed] = files[i].name;
                data[packed] = HOST_RAM(out);
                sizes[packed++] = files[i].out_size;
            }
            out += (files[i].out_size + 31) & ~31u;
            done += files[i].out_size;
            if (progress != NULL) {
                progress(done >> 10, total >> 10);
            }
        }
    }
    naomi_zip_close(z);
    if (err == NULL) {
        err = dc_eng_pack(disc_path, packed, names, data, sizes);
    }
    memset(HOST_RAM(OUT_AT), 0, WORK_END - OUT_AT);
    host_log("english: %s", err == NULL ? "the patch's files made and packed" : err);
    return err;
}

/* the pack there, whole, with each of the patch's files the size it should be */
static int pack_good(void) {
    int i;
    for (i = 0; i < FILES; i++) {
        uint32_t lba, bytes;
        if (strcmp(files[i].name, KEPT) == 0 ? dc_eng_file(files[i].name, &lba, &bytes)
                                             : !dc_eng_file(files[i].name, &lba, &bytes) || bytes != files[i].out_size) {
            return 0;
        }
    }
    return 1;
}

int dc_eng_ready(const char* disc_path) {
    int ok;
    if (host_english) {
        return 1;       /* the running game reads it: left open */
    }
    ok = dc_eng_mount(disc_path) && pack_good();
    dc_eng_unmount();
    return ok;
}

/* the English program's data the C defines, by its address there (symbols_dc.txt): each is put in the game's own
   from the program's image in main RAM, which keeps the text its pointers point at */
#define IMAGE(a) ((uint8_t*)HOST_RAM((a) & 0x1FFFFFFFu))
enum {
    STREAM_TBL = 0x8C192DF4,        /* 623 FILE_DATA: the disc's files, some renamed and resized */
    CMD_LIST_TBL = 0x8C1BC478,      /* 48 lists of COMMAND_DATA (20 bytes, its first three words text) */
    EDIT_STR = 0x8C1BE13C,          /* char *[41] */
    CARD_MES = 0x8C1C031C,          /* char *[84] */
    VMS_NAME_TBL = 0x8C1C8ACC,      /* 28 char[18] */
    VMS_COMMENT_TBL = 0x8C1C8B3C,   /* 28 char[34] */
    PL_NAME_CODE = 0x8C1CB558,      /* char[48][8] */
    PL_NAME_JPN_MES = 0x8C1CB6D8,   /* char[48][12] */
};
/* the pointers of card_mes the English program moves; edit_str's all point at the image's text, as some of its
   lines grow past their room there and the next ones move on */
static const uint8_t card_moved[] = { 36, 48 };

_Static_assert(sizeof(char*) == 4, "the game's tables keep the SH-4's 4-byte pointers");

static uint32_t word_at(uint32_t a) {
    uint32_t v;
    memcpy(&v, IMAGE(a), 4);
    return v;
}

static char* place(const HOST_PROGRAM* program, uint32_t a) {
    const HOST_PLACE* p;
    for (p = program->place; p != NULL && p->address != 0; p++) {
        if (p->address == a) {
            return p->at;
        }
    }
    host_log("english: no place for the program's %08X (port/data/places_dc.txt)", (unsigned)a);
    return NULL;
}

/* the pointer at a in the image, as the host's pointer to the same text there */
static char* text_at(uint32_t a) {
    uint32_t v = word_at(a);
    return v != 0 ? (char*)IMAGE(v) : NULL;
}

/* the char arrays tbl's 28 pointers point at, size bytes each */
static void copy_named(char** host, uint32_t tbl, size_t size) {
    int i;
    for (i = 0; i < 28; i++) {
        memcpy(host[i], IMAGE(word_at(tbl + 4 * i)), size);
    }
}

/* the modules whose literals the patch changes: where their constants lie in the program (port/data/places_dc.txt
   has the same addresses for their literals in the host, port/tools/writable_strings.py) */
static const struct {
    uint32_t lo, hi;
} consts[] = {
    { 0x8C195EA0, 0x8C196120 }, /* vms_boot */
    { 0x8C196124, 0x8C1992C3 }, /* pause */
    { 0x8C199368, 0x8C199700 }, /* home_menu */
    { 0x8C1997A8, 0x8C199B72 }, /* groove_edit */
    { 0x8C199C90, 0x8C199EC9 }, /* col_edit */
    { 0x8C199EE8, 0x8C19A1AA }, /* opt_snd */
    { 0x8C19A1AC, 0x8C19A1CC }, /* opt_rank */
    { 0x8C19A2A8, 0x8C19A4A4 }, /* replay_menu */
    { 0x8C19A4A8, 0x8C19ADCF }, /* opt_card */
    { 0x8C1AB308, 0x8C1AB406 }, /* attract */
    { 0x8C1ADBFC, 0x8C1AE8B9 }, /* pl_nml */
};
/* literals left to the image's text: edit_str's that grow past their room or move, and those card_mes no longer
   points at */
static const uint32_t moved[] = { 0x8C1999A0, 0x8C1999AC, 0x8C1999E4, 0x8C1999F4, 0x8C199A04, 0x8C199A1C, 0x8C19A7B4,
                                  0x8C19A87C };

static int was_moved(uint32_t a) {
    size_t i;
    for (i = 0; i < sizeof moved / sizeof moved[0]; i++) {
        if (moved[i] == a) {
            return 1;
        }
    }
    return 0;
}

/* the English text of each literal the patch changes, written over the host's literal of the same Japanese text in
   that module, where it fits the room SHC's layout gives it; any other is left Japanese and said in the log. The
   disc's own program, for the Japanese, is read into main RAM the game hasn't started in, and cleared after */
static void put_strings(const HOST_PROGRAM* program) {
    uint8_t* jp = HOST_RAM(SRC_AT);
    int put = 0, left = 0;
    long n;
    size_t m;
    dc_eng_hold(1);
    n = disc_file("1ST_READ.BIN", jp, (long)(DELTA_AT - SRC_AT));
    dc_eng_hold(0);
    if (n != (long)files[0].src_size || crc32_of(jp, (uint32_t)n) != files[0].src_crc) {
        host_log("english: the disc's 1ST_READ.BIN is not the one the patch is for: the menus' text stays Japanese");
        memset(jp, 0, DELTA_AT - SRC_AT);
        return;
    }
    for (m = 0; m < sizeof consts / sizeof consts[0]; m++) {
        char** host = (char**)place(program, consts[m].lo);
        uint32_t a = consts[m].lo;
        while (host != NULL && a < consts[m].hi) {
            const char* j = (const char*)jp + (a - 0x8C010000u);
            const char* e = (const char*)IMAGE(a);
            size_t len = strnlen(j, consts[m].hi - a), room = (len + 4) & ~3u, elen = strnlen(e, room), k;
            if (memcmp(j, e, room) != 0 && !was_moved(a)) {
                for (k = 0; host[k] != NULL && strcmp(host[k], j) != 0; k++) {
                }
                if (elen == room || host[k] == NULL || elen + 1 > ((strlen(host[k]) + 4) & ~3u)) {
                    if (left++ < 20) {
                        host_log("english: the literal at %08X left Japanese (%s)", (unsigned)a,
                                 elen == room      ? "the patch's isn't one text there"
                                 : host[k] == NULL ? "no literal of its text here"
                                                   : "too long for it here");
                    }
                } else {
                    size_t hroom = (strlen(host[k]) + 4) & ~3u;
                    memcpy(host[k], e, elen);
                    memset(host[k] + elen, 0, hroom - elen);
                    put++;
                }
            }
            a = (uint32_t)(a + len + 4) & ~3u;
        }
    }
    memset(jp, 0, DELTA_AT - SRC_AT);
    host_log("english: %d of the program's literals in English, %d left Japanese", put, left);
}

int dc_eng_program(const HOST_PROGRAM* program) {
    char *stream = place(program, STREAM_TBL), **cmd = (char**)place(program, CMD_LIST_TBL);
    char **edit = (char**)place(program, EDIT_STR), **card = (char**)place(program, CARD_MES);
    char **names = (char**)place(program, VMS_NAME_TBL), **comments = (char**)place(program, VMS_COMMENT_TBL);
    char *code = place(program, PL_NAME_CODE), *jpn = place(program, PL_NAME_JPN_MES);
    size_t i, k;
    if (crc32_of(IMAGE(0x8C010000u), files[0].out_size) != files[0].out_crc) {
        host_log("english: 1ST_READ.BIN is not the English patch 1.2's");
        return 0;
    }
    if (stream == NULL || cmd == NULL || edit == NULL || card == NULL || names == NULL || comments == NULL ||
        code == NULL || jpn == NULL) {
        return 0;
    }
    /* each command list as long as the game's (to a 0 name), then its text */
    for (i = 0; i < 48; i++) {
        uint32_t list = word_at(CMD_LIST_TBL + 4 * i);
        char** host = (char**)cmd[i];
        for (k = 0; word_at(list + 20 * k) != 0 && host[5 * k] != NULL; k++) {
        }
        if (word_at(list + 20 * k) != 0 || host[5 * k] != NULL) {
            host_log("english: command list %u is not the game's length", (unsigned)i);
            return 0;
        }
    }
    for (i = 0; i < 48; i++) {
        uint32_t list = word_at(CMD_LIST_TBL + 4 * i);
        char** host = (char**)cmd[i];
        for (k = 0; word_at(list + 20 * k) != 0; k++) {
            host[5 * k] = text_at(list + 20 * k);
            host[5 * k + 1] = text_at(list + 20 * k + 4);
            host[5 * k + 2] = text_at(list + 20 * k + 8);
        }
    }
    for (i = 0; i < 41; i++) {
        edit[i] = text_at(EDIT_STR + 4 * i);
    }
    for (i = 0; i < sizeof card_moved; i++) {
        card[card_moved[i]] = text_at(CARD_MES + 4 * card_moved[i]);
    }
    for (i = 0; i < 623; i++) {     /* FILE_DATA: a size, and a name of 16 */
        if (strcmp(stream + 20 * i + 4, KEPT) != 0) {
            memcpy(stream + 20 * i, IMAGE(STREAM_TBL + 20 * i), 20);
        }
    }
    memcpy(code, IMAGE(PL_NAME_CODE), 48 * 8);
    memcpy(jpn, IMAGE(PL_NAME_JPN_MES), 48 * 12);
    copy_named(names, VMS_NAME_TBL, 18);
    copy_named(comments, VMS_COMMENT_TBL, 34);
    host_log("english: the program's tables and text put in the game's");
    put_strings(program);
    return 1;
}

const char* dc_eng_start(const char* disc_path) {
    host_english = 0;
    if (!dc_eng_mount(disc_path)) {
        return "no English patch installed (CVS2ENG.PAK)";
    }
    if (!pack_good()) {
        dc_eng_unmount();
        return "CVS2ENG.PAK is not the English patch 1.2's";
    }
    host_english = 1;
    return NULL;
}
