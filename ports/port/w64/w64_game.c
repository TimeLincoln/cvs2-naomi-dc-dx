/*
 * w64_game.c  For the game in the machine, where a call has to agree with the routine's own type: the memory card
 * and clock routines the arcade never calls, and routines that some modules call with others
 */

#include "types.h"
#include "shinobi.h"

Sint32 buAnalyzeBackupFileImage(BU_FILE_HEAD* head, void* image) { return 0; }
Sint32 buExit(void) { return 0; }
Sint32 buGetDiskFree(Sint32 port, Sint32 type) { return 0; }
Sint32 buGetDiskInfo(Sint32 port, BU_DISK_INFO* info) { return 0; }
Sint32 buGetFileInfo(Sint32 port, const char* name, BU_FILE_INFO* info) { return 0; }
Sint32 buGetFileSize(Sint32 port, const char* name) { return 0; }
Sint32 buInit(Sint32 blocks, Sint32 drives, void* work, void (*func)(void)) { return 0; }
Sint32 buIsExistFile(Sint32 port, const char* name) { return 0; }
Sint32 buLoadFile(Sint32 port, const char* name, void* buf, Uint32 blocks) { return 0; }
Sint32 buMakeBackupFileImage(void* image, BU_FILE_HEAD* head) { return 0; }
Sint32 buMountDisk(Sint32 port, void* work, Sint32 size) { return 0; }
Sint32 buSaveFile(Sint32 port, const char* name, void* image, Uint32 blocks, void* date, Uint32 flag) { return 0; }
Sint32 buSetCompleteCallback(Sint32 (*func)(Sint32, Sint32, Sint32, Sint32)) { return 0; }
Sint32 buUnmount(Sint32 port) { return 0; }
Sint32 syRtcGetDate(SYS_RTC_DATE* date) { return 0; }

int nlaReadROMDMA(int, int, int, int);
void nlaReadROMDMA__v(int a, int b, int c, int d) { nlaReadROMDMA(a, b, c, d); }
int nlDecMatrixPtr(int);
void nlDecMatrixPtr__v(int a) { nlDecMatrixPtr(a); }
int nlGetMatrix(int);
void nlGetMatrix__v(int a) { nlGetMatrix(a); }
int nlGetMatrix8(int);
void nlGetMatrix8__v(int a) { nlGetMatrix8(a); }
int nlPushMatrix(int);
void nlPushMatrix__v(int a) { nlPushMatrix(a); }
int nlPopMatrix(int);
void nlPopMatrix__v(int a) { nlPopMatrix(a); }
void nlSetIntrFunction(int, int);
int nlSetIntrFunction__v(int a, int b) {
    nlSetIntrFunction(a, b);
    return 0;
}
int pls24_set(int, int);
void pls24_set__v(int a, int b) { pls24_set(a, b); }
void ef_just_dif_set(int, int, int);
void ef_just_dif_set__v(int a) { ef_just_dif_set(a, 0, 0); }
void nlMakeModelViewProjectMatrix(void);
void nlMakeModelViewProjectMatrix__v(float a, float b) { nlMakeModelViewProjectMatrix(); }
