#include "window.hpp"
#include "scene.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <thread>
#include <vector>

constexpr int W=960,H=640;
enum Mode { Mirror,Plain,Stencil };

void projection() {
    glViewport(0,0,W,H);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const double n=.2,f=60,top=n*std::tan(42*3.14159265/360);
    glFrustum(-top*W/H,top*W/H,-top,top,n,f);
    glMatrixMode(GL_MODELVIEW);
}
void drawScene(float angle, float orbit, float height, Mode mode) {
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glDepthMask(GL_TRUE); glStencilMask(0xff);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS);
    glDisable(GL_STENCIL_TEST); glDisable(GL_BLEND); glDisable(GL_CULL_FACE);
    const Vec3 eye{9.5f*std::sin(orbit),height,9.5f*std::cos(orbit)};
    Mat4 view=lookAt(eye,{0,1.8f,1.0f});
    glLoadMatrixf(view.m);
    // 1. Opaque geometry first: its depth hides the mirror where needed.
    glEnable(GL_LIGHTING);light();
    floorTiles();objects(angle);wallAndFrame();
    glDisable(GL_LIGHTING);

    // 2. Stencil mask: write 1 only for visible mirror fragments.
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS,1,0xff);
    glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE);
    glColorMask(GL_FALSE,GL_FALSE,GL_FALSE,GL_FALSE);
    glDepthMask(GL_FALSE);
    mirrorQuad();

    // 3. Only stencil==1 passes. Set the depth to the far plane there.
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glDepthMask(GL_TRUE);glStencilMask(0x00);
    glStencilFunc(GL_EQUAL,1,0xff);
    glStencilOp(GL_KEEP,GL_KEEP,GL_KEEP);
    glDepthFunc(GL_ALWAYS);glDepthRange(1,1);
    if(mode==Stencil)glColor3f(.20f,.87f,.52f);
    else glColor3f(.10f,.17f,.23f);
    mirrorQuad();
    glDepthRange(0,1);glDepthFunc(GL_LESS);

    // 4. Reflected view matrix V*R: render the same world into the mask.
    if(mode==Mirror) {
        Mat4 reflected=multiply(view,reflection());
        glLoadMatrixf(reflected.m);
        const double plane[]={0,0,1,0}; // original world half-space z >= 0
        glClipPlane(GL_CLIP_PLANE0,plane);glEnable(GL_CLIP_PLANE0);
        glEnable(GL_LIGHTING);light();
        floorTiles();objects(angle);
        glDisable(GL_LIGHTING);glDisable(GL_CLIP_PLANE0);
        glLoadMatrixf(view.m);

        // 5. Glass tint, still restricted to visible mirror pixels.
        glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(.30f,.49f,.65f,.15f);mirrorQuad();
        glDisable(GL_BLEND);
    }
    glDepthMask(GL_TRUE);glEnable(GL_DEPTH_TEST);
    glStencilMask(0xff);glDisable(GL_STENCIL_TEST);
}
std::vector<unsigned char> readRGB() {
    std::vector<unsigned char> data(W*H*3);
    glFinish();glReadBuffer(GL_BACK);glPixelStorei(GL_PACK_ALIGNMENT,1);
    glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,data.data());
    return data;
}
std::vector<unsigned char> readStencil() {
    std::vector<unsigned char> data(W*H);
    glReadPixels(0,0,W,H,GL_STENCIL_INDEX,GL_UNSIGNED_BYTE,data.data());
    return data;
}
void savePPM(const std::string& path,const std::vector<unsigned char>& rgb) {
    std::ofstream out(path,std::ios::binary);
    out<<"P6\n"<<W<<" "<<H<<"\n255\n";
    for(int y=H-1;y>=0;--y)
        out.write(reinterpret_cast<const char*>(rgb.data()+y*W*3),W*3);
}
bool close(Vec3 a,Vec3 b) {return std::abs(a.x-b.x)<1e-5f&&std::abs(a.y-b.y)<1e-5f&&std::abs(a.z-b.z)<1e-5f;}
void capture(int stencilBits,int depthBits) {
    std::filesystem::create_directories("results");
    const float orbit=.16f,height=3.5f,angle=28;
    drawScene(angle,orbit,height,Mirror);
    auto reflected=readRGB();auto mask=readStencil();
    savePPM("results/reflection.ppm",reflected);
    drawScene(angle,orbit,height,Plain);
    auto plain=readRGB();savePPM("results/plain.ppm",plain);
    drawScene(angle,orbit,height,Stencil);
    savePPM("results/stencil.ppm",readRGB());
    drawScene(92,-.27f,4.1f,Mirror);
    savePPM("results/other_view.ppm",readRGB());
    int maskPixels=0,changed=0,outside=0;
    std::vector<unsigned char> diff(W*H*3,0);
    for(int i=0;i<W*H;++i) {
        if(mask[i]==1)++maskPixels;
        int d=0;
        for(int c=0;c<3;c++)d=std::max(d,std::abs(int(reflected[i*3+c])-int(plain[i*3+c])));
        if(d>0) {++changed;if(mask[i]!=1)++outside;}
        for(int c=0;c<3;c++)diff[i*3+c]=static_cast<unsigned char>(std::min(d*3,255));
    }
    savePPM("results/difference.ppm",diff);
    Vec3 p{1.5f,2.0f,3.0f};
    bool mathOK=close(transform(reflection(),p),{1.5f,2.0f,-3.0f}) &&
        close(transform(multiply(reflection(),reflection()),p),p) &&
        close(transform(reflection(),{1,2,0}),{1,2,0});
    unsigned int error=glGetError();
    std::ofstream report("results/measurements.txt");
    report<<"Renderer: "<<glGetString(GL_RENDERER)<<"\n"
          <<"OpenGL: "<<glGetString(GL_VERSION)<<"\n"
          <<"Resolution: "<<W<<" x "<<H<<"\n"
          <<"Stencil bits: "<<stencilBits<<"\nDepth bits: "<<depthBits<<"\n"
          <<"Mask pixels: "<<maskPixels<<"\nChanged pixels: "<<changed
          <<"\nChanged outside stencil: "<<outside<<"\n"
          <<"Matrix tests: "<<(mathOK?"3/3":"FAILED")<<"\nGL error: "<<error<<"\n";
    report.close();
    if(!mathOK||outside!=0||changed<100||maskPixels<100||error!=0)
        throw std::runtime_error("Capture verification failed");
    std::cout<<"Capture verified: "<<changed<<" changed pixels, "<<outside<<" outside mask\n";
}
int main(int argc,char** argv) {
    try {
        bool test=argc>1&&std::string(argv[1])=="--capture";
        Window window(W,H,test);
        int stencil=0,depth=0;glGetIntegerv(GL_STENCIL_BITS,&stencil);glGetIntegerv(GL_DEPTH_BITS,&depth);
        if(stencil<1||depth<1)throw std::runtime_error("Depth or stencil buffer unavailable");
        glClearColor(.075f,.10f,.14f,1);glClearStencil(0);
        glEnable(GL_LIGHT0);glEnable(GL_COLOR_MATERIAL);glEnable(GL_NORMALIZE);
        glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
        glShadeModel(GL_SMOOTH);projection();
        if(test) {capture(stencil,depth);return 0;}
        float angle=28,orbit=.16f,height=3.5f;bool paused=false;
        Mode mode=Mirror;bool old[10]{};
        auto last=std::chrono::steady_clock::now();
        while(window.poll()&&!window.key(KeyEscape)) {
            auto now=std::chrono::steady_clock::now();
            float dt=std::min(.05f,std::chrono::duration<float>(now-last).count());last=now;
            auto pressed=[&](Key k){bool a=window.key(k),b=a&&!old[k];old[k]=a;return b;};
            if(pressed(Pause))paused=!paused;
            if(pressed(Toggle))mode=mode==Mirror?Plain:Mirror;
            if(pressed(Mask))mode=mode==Stencil?Mirror:Stencil;
            if(pressed(Reset)){angle=28;orbit=.16f;height=3.5f;mode=Mirror;paused=false;}
            orbit=std::clamp(orbit+(window.key(Right)-window.key(Left))*.65f*dt,-.65f,.65f);
            height=std::clamp(height+(window.key(Up)-window.key(Down))*2*dt,2.1f,5.f);
            if(!paused)angle=std::fmod(angle+40*dt,360.f);
            drawScene(angle,orbit,height,mode);
            if(pressed(Save))savePPM("screenshot.ppm",readRGB());
            window.title(std::string("Mirror | ")+(mode==Mirror?"REFLECTION":mode==Plain?"PLAIN":"STENCIL")+
                " | 1: mirror  2: mask  arrows: camera  SPACE: pause  R: reset  S: save");
            window.swap();std::this_thread::sleep_for(std::chrono::milliseconds(8));
        }
    } catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
