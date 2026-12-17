// SPDX-License-Identifier: LGPL-2.1-or-later
// libini.asm .names_table and .names_scancodes, mike.dld 2006-2008
static const struct { char name[10]; unsigned char code; } keys[]={
    {"Home",0x47},
    {"End",0x4F},
    {"PgUp",0x49},
    {"PgDn",0x51},
    {"Ins",0x52},
    {"Insert",0x52},
    {"Del",0x53},
    {"Delete",0x53},
    {"Tab",0x0F},
    {"Plus",0x4E},
    {"Esc",0x01},
    {"Enter",0x1C},
    {"Backspace",0x0E},
    {"Space",0x39},
    {"Left",0x4B},
    {"Right",0x4D},
    {"Up",0x48},
    {"Down",0x50},
};
