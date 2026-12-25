#pragma once
#include <cmath>

struct Vec3 {
    float x,y,z;
    Vec3 operator-(Vec3 b) const { return {x-b.x,y-b.y,z-b.z}; }
};
inline float dot(Vec3 a,Vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vec3 cross(Vec3 a,Vec3 b) {
    return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
inline Vec3 unit(Vec3 a) {
    float l=std::sqrt(dot(a,a));
    return {a.x/l,a.y/l,a.z/l};
}
// Column-major matrix, as required by glLoadMatrixf.
struct Mat4 { float m[16]; };
inline Mat4 lookAt(Vec3 eye,Vec3 target) {
    Vec3 f=unit(target-eye), r=unit(cross(f,{0,1,0})), u=cross(r,f);
    return {{r.x,u.x,-f.x,0, r.y,u.y,-f.y,0,
             r.z,u.z,-f.z,0, -dot(r,eye),-dot(u,eye),dot(f,eye),1}};
}
inline Mat4 reflection() {
    // Mirror plane z=0. (x,y,z) becomes (x,y,-z).
    return {{1,0,0,0, 0,1,0,0, 0,0,-1,0, 0,0,0,1}};
}
inline Mat4 multiply(Mat4 a,Mat4 b) {
    Mat4 c{};
    for(int col=0;col<4;++col)
        for(int row=0;row<4;++row)
            for(int k=0;k<4;++k)
                c.m[col*4+row]+=a.m[k*4+row]*b.m[col*4+k];
    return c;
}
inline Vec3 transform(Mat4 a,Vec3 p) {
    return {a.m[0]*p.x+a.m[4]*p.y+a.m[8]*p.z+a.m[12],
            a.m[1]*p.x+a.m[5]*p.y+a.m[9]*p.z+a.m[13],
            a.m[2]*p.x+a.m[6]*p.y+a.m[10]*p.z+a.m[14]};
}
