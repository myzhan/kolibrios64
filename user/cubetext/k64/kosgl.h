#pragma once
#include <GL/gl.h>
#include <GL/glu.h>
using KOSGLContext = struct Display *;
static KOSGLContext kosglCreateContext(int, int);
static void kosglMakeCurrent(int, int, int, int, KOSGLContext);
static void kosglDestroyContext(KOSGLContext);
static void kosglSwapBuffers();
static int header_height();
