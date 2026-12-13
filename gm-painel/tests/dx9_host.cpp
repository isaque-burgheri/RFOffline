#define WIN32_LEAN_AND_MEAN
#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include <cstdio>
#include <string>
static std::string chat;
static bool editing;
static IDirect3DDevice9* device;
static D3DPRESENT_PARAMETERS pp;
static LRESULT CALLBACK Proc(HWND w,UINT m,WPARAM p,LPARAM l) {
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    if(m==WM_KEYDOWN && p==VK_ESCAPE){if(editing)editing=false;else DestroyWindow(w);return 0;}
    if(m==WM_KEYDOWN && p==VK_RETURN){
        if(editing) {FILE* f=fopen("host-comandos.log","ab");if(f){fprintf(f,"%s\n",chat.c_str());fclose(f);}chat.clear();}
        editing=true;
    }
    if(m==WM_CHAR && editing && p>=32 && p<127) chat+=static_cast<char>(p);
    if(m==WM_ACTIVATEAPP && p && device) device->Reset(&pp);
    return DefWindowProcW(w,m,p,l);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR args,int) {
    SetProcessDPIAware();
    WNDCLASSW cls={};cls.lpfnWndProc=Proc;cls.hInstance=instance;cls.lpszClassName=L"RF_GM_DX9_TEST";cls.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassW(&cls);
    bool windowed=wcsstr(args,L"--windowed")!=nullptr;
    bool resetTest=wcsstr(args,L"--reset-test")!=nullptr;
    int width=windowed?1100:GetSystemMetrics(SM_CXSCREEN),height=windowed?850:GetSystemMetrics(SM_CYSCREEN);
    HWND w=CreateWindowW(cls.lpszClassName,L"RF Offline - Teste DirectX 9",windowed?WS_OVERLAPPEDWINDOW:WS_POPUP,0,0,width,height,nullptr,nullptr,instance,nullptr);
    IDirect3D9* d3d=Direct3DCreate9(D3D_SDK_VERSION);if(!d3d)return 1;
    pp={};pp.Windowed=windowed;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=w;pp.BackBufferFormat=windowed?D3DFMT_UNKNOWN:D3DFMT_X8R8G8B8;
    pp.BackBufferWidth=width;pp.BackBufferHeight=height;pp.PresentationInterval=D3DPRESENT_INTERVAL_ONE;
    HRESULT hr=d3d->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,w,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&device);
    if(FAILED(hr)) return 2;
    ShowWindow(w,SW_SHOW);SetForegroundWindow(w);
    IDirectInput8W* di=nullptr;IDirectInputDevice8W* keyboard=nullptr;
    if(SUCCEEDED(DirectInput8Create(instance,DIRECTINPUT_VERSION,IID_IDirectInput8W,reinterpret_cast<void**>(&di),nullptr))) {
        di->CreateDevice(GUID_SysKeyboard,&keyboard,nullptr);
        if(keyboard){keyboard->SetDataFormat(&c_dfDIKeyboard);keyboard->SetCooperativeLevel(w,DISCL_FOREGROUND|DISCL_NONEXCLUSIVE);keyboard->Acquire();}
    }
    MSG msg={};ULONGLONG start=GetTickCount64();
    ULONGLONG nextReset=start+10000; int resetCount=0;
    while(msg.message!=WM_QUIT && GetTickCount64()-start<600000) {
        if(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);continue;}
        if(device->TestCooperativeLevel()==D3DERR_DEVICENOTRESET) device->Reset(&pp);
        if(resetTest && resetCount<3 && GetTickCount64()>=nextReset) {
            HRESULT resetResult=device->Reset(&pp);
            FILE* report=fopen("host-reset.log","ab");
            if(report){fprintf(report,"reset %d HRESULT=0x%08lx\n",++resetCount,static_cast<unsigned long>(resetResult));fclose(report);}
            nextReset=GetTickCount64()+10000;
        }
        if(keyboard){BYTE keys[256];keyboard->GetDeviceState(sizeof(keys),keys);}
        device->Clear(0,nullptr,D3DCLEAR_TARGET,D3DCOLOR_XRGB(10,26,39),1,0);
        if(SUCCEEDED(device->BeginScene())) device->EndScene();
        device->Present(nullptr,nullptr,nullptr,nullptr);
        Sleep(8);
    }
    if(keyboard) keyboard->Release();if(di)di->Release();device->Release();d3d->Release();return 0;
}
