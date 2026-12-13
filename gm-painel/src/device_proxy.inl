// Keep our own COM dispatch table. Drivers may replace their internal vtables.
class PanelDevice;
class PanelChain final : public IDirect3DSwapChain9 {
    IDirect3DSwapChain9* real_;
    PanelDevice* owner_;
    ULONG refs_=1;
public:
    PanelChain(IDirect3DSwapChain9*,PanelDevice*);
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**) noexcept override;
    ULONG STDMETHODCALLTYPE AddRef() noexcept override { ++refs_; return real_->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() noexcept override;
    HRESULT STDMETHODCALLTYPE Present(const RECT*,const RECT*,HWND,const RGNDATA*,DWORD) noexcept override;
    HRESULT STDMETHODCALLTYPE GetFrontBufferData(IDirect3DSurface9* p) noexcept override {return real_->GetFrontBufferData(p);}
    HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT i,D3DBACKBUFFER_TYPE t,IDirect3DSurface9** p) noexcept override {return real_->GetBackBuffer(i,t,p);}
    HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* p) noexcept override {return real_->GetRasterStatus(p);}
    HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* p) noexcept override {return real_->GetDisplayMode(p);}
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPresentParameters(D3DPRESENT_PARAMETERS* p) noexcept override {return real_->GetPresentParameters(p);}
};
class PanelDevice final : public IDirect3DDevice9 {
    IDirect3DDevice9* real_;
    ULONG refs_=1;
    bool rendered_=false;
public:
    explicit PanelDevice(IDirect3DDevice9* real):real_(real) {}
    void BeforePresent() { if(!rendered_) RenderPanel(real_); }
    void AfterPresent() { rendered_=false; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) noexcept override {
        if(!out) return E_POINTER;
        if(iid==IID_IUnknown || iid==IID_IDirect3DDevice9) { *out=static_cast<IDirect3DDevice9*>(this); AddRef(); return S_OK; }
        return real_->QueryInterface(iid,out);
    }
    ULONG STDMETHODCALLTYPE AddRef() noexcept override { ++refs_; return real_->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() noexcept override {
        if(--refs_==0) {
            if(ready && gameDevice==real_) {
                opened=false; confirmation.clear();
                if(!pending.empty()) CancelSend();
                if(IsWindow(gameWindow) && reinterpret_cast<WNDPROC>(GetWindowLongPtrW(gameWindow,GWLP_WNDPROC))==WindowProc)
                    SetWindowLongPtrW(gameWindow,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(gameProc));
                ShutdownIcons();
                ready=false; ImGui_ImplDX9_Shutdown(); ImGui_ImplWin32_Shutdown(); ImGui::DestroyContext();
                gameDevice=nullptr;
            }
            ULONG count=real_->Release(); delete this; return count;
        }
        return real_->Release();
    }
    HRESULT STDMETHODCALLTYPE Present(const RECT* a,const RECT* b,HWND w,const RGNDATA* r) noexcept override {
        BeforePresent(); HRESULT hr=real_->Present(a,b,w,r); AfterPresent(); return hr;
    }
    HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS* pp) noexcept override {
        if(ready) {ReleaseIconTextures();ImGui_ImplDX9_InvalidateDeviceObjects();}
        HRESULT hr=real_->Reset(pp);
        if(ready && SUCCEEDED(hr)) ImGui_ImplDX9_CreateDeviceObjects();
        rendered_=false; Log(SUCCEEDED(hr)?"Reset DirectX OK.":"Reset DirectX pendente."); return hr;
    }
    HRESULT STDMETHODCALLTYPE EndScene() noexcept override {
        IDirect3DSurface9 *target=nullptr,*back=nullptr;
        real_->GetRenderTarget(0,&target); real_->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back);
        bool mainTarget=target && target==back;
        if(target) target->Release(); if(back) back->Release();
        if(mainTarget) { RenderPanel(real_,true); rendered_=true; }
        return real_->EndScene();
    }
    HRESULT STDMETHODCALLTYPE GetSwapChain(UINT index,IDirect3DSwapChain9** out) noexcept override {
        HRESULT hr=real_->GetSwapChain(index,out);
        if(SUCCEEDED(hr) && out && *out) *out=new PanelChain(*out,this);
        return hr;
    }
    HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pp,IDirect3DSwapChain9** out) noexcept override {
        HRESULT hr=real_->CreateAdditionalSwapChain(pp,out);
        if(SUCCEEDED(hr) && out && *out) *out=new PanelChain(*out,this);
        return hr;
    }
#define RF_GM_CUSTOM_QueryInterface
#define RF_GM_CUSTOM_AddRef
#define RF_GM_CUSTOM_Release
#define RF_GM_CUSTOM_Present
#define RF_GM_CUSTOM_Reset
#define RF_GM_CUSTOM_EndScene
#define RF_GM_CUSTOM_GetSwapChain
#define RF_GM_CUSTOM_CreateAdditionalSwapChain
#include "device_forward.inl"
};
PanelChain::PanelChain(IDirect3DSwapChain9* real,PanelDevice* owner):real_(real),owner_(owner) {owner_->AddRef();}
HRESULT STDMETHODCALLTYPE PanelChain::QueryInterface(REFIID iid,void** out) noexcept {
    if(!out) return E_POINTER;
    if(iid==IID_IUnknown || iid==IID_IDirect3DSwapChain9) {*out=static_cast<IDirect3DSwapChain9*>(this);AddRef();return S_OK;}
    return real_->QueryInterface(iid,out);
}
ULONG STDMETHODCALLTYPE PanelChain::Release() noexcept {
    ULONG count=real_->Release();
    if(--refs_==0) {owner_->Release();delete this;}
    return count;
}
HRESULT STDMETHODCALLTYPE PanelChain::Present(const RECT* a,const RECT* b,HWND w,const RGNDATA* r,DWORD flags) noexcept {
    owner_->BeforePresent(); HRESULT hr=real_->Present(a,b,w,r,flags); owner_->AfterPresent();return hr;
}
HRESULT STDMETHODCALLTYPE PanelChain::GetDevice(IDirect3DDevice9** out) noexcept {
    if(!out) return E_POINTER; *out=owner_;owner_->AddRef();return S_OK;
}
