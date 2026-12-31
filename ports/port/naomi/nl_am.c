/*
 * nl_am.c  The NAOMI amusement library (nla*): fixed settings, the JVS switch report from the host's
 * buttons, credits, backup memory and EEPROM as files, the clock
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "naomi.h"
#include "naomi_host.h"
#include "naomi_input.h"
#include "naomi_state.h"

static NLA_SYSTEM_FLAG system_flag = {
    NLA_COUNTRY_USA, NLA_ADVSND_ON, NLA_MONITOR_HORIZONTAL, NLA_DISPLAY_31K, { 'B', 'D', 'V', '0' },
};

static NLA_CREDIT_CONF credit_conf_data = {
    9,                      /* MaxCredit */
    NLA_CHUTE_2,            /* CabinetType: two players */
    NLA_CHUTE_COMMON,
    NLA_COINOPE,
    1,
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1 },
    0,
    1,
};

void nlaGetBootFlag(void) {
}

void nlaInitSystem(void) {
}

NLA_SYSTEM_FLAG* nlaGetSystemFlag(void) {
    static const unsigned char flag[] = { 0, NLA_COUNTRY_USA, NLA_COUNTRY_JAPAN, NLA_COUNTRY_EXPORT,
                                          NLA_COUNTRY_KOREA, NLA_COUNTRY_AUSTRALIA };
    int c = host_arcade.country;
    if (c == HOST_COUNTRY_AUTO) {
        c = naomi_rom_version() == NAOMI_0008 ? HOST_COUNTRY_USA : HOST_COUNTRY_JAPAN;
    }
    system_flag.Country = flag[c];
    return &system_flag;
}

NLA_CREDIT_CONF* nlaGetCreditConf(void) {
    credit_conf_data.CoinFlag = host_freeplay ? NLA_FREEPLAY : NLA_COINOPE;
    return &credit_conf_data;
}

/* free play switched while the game runs: the game keeps nlaGetCreditConf's answer and reads it as it goes */
void host_set_freeplay(int on) {
    host_freeplay = on;
    credit_conf_data.CoinFlag = on ? NLA_FREEPLAY : NLA_COINOPE;
}

int nlaROMTypeSet(int type, int a) {
    (void)type;
    (void)a;
    return 0;
}

void nlaInTestMode(void) {
}

/* the boot ROM's test menu, which this board does without: from the game, straight to its test program, and
   from the test program's EXIT back to the game it came from (either disc's), started again */
void nlaJumpTestMode(void) {
    const HOST_PROGRAM* to = naomi_program()->test ? naomi_game() : naomi_program()->other;
    if (to != NULL) {
        naomi_jump_to(to);
    }
}

void nlaPutLED(unsigned char led) {
    (void)led;
}

int nlaJAMMANodes;
NLA_JAMMA_INFO nlaJAMMAInfo[31];
char nlaJAMMAInput[31][512];
int nlaJAMMAAcknowledgeIndex[31][256];
int nlaJAMMAAcknowError[31][8];
unsigned char nlaInput6149[16];         /* [5]: test and service, active low */

void nlaJAMMAInit(void) {
    nlaJAMMANodes = 1;
    nlaJAMMAInfo[1].node = 1;
    strcpy(nlaJAMMAInfo[1].IDCode, "SEGA ENTERPRISES,LTD.;I/O BD JVS;837-13551;Ver1.00");
    nlaJAMMAInfo[1].Switch[0] = 2;      /* players */
    nlaJAMMAInfo[1].Switch[1] = 13;     /* switches each */
    nlaJAMMAInfo[1].Coin = 2;
    nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_SWITCH_READ] = 0;
    nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_ANALOG_READ] = 6;
}

void nlaJAMMACreditInit(void) {
}

void nlaJAMMASetPrimaryNode(int node) {
    (void)node;
}

/* the board's own backup memory, which a switch between the game and the test program keeps (restart.c) */
static struct {
    NLA_CREDIT_INFO credits;
    NLA_BACKUP_CREDIT book;                 /* the boot ROM's coin book-keeping */
} board;

void* host_board_backup(size_t* size) {
    *size = sizeof board;
    return &board;
}

static void credit_status(int pl, int sequence) {
    NLA_CREDIT_DATA* p = &board.credits.Player[pl];
    uint32_t need = credit_conf_data.Sequence[sequence & 7];
    p->Status = p->Credit >= need ? NLA_CREDIT_ENOUGH : p->Credit ? NLA_CREDIT_MORE : NLA_CREDIT_ZERO;
}

