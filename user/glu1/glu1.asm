; SPDX-License-Identifier: GPL-2.0-only
; Native port of test_glu1, Copyright (C) 2014-2025 KolibriOS team.
TGL_WIDTH = 500
TGL_HEIGHT = 430
TGL_TOP = 30
TGL_WAIT = -1
include '../tinygl/header.inc'
include 'imports.inc'
include '../tinygl/client.inc'
include 'core.inc'
caption db 'Test gluCylinder and gluDisk, [Esc] - exit, [<-],[->],[Up],[Down] - rotate'
.end:
align 4
glu_icons file '../tinygl/controls.raw'
glu_font = glu_icons+5*441*4
