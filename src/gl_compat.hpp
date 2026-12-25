#pragma once
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <GL/gl.h>
#else
// The small subset of OpenGL 1.x used by this project.
// No SDK headers are required for the Linux runtime build.
using GLenum=unsigned int; using GLbitfield=unsigned int;
using GLint=int; using GLuint=unsigned int; using GLsizei=int;
using GLboolean=unsigned char; using GLfloat=float;
using GLdouble=double; using GLubyte=unsigned char;
constexpr GLenum GL_COLOR_BUFFER_BIT=0x4000, GL_DEPTH_BUFFER_BIT=0x100,
 GL_STENCIL_BUFFER_BIT=0x400, GL_DEPTH_TEST=0xB71, GL_STENCIL_TEST=0xB90,
 GL_MODELVIEW=0x1700, GL_PROJECTION=0x1701, GL_QUADS=7, GL_TRIANGLES=4,
 GL_TRIANGLE_STRIP=5, GL_ALWAYS=0x207, GL_LESS=0x201, GL_EQUAL=0x202,
 GL_KEEP=0x1E00, GL_REPLACE=0x1E01, GL_CLIP_PLANE0=0x3000,
 GL_BLEND=0xBE2, GL_SRC_ALPHA=0x302, GL_ONE_MINUS_SRC_ALPHA=0x303,
 GL_RGB=0x1907, GL_UNSIGNED_BYTE=0x1401, GL_STENCIL_INDEX=0x1901,
 GL_STENCIL_BITS=0xD57, GL_PACK_ALIGNMENT=0xD05, GL_RENDERER=0x1F01,
 GL_VERSION=0x1F02, GL_LIGHTING=0xB50, GL_LIGHT0=0x4000,
 GL_POSITION=0x1203, GL_DIFFUSE=0x1201, GL_AMBIENT=0x1200,
 GL_COLOR_MATERIAL=0xB57, GL_FRONT_AND_BACK=0x408, GL_AMBIENT_AND_DIFFUSE=0x1602,
 GL_NORMALIZE=0xBA1, GL_CULL_FACE=0xB44, GL_SMOOTH=0x1D01,
 GL_BACK=0x405, GL_DEPTH_BITS=0xD56;
constexpr GLboolean GL_TRUE=1, GL_FALSE=0;
extern "C" {
void glClearColor(float,float,float,float); void glClearStencil(int);
void glClear(GLbitfield); void glEnable(GLenum); void glDisable(GLenum);
void glViewport(int,int,int,int); void glMatrixMode(GLenum); void glLoadIdentity();
void glLoadMatrixf(const float*); void glMultMatrixf(const float*);
void glFrustum(double,double,double,double,double,double);
void glPushMatrix(); void glPopMatrix(); void glTranslatef(float,float,float);
void glRotatef(float,float,float,float); void glScalef(float,float,float);
void glBegin(GLenum); void glEnd(); void glVertex3f(float,float,float);
void glNormal3f(float,float,float); void glColor3f(float,float,float);
void glColor4f(float,float,float,float); void glColorMask(GLboolean,GLboolean,GLboolean,GLboolean);
void glDepthMask(GLboolean); void glDepthFunc(GLenum); void glDepthRange(double,double);
void glStencilMask(GLuint); void glStencilFunc(GLenum,GLint,GLuint);
void glStencilOp(GLenum,GLenum,GLenum); void glClipPlane(GLenum,const double*);
void glBlendFunc(GLenum,GLenum); void glReadPixels(int,int,int,int,GLenum,GLenum,void*);
void glPixelStorei(GLenum,int); void glGetIntegerv(GLenum,int*);
const GLubyte* glGetString(GLenum); GLenum glGetError(); void glFinish();
void glLightfv(GLenum,GLenum,const float*); void glColorMaterial(GLenum,GLenum);
void glShadeModel(GLenum); void glReadBuffer(GLenum);
}
#endif