/* a coin past the most credits is still counted, as the board's is: the game sounds each coin it sees counted */
static void add_credit(void) {
    NLA_CREDIT_DATA* p = &board.credits.Player[0];
    if (credit_conf_data.CoinFlag == NLA_FREEPLAY) {
        return;
    }
    board.book.CoinChute[0]++;
    board.book.TotalCoin++;
    if (p->Credit >= credit_conf_data.MaxCredit) {
        return;
    }
    p->Credit++;
    board.credits.Player[1].Credit = p->Credit;   /* a common chute: both sides share the credits */
    board.book.CoinCredit++;
    board.book.TotalCredit++;
}

void nlaGetCreditData(NLA_CREDIT_INFO* info) {
    int i;
    board.credits.CoinFlag = credit_conf_data.CoinFlag;
    board.credits.ChuteType = credit_conf_data.ChuteType;
    board.credits.Chute = 2;
    for (i = 0; i < NLA_CREDIT_SEQUENCE; i++) {
        board.credits.Sequence[i] = credit_conf_data.Sequence[i];
    }
    for (i = 0; i < 2; i++) {
        board.credits.Player[i].BaseRate = 1;
        credit_status(i, 0);
    }
    *info = board.credits;
}

/* CvS2 asks this only as a player presses start (system.c's credit_enough_ck), and never spends credits itself:
   the board's library takes them as the start goes through. Here they go as the answer is yes. */
int nlaCheckCreditEnough(int pl, int sequence) {
    uint32_t need = credit_conf_data.Sequence[sequence & 7];
    if (credit_conf_data.CoinFlag == NLA_FREEPLAY) {
        return 1;
    }
    if (board.credits.Player[pl & 1].Credit < need) {
        return 0;
    }
    board.credits.Player[0].Credit -= need;       /* a common chute */
    board.credits.Player[1].Credit = board.credits.Player[0].Credit;
    return 1;
}

/* the sequence whose price the next start pays: every one costs a credit */
Sint32 nlaChangeCreditSequence(Uint32 pl, NLA_SEQUENCE sequence) {
    (void)pl, (void)sequence;
    return 0;
}

static char* user_backup;
static int user_backup_size;
static char* user_eeprom;
static int user_eeprom_size;

long long host_shared_clock;
int host_saves_off;

static int load_file(const char* name, char* p, int size) {
    FILE* f;
    int ok;
    if (host_saves_off) {
        return 0;
    }
    f = fopen(name, "rb");
    if (f == NULL) {
        /* a save cut off between the old file's removal and the new one's name (host_save_file) */
        char tmp[256];
        snprintf(tmp, sizeof tmp, "%s.tmp", name);
        f = fopen(tmp, "rb");
    }
    if (f == NULL) {
        return 0;
    }
    ok = fread(p, 1, (size_t)size, f) == (size_t)size;
    fclose(f);
    return ok;
}

/* through a temporary file, never half written */
void host_save_file(const char* name, const void* p, int size) {
    char tmp[256];
    FILE* f;
    int whole;
    snprintf(tmp, sizeof tmp, "%s.tmp", name);
    f = fopen(tmp, "wb");
    if (f == NULL) {
        return;
    }
    whole = fwrite(p, 1, (size_t)size, f) == (size_t)size;
    if (fclose(f) == 0 && whole) {
        remove(name);
        rename(tmp, name);
    } else {
        remove(tmp);    /* a full disk: the old file kept */
    }
}

static void save_file(const char* name, const char* p, int size) {
    if (host_saves_off) {
        return;
    }
#ifdef __3DS__
    if (ctr_save_later(name, p, size)) {
        return;
    }
#elif defined(CVS2_MISTER)
    if (mister_save_later(name, p, size)) {
        return;
    }
#elif !defined(__PSP__)
    if (sdl_save_later(name, p, size)) {
        return;
    }
#endif
    host_save_file(name, p, size);
}

/* a test run keeps them in the current folder */
/* the US disc's saves apart from GDL-0007A's: eeprom-0008.bin, backup-0008.bin */
const char* naomi_save_file(const char* name) {
    static char s[2][64];
    static int k;
    const char* dot = strrchr(name, '.');
    if (naomi_rom_version() != NAOMI_0008 || dot == NULL) {
        return name;
    }
    k ^= 1;
    snprintf(s[k], sizeof s[k], "%.*s-0008%s", (int)(dot - name), name, dot);
    return s[k];
}

static const char* save_name(const char* name) {
    name = naomi_save_file(name);
    return getenv("CVS2_FRAMES") != NULL ? name : host_save_path(name);
}

/* 0 when the saved data was there; 3 when there was none, and the game sets its defaults */
int nlaInitUserBackup(int size, char* sdram) {
    user_backup = sdram;
    user_backup_size = size;
    return load_file(save_name("backup.bin"), sdram, size) ? 0 : 3;
}

int nlaInitUserEEPROM(int size, char* sdram) {
    user_eeprom = sdram;
    user_eeprom_size = size;
    return load_file(save_name("eeprom.bin"), sdram, size) ? 0 : 3;
}

