// SPDX-License-Identifier: GPL-2.0-only
// Read-only _PRT and interrupt-link subset of drivers/devman/pci_irq.c.
// All namespace paths and routes are copied before reclaiming AML memory.
enum { PRT_ROOT=1, PRT_DEVICE, PRT_LINK, PRT_DEPTH=12, PRT_NODES=256, PRT_ROWS=1024 };
typedef struct {
    U path[PRT_DEPTH],length,type,value,invalid;
} PrtNode;
typedef struct {
    U owner,address,gsi;
    U pin;
} PrtRow;
typedef struct {
    U nodes,rows,overflow;
    PrtNode node[PRT_NODES];
    PrtRow row[PRT_ROWS];
} PrtTable;
