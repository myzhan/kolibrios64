#pragma once
using GLfloat = float;
using KOSGLContext = struct Context *;
enum {
    GL_LINES = 1, GL_DEPTH_BUFFER_BIT = 0x0100, GL_COLOR_BUFFER_BIT = 0x4000,
    GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701,
    GL_CULL_FACE = 0x0b44, GL_DEPTH_TEST = 0x0b71
};

static KOSGLContext kosglCreateContext(int, int);
static void kosglMakeCurrent(int, int, int, int, KOSGLContext);
static void kosglDestroyContext(KOSGLContext);
static void kosglSwapBuffers();
static void glViewport(int, int, int, int);
static void glMatrixMode(int);
static void glLoadIdentity();
static void gluPerspective(float, float, float, float);
static void glClearDepth(float);
static void glClear(int);
static void glEnable(int);
static void glTranslatef(float, float, float);
static void glRotatef(float, float, float, float);
static void glBegin(int);
static void glColor3f(float, float, float);
static void glVertex3f(float, float, float);
static void glEnd();
