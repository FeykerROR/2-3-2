#pragma once
#include "gl_compat.hpp"
#include <stdexcept>
#include <string>

enum Key { Left,Right,Up,Down,Pause,Toggle,Mask,Reset,Save,KeyEscape };
#ifdef _WIN32
class Window {
    HWND hwnd=nullptr; HDC dc=nullptr; HGLRC rc=nullptr;
    static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l) {
        if(m==WM_CLOSE) { PostQuitMessage(0); return 0; }
        return DefWindowProcA(h,m,w,l);
    }
public:
    Window(int width,int height,bool hidden) {
        HINSTANCE instance=GetModuleHandleA(nullptr);
        WNDCLASSA wc{}; wc.style=CS_OWNDC; wc.lpfnWndProc=proc;
        wc.hInstance=instance; wc.lpszClassName="MirrorGL";
        wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
        RegisterClassA(&wc);
        const DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
        RECT rect{0,0,width,height}; AdjustWindowRect(&rect,style,FALSE);
        hwnd=CreateWindowA(wc.lpszClassName,"Mirror Lab",style,
            CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,
            nullptr,nullptr,instance,nullptr);
        if(!hwnd) throw std::runtime_error("Window creation failed");
        dc=GetDC(hwnd);
        PIXELFORMATDESCRIPTOR p{}; p.nSize=sizeof(p);p.nVersion=1;
        p.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
        p.iPixelType=PFD_TYPE_RGBA; p.cColorBits=24; p.cDepthBits=24;
        p.cStencilBits=8; p.iLayerType=PFD_MAIN_PLANE;
        int format=ChoosePixelFormat(dc,&p);
        if(!format||!SetPixelFormat(dc,format,&p))
            throw std::runtime_error("Pixel format failed");
        rc=wglCreateContext(dc);
        if(!rc||!wglMakeCurrent(dc,rc)) throw std::runtime_error("WGL failed");
        if(!hidden) ShowWindow(hwnd,SW_SHOW);
    }
    bool poll() {
        MSG m;
        while(PeekMessageA(&m,nullptr,0,0,PM_REMOVE)) {
            if(m.message==WM_QUIT) return false;
            TranslateMessage(&m);DispatchMessageA(&m);
        }
        return true;
    }
    bool key(Key k) const {
        const int keys[]={VK_LEFT,VK_RIGHT,VK_UP,VK_DOWN,VK_SPACE,'1','2','R','S',VK_ESCAPE};
        return (GetAsyncKeyState(keys[k])&0x8000)!=0;
    }
    void title(const std::string& s) { SetWindowTextA(hwnd,s.c_str()); }
    void swap() { SwapBuffers(dc); }
    ~Window() { wglMakeCurrent(nullptr,nullptr); if(rc)wglDeleteContext(rc);
        if(dc)ReleaseDC(hwnd,dc);
        if(hwnd)DestroyWindow(hwnd); }
};
#else
// SDL2 is used only to create a Linux window and OpenGL context.
extern "C" {
int SDL_Init(unsigned int); void SDL_Quit(); const char* SDL_GetError();
int SDL_GL_SetAttribute(int,int);
void* SDL_CreateWindow(const char*,int,int,int,int,unsigned int);
void SDL_DestroyWindow(void*); void* SDL_GL_CreateContext(void*);
void SDL_GL_DeleteContext(void*); void SDL_GL_SwapWindow(void*);
int SDL_GL_SetSwapInterval(int); int SDL_PollEvent(void*);
const unsigned char* SDL_GetKeyboardState(int*);
void SDL_SetWindowTitle(void*,const char*);
}
class Window {
    void* window=nullptr; void* context=nullptr;
public:
    Window(int width,int height,bool hidden) {
        if(SDL_Init(32)!=0) throw std::runtime_error(SDL_GetError());
        SDL_GL_SetAttribute(5,1); // double buffer
        SDL_GL_SetAttribute(6,24); // depth
        SDL_GL_SetAttribute(7,8); // stencil
        window=SDL_CreateWindow("Mirror Lab",0,0,width,height,2|(hidden?8:4));
        if(!window) throw std::runtime_error(SDL_GetError());
        context=SDL_GL_CreateContext(window);
        if(!context) throw std::runtime_error(SDL_GetError());
        SDL_GL_SetSwapInterval(1);
    }
    bool poll() {
        alignas(8) unsigned int event[16]{};
        while(SDL_PollEvent(event)) if(event[0]==0x100) return false;
        return true;
    }
    bool key(Key k) const {
        const int codes[]={80,79,82,81,44,30,31,21,22,41};
        return SDL_GetKeyboardState(nullptr)[codes[k]]!=0;
    }
    void title(const std::string& s) { SDL_SetWindowTitle(window,s.c_str()); }
    void swap() { SDL_GL_SwapWindow(window); }
    ~Window() { if(context)SDL_GL_DeleteContext(context);
        if(window)SDL_DestroyWindow(window);
        SDL_Quit(); }
};
#endif
