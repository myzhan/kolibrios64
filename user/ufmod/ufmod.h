/* Native port of the NORMAL mode API in KolibriOS ufmod.inc. */
#pragma once
enum { XM_MEMORY=1, XM_FILE=2, XM_NOLOOP=8, XM_SUSPENDED=16 };
int uFMOD_LoadSong(const void *song,unsigned bytes,unsigned flags);
int uFMOD_WaveOut(void);
void uFMOD_StopSong(void);
void uFMOD_Jump2Pattern(unsigned order);
void uFMOD_Pause(void);
void uFMOD_Resume(void);
unsigned uFMOD_GetStats(void);
unsigned uFMOD_GetRowOrder(void);
unsigned uFMOD_GetTime(void);
const char *uFMOD_GetTitle(void);
void uFMOD_SetVolume(unsigned value);
