// Per-object GLU state. Keep the public draw_style field at its original
// offset and store the additional settings in the module-owned allocation.
enum { GLU_OUTSIDE=100020, GLU_INSIDE=100021 };
typedef struct {
    GLUquadricObj base;
    int orientation, texture;
} Quadric;

GLUquadricObj *gluNewQuadric(void) {
    Quadric *q=malloc(sizeof *q);
    if (!q) return NULL;
    q->base.draw_style=GLU_FILL;
    q->orientation=GLU_OUTSIDE;
    q->texture=GL_FALSE;
    return &q->base;
}
void gluDeleteQuadric(GLUquadricObj *q) { free(q); }
void gluQuadricDrawStyle(GLUquadricObj *q,int style) {
    if (q && (style==GLU_POINT || style==GLU_LINE || style==GLU_FILL))
        q->draw_style=style;
}
void gluQuadricOrientation(GLUquadricObj *q,int orientation) {
    if (q && (orientation==GLU_INSIDE || orientation==GLU_OUTSIDE))
        ((Quadric *)q)->orientation=orientation;
}
void gluQuadricTexture(GLUquadricObj *q,int texture) {
    if (q && (texture==GL_TRUE || texture==GL_FALSE))
        ((Quadric *)q)->texture=texture;
}

enum Surface { BALL, TUBE, DISK };
static void gridVertex(const Quadric *q,enum Surface surface,float a,float b,
                       float height,float u,float v) {
    // Duplicate the seam with the same position but distinct texture S.
    float angle=u==1 ? 0 : 2*M_PI*u;
    float x=-sin(angle),y=cos(angle);
    float r=a+(b-a)*v,z=0;
    float sign=q->orientation==GLU_INSIDE ? -1 : 1;
    if (surface==BALL) {
        float s=(v==0 || v==1) ? 0 : sin(M_PI*v);
        float c=cos(M_PI*v);
        glNormal3f(sign*x*s,sign*y*s,sign*c);
        if (q->texture) glTexCoord2f(u,1-v);
        r=a*s;
        z=a*c;
    } else if (surface==TUBE) {
        normal3f(sign*x,sign*y,sign*(a-b)/height);
        if (q->texture) glTexCoord2f(u,v);
        z=height*v;
    } else {
        glNormal3f(0,0,sign);
        if (q->texture) glTexCoord2f(.5f+x*r/(2*b),.5f+y*r/(2*b));
    }
    glVertex3f(r*x,r*y,z);
}

static void grid(const Quadric *q,enum Surface surface,float a,float b,float height,
                 unsigned slices,unsigned stacks) {
    int style=q->base.draw_style;
    if (style==GLU_FILL) {
        // Increasing v runs south on a sphere, radially out on a disk, and
        // up on a cylinder. Swap the pair for the latter and for inside faces.
        int reverse=(surface==TUBE)!=(q->orientation==GLU_INSIDE);
        for(unsigned i=0;i<stacks;i++) {
            float v0=(float)(i+reverse)/stacks,v1=(float)(i+1-reverse)/stacks;
            glBegin(GL_QUAD_STRIP);
            for(unsigned j=0;j<=slices;j++) {
                float u=(float)j/slices;
                gridVertex(q,surface,a,b,height,u,v0);
                gridVertex(q,surface,a,b,height,u,v1);
            }
            glEnd();
        }
        return;
    }
    // Draw rings and meridians explicitly so wireframes have no diagonals.
    for(unsigned i=0;i<=stacks;i++) {
        int pole=surface==BALL && (i==0 || i==stacks);
        if (pole && style==GLU_LINE) continue;
        unsigned count=pole ? 1 : slices+(style==GLU_LINE);
        glBegin(style==GLU_POINT ? GL_POINTS : GL_LINE_STRIP);
        for(unsigned j=0;j<count;j++)
            gridVertex(q,surface,a,b,height,(float)j/slices,(float)i/stacks);
        glEnd();
    }
    if (style==GLU_LINE) for(unsigned j=0;j<slices;j++) {
        glBegin(GL_LINE_STRIP);
        for(unsigned i=0;i<=stacks;i++)
            gridVertex(q,surface,a,b,height,(float)j/slices,(float)i/stacks);
        glEnd();
    }
}
void gluSphere(GLUquadricObj *q,float r,int slices,int stacks) {
    if (!q || r<=0 || slices<3 || stacks<2) return;
    grid((Quadric *)q,BALL,r,0,0,slices,stacks);
}
void gluCylinder(GLUquadricObj *q,double base,double top,double h,int slices,int stacks) {
    if (!q || base<0 || top<0 || h<=0 || slices<3 || stacks<1) return;
    grid((Quadric *)q,TUBE,base,top,h,slices,stacks);
}
void gluDisk(GLUquadricObj *q,double inner,double outer,int slices,int loops) {
    if (!q || inner<0 || outer<=inner || slices<3 || loops<1) return;
    grid((Quadric *)q,DISK,inner,outer,0,slices,loops);
}
