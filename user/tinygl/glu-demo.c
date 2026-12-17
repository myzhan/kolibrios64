// SPDX-License-Identifier: GPL-2.0-only
// Native translation of test_glu0/1/2, Copyright (C) 2014-2025 KolibriOS team.
#include <GL/gl.h>
#include <GL/glu.h>
#include <stdlib.h>
#include "ui.h"
static GLUquadricObj *obj;
static int zoom,az,ay; // scale in twentieths, angles in hundredths of a degree
#if DEMO
extern __attribute__((visibility("hidden"))) unsigned frame[];
extern __attribute__((visibility("hidden"))) const unsigned glu_icons[];
extern __attribute__((visibility("hidden"))) const unsigned char glu_font[];
static void readout(int y,const char *name,int value,int divisor) {
    char text[32];
    int n=0;
    while (*name) text[n++]=*name++;
    if(value<0) {text[n++]='-';value=-value;}
    int d=divisor;
    while (d<=value/10) d*=10;
    for(;d;d/=10) {
        text[n++]='0'+value/d;
        value%=d;
        if (d==divisor) text[n++]='.';
    }
    for(int i=0;i<n;i++) for(int j=0;j<9;j++) {
        unsigned ch=text[i],bits=glu_font[(ch/16*9+j)*16+ch%16];
        for(int k=0;k<8;k++) if (!(bits&(128>>k)))
            frame[(30+y+j)*500+5+i*8+k]=0xffff00;
    }
}
static void light(void) {
    float position[]={3,2,-10,1},direction[]={0,0,0};
    float white[]={.8f,.8f,.8f,1},spec[]={.1f,.1f,.1f,1},ambient[]={.2f,.2f,.2f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,position);
    glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,direction);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,white);
    glLightfv(GL_LIGHT0,GL_SPECULAR,white);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT,GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT,GL_SPECULAR,spec);
    glMaterialf(GL_FRONT,GL_SHININESS,3);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}
#endif
void init(void) {
    zoom=8;
    obj=gluNewQuadric();
    glEnable(GL_DEPTH_TEST);
#if DEMO
    glEnable(GL_NORMALIZE);
    glClearColor(.25f,.25f,.25f,0);
    glShadeModel(GL_SMOOTH);
    light();
    for(int i=0;i<500*30;i++) frame[i]=0xffffff;
    for(int b=0;b<5;b++) for(int i=0;i<441;i++)
        frame[(5+i/21)*500+5+b*30+i%21]=glu_icons[b*441+i];
    if (DEMO==1) {az=-4500;ay=-15000;}
#else
    glClearColor(.5f,.5f,.5f,0);
#endif
}
void reshape(int w,int h) {
    if (DEMO) glViewport(0,0,w,h-30);
    else glViewport(10,10,w-20,h-20);
}
void draw(void) {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    float scale=zoom/20.f;
    glScalef(scale,scale,scale);
    glColor3f(1,1,0);
    glRotatef((az%36000)/100.f,0,0,1);
    glRotatef((ay%36000)/100.f,0,1,0);
    if (DEMO==1) {
        glTranslatef(0,0,-1);
        gluCylinder(obj,1,1,2,32,8);
        glTranslatef(0,0,2);
        gluDisk(obj,.15,1,32,4);
        glTranslatef(0,0,-2);
    } else gluSphere(obj,1,DEMO?32:16,DEMO?32:16);
    glTranslatef(-1.6f,0,0);
    for(int i=0;i<2;i++) {
        glColor3f(1-i,0,i);
        if (DEMO==1) gluCylinder(obj,.55,.15,1.25,16,8);
        else gluSphere(obj,.55f,DEMO?16:8,DEMO?16:8);
        glTranslatef(3.2f,0,0);
    }
    glPopMatrix();
#if DEMO
    readout(5,"Scale: ",zoom*50,1000);
    readout(15,"Rotate z: ",az,100);
    readout(25,"Rotate y: ",ay,100);
#endif
    tkSwapBuffers();
}
GLenum key(int k,GLenum mask) {
    switch(k) {
        case KEY_ESCAPE: gluDeleteQuadric(obj);exit(0);
        case KEY_LEFT: az+=300;break;
        case KEY_RIGHT: az-=300;break;
        case KEY_UP: ay+=300;break;
        case KEY_DOWN: ay-=300;break;
        case '=': case '+': if (!DEMO || zoom<22) zoom++;break;
        case '-': if (!DEMO || zoom>2) zoom--;break;
        default:return GL_FALSE;
    }
    draw();
    return GL_TRUE;
}
#if DEMO
void pointer_event(unsigned pos,unsigned flags) {
    static int drag,lastx,lasty;
    int x=pos&65535,y=pos>>16;
    if (pos==~0u) {drag=0;return;}
    if (flags&256) {
        drag=y>=30;
        lastx=x;lasty=y;
        if (y>=5 && y<=25 && x>=5 && x<=145 && (x-5)%30<21) {
            int b=(x-5)/30;
            if (b>=3) key(b==3?'=':'-',0);
            else {gluQuadricDrawStyle(obj,GLU_POINT+b);draw();}
        }
    } else if (drag && (flags&1)) {
        if(y<30) y=30;
        if(x==lastx && y==lasty) return;
        az+=(lasty-y)*36;
        ay+=(lastx-x)*45;
        lastx=x;lasty=y;
        draw();
    } else drag=0;
}
#endif
void idle(void) {}
int main(void) {return ui_loop(0,NULL,"glu");}