void nlaUpdateUserBackup(void) {
    if (user_backup != NULL) {
        save_file(save_name("backup.bin"), user_backup, user_backup_size);
    }
}

void nlaUpdateUserEEPROM(void) {
    if (user_eeprom != NULL) {
        save_file(save_name("eeprom.bin"), user_eeprom, user_eeprom_size);
    }
}

/* the boot ROM's own part of the EEPROM, which this board does without */
void nlaUpdateEEPROMBootDefault(void) {
}

void nlaUpdateSystemBackup(void) {
}

void* host_user_eeprom(void) {
    return user_eeprom;
}

void* host_user_backup(void) {
    return user_backup;
}

void nlaGetBackupData(NLA_BACKUP_BANK* bank) {
    memset(bank, 0, sizeof *bank);
    bank->credit = board.book;
    bank->usersize = (Uint32)user_backup_size;
    bank->usersram = (Uint32*)user_backup;
    bank->userdata = (Uint32*)user_backup;
}

/* the clock as the board's, moving with the frames (the timer does too, naomi_board.c), so that the game's
   times from the two agree at any speed; it starts at the host's time, or CVS2_CLOCK (seconds from 1970, UTC), or in
   netplay the host's time, which both sides read as UTC. The date is made again only when the second changes */
void host_clock(struct tm* out) {
    static int looked, fixed;
    static time_t start, last_t = -1;
    static struct tm last;
    time_t t;
    if (!looked) {
        const char* e = getenv("CVS2_CLOCK");
        fixed = e != NULL || host_shared_clock != 0;
        start = e != NULL ? (time_t)strtoll(e, NULL, 10) : fixed ? (time_t)host_shared_clock : time(NULL);
        looked = 1;
    }
    t = start + (time_t)(host_time_us() / 1000000u);
    if (t != last_t) {
        last = *(fixed ? gmtime(&t) : localtime(&t));
        last_t = t;
    }
    *out = last;
}

void nlaGetRTC(NLA_RTC_DATE* date) {
    struct tm now, *tm = &now;
    host_clock(&now);
    memset(date, 0, sizeof *date);
    date->year = (Uint16)(tm->tm_year + 1900);
    date->month = (Uint8)(tm->tm_mon + 1);
    date->day = (Uint8)tm->tm_mday;
    date->hour = (Uint8)tm->tm_hour;
    date->minute = (Uint8)tm->tm_min;
    date->second = (Uint8)tm->tm_sec;
    date->dayofweek = (Uint8)tm->tm_wday;
}

/* system (bit 7 test), then two bytes a player: start, service, up, down, left, right, push 1 to 8 */
void nla_frame_input(void) {
    const HOST_INPUT* in = host_input();
    char* r = nlaJAMMAInput[1];      /* node 1's acknowledge, read through nlaJAMMAInput[0] + 512 */
    int pl;
    r[0] = NLA_JAMMA_REPORT_OK;
    r[1] = (char)(in->test ? 0x80 : 0);
    for (pl = 0; pl < 2; pl++) {
        uint32_t b = in->player[pl];
        r[2 + pl * 2] = (char)(b >> 8);
        r[3 + pl * 2] = (char)b;
    }
    r[6] = 0;       /* no analog report */
    nlaInput6149[5] = 0xFF;
    /* a coin counts in the arcade's programs alone (the Dreamcast's has no load table): the credits outlast a switch */
    if (in->coin && board_program() != NULL && board_program()->table != 0) {
        add_credit();
    }
}

/* seconds from 1950, as Shinobi counts them; the days by the civil calendar's own sum (newlib has no timegm) */
int syRtcDateToCount(NLA_RTC_DATE* date, Uint32* count) {
    int y = date->year - (date->month <= 2), m = date->month;
    int era = (y >= 0 ? y : y - 399) / 400, yoe = y - era * 400;
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + date->day - 1;
    long long days = (long long)era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;    /* from 1970 */
    *count = (Uint32)(days * 86400 + date->hour * 3600 + date->minute * 60 + date->second + 631152000);
    return 0;
}

/* a board's serial, the boot ROM a released one */
void nlaGetSerialID(char* id1, char* id2) {
    strcpy(id1, "BDV0-PC-PORT");
    strcpy(id2, "00000000");
}

int nlaCheckReleaseBootROM(void) {
    return 1;
}

/* the I/O board's part of the game's state: the credits, the settings the game reads back and the report it reads */
void nla_state(STATE_ADD add) {
    add(&board, sizeof board, "credits");
    add(&credit_conf_data, sizeof credit_conf_data, "credit_conf");
    add(&system_flag, sizeof system_flag, "system_flag");
    add(nlaJAMMAInput[1], sizeof nlaJAMMAInput[1], "nlaJAMMAInput");
    add(nlaInput6149, sizeof nlaInput6149, "nlaInput6149");
}
