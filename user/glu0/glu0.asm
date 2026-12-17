; SPDX-License-Identifier: GPL-2.0-only
; Native port of test_glu0, Copyright (C) 2014-2025 KolibriOS team.
TGL_WIDTH = 320
TGL_HEIGHT = 245
TGL_TOP = 0
TGL_WAIT = -1
include '../tinygl/header.inc'
include 'imports.inc'
include '../tinygl/client.inc'
include 'core.inc'
caption db 'Test gluSphere, [Esc] - exit, [<-],[->],[Up],[Down] - rotate'
.end:
