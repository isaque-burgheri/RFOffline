// Real D3D9/WIC integration test. Hidden test surface; no game, login or UI actions.
#include "../src/painel.cpp"
#include <stdexcept>
static void Require(bool condition,const char* message) {if(!condition) throw std::runtime_error(message);}
static uint64_t PixelHash(IDirect3DTexture9* texture,UINT width,UINT height) {
    D3DLOCKED_RECT lock={};Require(SUCCEEDED(texture->LockRect(0,&lock,nullptr,D3DLOCK_READONLY)),"Texture readback failed");
    uint64_t hash=1469598103934665603ULL;
    for(UINT y=0;y<height;y++) for(UINT x=0;x<width*4;x++) {
        hash^=static_cast<const BYTE*>(lock.pBits)[y*lock.Pitch+x];hash*=1099511628211ULL;
    }
    texture->UnlockRect(0);return hash;
}
int main() {
    HWND window=nullptr;IDirect3D9* d3d=nullptr;bool context=false;
    try {
        WNDCLASSW wc={};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"RF_ICON_TEST";
        RegisterClassW(&wc);
        window=CreateWindowW(wc.lpszClassName,L"Texture test",WS_OVERLAPPEDWINDOW,0,0,320,240,nullptr,nullptr,wc.hInstance,nullptr);
        Require(window!=nullptr,"Hidden test surface failed");
        using Factory=IDirect3D9* (WINAPI*)(UINT);
        auto factory=reinterpret_cast<Factory>(GetProcAddress(SystemLibrary(),"Direct3DCreate9"));
        Require(factory!=nullptr,"System Direct3D unavailable");d3d=factory(D3D_SDK_VERSION);
        Require(d3d!=nullptr,"Direct3D factory failed");
        D3DPRESENT_PARAMETERS pp={};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window;pp.BackBufferWidth=256;pp.BackBufferHeight=256;
        Require(SUCCEEDED(d3d->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,window,D3DCREATE_SOFTWARE_VERTEXPROCESSING,&pp,&gameDevice)),"D3D device creation failed");
        ImGui::CreateContext();context=true;LoadIconMap();
        Require(itemIconPaths.count("irtal01")==1,"Talic mapping absent");
        std::string item=itemIconPaths.at("irtal01");
        auto texture=GetIconTexture(item);Require(texture!=nullptr,"Real item PNG did not load");
        D3DSURFACE_DESC desc={};texture->GetLevelDesc(0,&desc);
        Require(desc.Width==64 && desc.Height==64,"Unexpected item dimensions");
        Require(GetIconTexture(item)==texture,"Texture cache did not reuse texture");
        uint64_t itemBefore=PixelHash(texture,desc.Width,desc.Height);
        auto monster=GetIconTexture("monsters/0B007.png");Require(monster!=nullptr,"Real Dagnu PNG did not load");
        monster->GetLevelDesc(0,&desc);Require(desc.Width==256 && desc.Height==256,"Unexpected monster dimensions");
        uint64_t monsterBefore=PixelHash(monster,desc.Width,desc.Height);
        Require(GetIconTexture("monsters/MISSING_TEST.png")==nullptr,"Missing image must use fallback");
        size_t entries=iconTextures.size();GetIconTexture("monsters/MISSING_TEST.png");
        Require(iconTextures.size()==entries,"Missing image cache grew repeatedly");
        for(int n=0;n<3;n++) {
            ReleaseIconTextures();Require(iconTextureBytes==0 && iconTextures.empty(),"Texture cache did not release");
            Require(SUCCEEDED(gameDevice->Reset(&pp)),"Reset failed after releasing textures");
            texture=GetIconTexture(item);Require(texture!=nullptr,"Item image did not reload after Reset");
            Require(PixelHash(texture,64,64)==itemBefore,"Item pixels changed after Reset");
            monster=GetIconTexture("monsters/0B007.png");Require(monster!=nullptr,"Monster image did not reload after Reset");
            Require(PixelHash(monster,256,256)==monsterBefore,"Monster pixels changed after Reset");
        }
        ShutdownIcons();Require(iconTextureBytes==0 && iconTextures.empty(),"Shutdown leaked cached textures");
        ImGui::DestroyContext();context=false;gameDevice->Release();gameDevice=nullptr;d3d->Release();d3d=nullptr;DestroyWindow(window);
        puts("PASS: real item/monster PNG decoding, cache reuse, missing-image fallback, three D3D9 Resets, identical pixel readback and shutdown.");
        return 0;
    } catch(const std::exception& error) {
        fprintf(stderr,"FAIL: %s\n",error.what());ShutdownIcons();
        if(context) ImGui::DestroyContext();if(gameDevice){gameDevice->Release();gameDevice=nullptr;}
        if(d3d)d3d->Release();if(window)DestroyWindow(window);return 1;
    }
}
