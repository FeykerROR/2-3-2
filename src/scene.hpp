#pragma once
#include "gl_compat.hpp"
#include <initializer_list>
#include "math.hpp"

inline void vertex(Vec3 p) { glVertex3f(p.x,p.y,p.z); }
inline void quad(Vec3 a,Vec3 b,Vec3 c,Vec3 d) {
    Vec3 n=unit(cross(b-a,c-a));
    glNormal3f(n.x,n.y,n.z);
    vertex(a);vertex(b);vertex(c);vertex(d);
}
inline void box(float x,float y,float z,float w,float h,float d) {
    float l=x-w/2,r=x+w/2,b=y-h/2,t=y+h/2,k=z-d/2,f=z+d/2;
    glBegin(GL_QUADS);
    quad({l,b,f},{r,b,f},{r,t,f},{l,t,f});
    quad({r,b,k},{l,b,k},{l,t,k},{r,t,k});
    quad({l,b,k},{l,b,f},{l,t,f},{l,t,k});
    quad({r,b,f},{r,b,k},{r,t,k},{r,t,f});
    quad({l,t,f},{r,t,f},{r,t,k},{l,t,k});
    quad({l,b,k},{r,b,k},{r,b,f},{l,b,f});
    glEnd();
}
inline void sphere(float radius) {
    constexpr float pi=3.14159265f;
    for(int j=0;j<20;++j) {
        float a=-pi/2+pi*j/20,b=-pi/2+pi*(j+1)/20;
        glBegin(GL_TRIANGLE_STRIP);
        for(int i=0;i<=40;++i) {
            float t=2*pi*i/40;
            for(float lat:{a,b}) {
                Vec3 n{std::cos(lat)*std::cos(t),std::sin(lat),std::cos(lat)*std::sin(t)};
                glNormal3f(n.x,n.y,n.z);glVertex3f(radius*n.x,radius*n.y,radius*n.z);
            }
        }
        glEnd();
    }
}
inline void pyramid() {
    Vec3 base[]={{-.65f,0,-.65f},{-.65f,0,.65f},{.65f,0,.65f},{.65f,0,-.65f}};
    Vec3 top{0,1.65f,0};
    glBegin(GL_TRIANGLES);
    for(int i=0;i<4;i++) {
        Vec3 a=base[i],b=base[(i+1)%4];
        Vec3 n=unit(cross(b-a,top-a));
        glNormal3f(n.x,n.y,n.z);vertex(a);vertex(b);vertex(top);
    }
    glEnd();
}
inline void light() {
    float p[]={-3,6,6,1}, amb[]={.35f,.35f,.35f,1}, diff[]={.9f,.9f,.9f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,p);
    glLightfv(GL_LIGHT0,GL_AMBIENT,amb);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,diff);
}
inline void floorTiles() {
    glBegin(GL_QUADS);
    for(int x=-6;x<6;++x) for(int z=0;z<12;++z) {
        if((x+z)%2==0)glColor3f(.38f,.43f,.48f);
        else glColor3f(.20f,.24f,.28f);
        quad({float(x),0,float(z+1)},{float(x+1),0,float(z+1)},
             {float(x+1),0,float(z)},{float(x),0,float(z)});
    }
    glEnd();
}
inline void objects(float angle) {
    glColor3f(.75f,.19f,.13f);
    glPushMatrix();glTranslatef(-1.65f,.73f,2.4f);
    glRotatef(angle,0,1,0);box(0,0,0,1.45f,1.45f,1.45f);
    glColor3f(.97f,.72f,.24f);box(0,.737f,0,1.2f,.025f,.23f);
    glPopMatrix();
    glColor3f(.12f,.58f,.78f);
    glPushMatrix();glTranslatef(.55f,1.05f,3.1f);sphere(.83f);
    glPopMatrix();
    glColor3f(.18f,.32f,.39f);box(.55f,.11f,3.1f,1.15f,.22f,1.15f);
    glColor3f(.95f,.65f,.12f);
    glPushMatrix();glTranslatef(2.05f,0,1.65f);
    glRotatef(-angle*.7f,0,1,0);pyramid();glPopMatrix();
}
inline void wallAndFrame() {
    // Four wall sections leave a rectangular opening for the mirror.
    glColor3f(.23f,.30f,.35f);
    box(-4.3f,2.25f,-.15f,3.4f,4.5f,.30f);
    box(4.3f,2.25f,-.15f,3.4f,4.5f,.30f);
    box(0,.22f,-.15f,5.2f,.44f,.30f);
    box(0,4.13f,-.15f,5.2f,.74f,.30f);
    glColor3f(.64f,.45f,.23f);
    box(-2.66f,2.11f,.07f,.15f,3.50f,.18f);
    box(2.66f,2.11f,.07f,.15f,3.50f,.18f);
    box(0,.40f,.07f,5.45f,.15f,.18f);
    box(0,3.83f,.07f,5.45f,.15f,.18f);
}
inline void mirrorQuad() {
    glBegin(GL_QUADS);
    quad({-2.6f,.44f,0},{2.6f,.44f,0},{2.6f,3.76f,0},{-2.6f,3.76f,0});
    glEnd();
}
