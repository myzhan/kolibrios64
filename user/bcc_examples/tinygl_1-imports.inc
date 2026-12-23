        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,11,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_tgl_open-APP_BASE,0,name_tgl_open-APP_BASE
        dd slot_glVertex3f-APP_BASE,0,name_glVertex3f-APP_BASE
        dd slot_glColor3f-APP_BASE,0,name_glColor3f-APP_BASE
        dd slot_glRotatef-APP_BASE,0,name_glRotatef-APP_BASE
        dd slot_glBegin-APP_BASE,0,name_glBegin-APP_BASE
        dd slot_glEnd-APP_BASE,0,name_glEnd-APP_BASE
        dd slot_glPushMatrix-APP_BASE,0,name_glPushMatrix-APP_BASE
        dd slot_glPopMatrix-APP_BASE,0,name_glPopMatrix-APP_BASE
        dd slot_glClear-APP_BASE,0,name_glClear-APP_BASE
        dd slot_glClearColor-APP_BASE,0,name_glClearColor-APP_BASE
        dd slot_glEnable-APP_BASE,0,name_glEnable-APP_BASE
module_path db '/LIB/TINYGL.K64',0
name_tgl_open db 'tgl_open',0
name_glVertex3f db 'glVertex3f',0
name_glColor3f db 'glColor3f',0
name_glRotatef db 'glRotatef',0
name_glBegin db 'glBegin',0
name_glEnd db 'glEnd',0
name_glPushMatrix db 'glPushMatrix',0
name_glPopMatrix db 'glPopMatrix',0
name_glClear db 'glClear',0
name_glClearColor db 'glClearColor',0
name_glEnable db 'glEnable',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_tgl_open dq 0
slot_glVertex3f dq 0
slot_glColor3f dq 0
slot_glRotatef dq 0
slot_glBegin dq 0
slot_glEnd dq 0
slot_glPushMatrix dq 0
slot_glPopMatrix dq 0
slot_glClear dq 0
slot_glClearColor dq 0
slot_glEnable dq 0
tgl_open: jmp qword [slot_tgl_open]
glVertex3f: jmp qword [slot_glVertex3f]
glColor3f: jmp qword [slot_glColor3f]
glRotatef: jmp qword [slot_glRotatef]
glBegin: jmp qword [slot_glBegin]
glEnd: jmp qword [slot_glEnd]
glPushMatrix: jmp qword [slot_glPushMatrix]
glPopMatrix: jmp qword [slot_glPopMatrix]
glClear: jmp qword [slot_glClear]
glClearColor: jmp qword [slot_glClearColor]
glEnable: jmp qword [slot_glEnable]
