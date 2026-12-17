// Native translation of asm_fork/examples/test_array0.asm.
#include <GL/gl.h>
#include <stdlib.h>
#include "ui.h"
extern void glDrawArrays(GLenum,GLint,GLsizei);
static int zoom,angle_z,angle_y;
static const float vertices[]={-.9f,-.9f,-.9f,.9f,.9f,.9f,.9f,-.9f};
static const float colors[]={0,.5f,1, 1,0,.5f, 1,1,1, .5f,1,0};
void init(void) {
    zoom=16;
    glEnable(GL_DEPTH_TEST);
    glClearColor(0,0,0,0);
    glShadeModel(GL_SMOOTH);
}
void reshape(int width,int height) {
    glViewport(10,10,width-20,height-20);
}
void draw(void) {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(0,0,.5f);
    float scale=zoom/20.f;
    glScalef(scale,scale,scale);
    glRotatef(angle_z,0,0,1);
    glRotatef(angle_y,0,1,0);
    glVertexPointer(2,GL_FLOAT,0,vertices);
    glColorPointer(3,GL_FLOAT,0,colors);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glDrawArrays(GL_POLYGON,0,4);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
    tkSwapBuffers();
}
GLenum key(int k,GLenum mask) {
    switch(k) {
        case KEY_ESCAPE: exit(0);
        case KEY_LEFT: angle_z+=3;break;
        case KEY_RIGHT: angle_z-=3;break;
        case KEY_UP: angle_y+=3;break;
        case KEY_DOWN: angle_y-=3;break;
        case '=': case '+': zoom++;break;
        case '-': zoom--;break;
        default: return GL_FALSE;
    }
    draw();
    return GL_TRUE;
}
void idle(void) {}
int main(void) {return ui_loop(0,NULL,"array0");}
