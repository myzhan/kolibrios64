// Additional quadric styles for the K64 port of Fabrice Bellard's TinyGL.
// Use the original filled surfaces and generate rings and meridians directly
// for GLU_LINE so triangulation edges never show through the wireframe.
GLUquadricObj *gluNewQuadric(void) {
    GLUquadricObj *q=malloc(sizeof *q);
    q->draw_style=GLU_FILL;
    return q;
}
void gluDeleteQuadric(GLUquadricObj *q) { free(q); }
void gluQuadricDrawStyle(GLUquadricObj *q,int style) {
    if (q && (style==GLU_POINT || style==GLU_LINE || style==GLU_FILL))
        q->draw_style=style;
}
enum Surface { BALL, TUBE, DISK };
static void gridVertex(enum Surface surface,float a,float b,float height,
                       float u,float v) {
    float x=-sin(2*M_PI*u),y=cos(2*M_PI*u);
    float r=a+(b-a)*v,z=0;
    if (surface==BALL) {
        float s=sin(M_PI*v),c=cos(M_PI*v);
        glNormal3f(x*s,y*s,c);
        r=a*s;
        z=a*c;
    } else if (surface==TUBE) {
        normal3f(x,y,(a-b)/height);
        z=height*v;
    } else glNormal3f(0,0,1);
    glVertex3f(r*x,r*y,z);
}
static void grid(int style,enum Surface surface,float a,float b,float height,
                 int slices,int stacks) {
    for(int i=0;i<=stacks;i++) {
        int pole=surface==BALL && (i==0 || i==stacks);
        if (pole && style==GLU_LINE) continue;
        glBegin(style==GLU_POINT?GL_POINTS:GL_LINE_LOOP);
        for(int j=0;j<(pole?1:slices);j++)
            gridVertex(surface,a,b,height,(float)j/slices,(float)i/stacks);
        glEnd();
    }
    if (style==GLU_LINE) for(int j=0;j<slices;j++) {
        glBegin(GL_LINE_STRIP);
        for(int i=0;i<=stacks;i++)
            gridVertex(surface,a,b,height,(float)j/slices,(float)i/stacks);
        glEnd();
    }
}
void gluSphere(GLUquadricObj *q,float r,int slices,int stacks) {
    if (!q || r<=0 || slices<3 || stacks<2) return;
    if (q->draw_style==GLU_FILL) filledSphere(q,r,slices,stacks);
    else grid(q->draw_style,BALL,r,0,0,slices,stacks);
}
void gluCylinder(GLUquadricObj *q,double base,double top,double h,int slices,int stacks) {
    if (!q || base<0 || top<0 || h<=0 || slices<3 || stacks<1) return;
    if (q->draw_style==GLU_FILL) filledCylinder(q,base,top,h,slices,stacks);
    else grid(q->draw_style,TUBE,base,top,h,slices,stacks);
}
void gluDisk(GLUquadricObj *q,double inner,double outer,int slices,int loops) {
    if (!q || inner<0 || outer<=inner || slices<3 || loops<1) return;
    if (q->draw_style==GLU_FILL) filledDisk(q,inner,outer,slices,loops);
    else grid(q->draw_style,DISK,inner,outer,0,slices,loops);
}
