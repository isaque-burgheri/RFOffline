// Generated from the vendored d3d9.h; do not edit by hand.
// Include INSIDE a public class deriving IDirect3DDevice9.
// Requires member IDirect3DDevice9* real_.
// Define RF_GM_CUSTOM_<MethodName> to omit a forwarding override.
// No include guard: deliberately usable in more than one wrapper class.

// vtable slot 0
#ifndef RF_GM_CUSTOM_QueryInterface
HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) noexcept override { return real_->QueryInterface(riid, ppvObject); }
#endif

// vtable slot 1
#ifndef RF_GM_CUSTOM_AddRef
ULONG STDMETHODCALLTYPE AddRef() noexcept override { return real_->AddRef(); }
#endif

// vtable slot 2
#ifndef RF_GM_CUSTOM_Release
ULONG STDMETHODCALLTYPE Release() noexcept override { return real_->Release(); }
#endif

// vtable slot 3
#ifndef RF_GM_CUSTOM_TestCooperativeLevel
HRESULT STDMETHODCALLTYPE TestCooperativeLevel() noexcept override { return real_->TestCooperativeLevel(); }
#endif

// vtable slot 4
#ifndef RF_GM_CUSTOM_GetAvailableTextureMem
UINT STDMETHODCALLTYPE GetAvailableTextureMem() noexcept override { return real_->GetAvailableTextureMem(); }
#endif

// vtable slot 5
#ifndef RF_GM_CUSTOM_EvictManagedResources
HRESULT STDMETHODCALLTYPE EvictManagedResources() noexcept override { return real_->EvictManagedResources(); }
#endif

// vtable slot 6
#ifndef RF_GM_CUSTOM_GetDirect3D
HRESULT STDMETHODCALLTYPE GetDirect3D(IDirect3D9** ppD3D9) noexcept override { return real_->GetDirect3D(ppD3D9); }
#endif

// vtable slot 7
#ifndef RF_GM_CUSTOM_GetDeviceCaps
HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3DCAPS9* pCaps) noexcept override { return real_->GetDeviceCaps(pCaps); }
#endif

// vtable slot 8
#ifndef RF_GM_CUSTOM_GetDisplayMode
HRESULT STDMETHODCALLTYPE GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) noexcept override { return real_->GetDisplayMode(iSwapChain, pMode); }
#endif

// vtable slot 9
#ifndef RF_GM_CUSTOM_GetCreationParameters
HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *pParameters) noexcept override { return real_->GetCreationParameters(pParameters); }
#endif

// vtable slot 10
#ifndef RF_GM_CUSTOM_SetCursorProperties
HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap) noexcept override { return real_->SetCursorProperties(XHotSpot, YHotSpot, pCursorBitmap); }
#endif

// vtable slot 11
#ifndef RF_GM_CUSTOM_SetCursorPosition
void STDMETHODCALLTYPE SetCursorPosition(int X, int Y, DWORD Flags) noexcept override { real_->SetCursorPosition(X, Y, Flags); }
#endif

// vtable slot 12
#ifndef RF_GM_CUSTOM_ShowCursor
WINBOOL STDMETHODCALLTYPE ShowCursor(WINBOOL bShow) noexcept override { return real_->ShowCursor(bShow); }
#endif

// vtable slot 13
#ifndef RF_GM_CUSTOM_CreateAdditionalSwapChain
HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** pSwapChain) noexcept override { return real_->CreateAdditionalSwapChain(pPresentationParameters, pSwapChain); }
#endif

// vtable slot 14
#ifndef RF_GM_CUSTOM_GetSwapChain
HRESULT STDMETHODCALLTYPE GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** pSwapChain) noexcept override { return real_->GetSwapChain(iSwapChain, pSwapChain); }
#endif

// vtable slot 15
#ifndef RF_GM_CUSTOM_GetNumberOfSwapChains
UINT STDMETHODCALLTYPE GetNumberOfSwapChains() noexcept override { return real_->GetNumberOfSwapChains(); }
#endif

// vtable slot 16
#ifndef RF_GM_CUSTOM_Reset
HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) noexcept override { return real_->Reset(pPresentationParameters); }
#endif

// vtable slot 17
#ifndef RF_GM_CUSTOM_Present
HRESULT STDMETHODCALLTYPE Present(const RECT *src_rect, const RECT *dst_rect, HWND dst_window_override, const RGNDATA *dirty_region) noexcept override { return real_->Present(src_rect, dst_rect, dst_window_override, dirty_region); }
#endif

// vtable slot 18
#ifndef RF_GM_CUSTOM_GetBackBuffer
HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) noexcept override { return real_->GetBackBuffer(iSwapChain, iBackBuffer, Type, ppBackBuffer); }
#endif

// vtable slot 19
#ifndef RF_GM_CUSTOM_GetRasterStatus
HRESULT STDMETHODCALLTYPE GetRasterStatus(UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus) noexcept override { return real_->GetRasterStatus(iSwapChain, pRasterStatus); }
#endif

// vtable slot 20
#ifndef RF_GM_CUSTOM_SetDialogBoxMode
HRESULT STDMETHODCALLTYPE SetDialogBoxMode(WINBOOL bEnableDialogs) noexcept override { return real_->SetDialogBoxMode(bEnableDialogs); }
#endif

// vtable slot 21
#ifndef RF_GM_CUSTOM_SetGammaRamp
void STDMETHODCALLTYPE SetGammaRamp(UINT swapchain_idx, DWORD flags, const D3DGAMMARAMP *ramp) noexcept override { real_->SetGammaRamp(swapchain_idx, flags, ramp); }
#endif

// vtable slot 22
#ifndef RF_GM_CUSTOM_GetGammaRamp
void STDMETHODCALLTYPE GetGammaRamp(UINT iSwapChain, D3DGAMMARAMP* pRamp) noexcept override { real_->GetGammaRamp(iSwapChain, pRamp); }
#endif

// vtable slot 23
#ifndef RF_GM_CUSTOM_CreateTexture
HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle) noexcept override { return real_->CreateTexture(Width, Height, Levels, Usage, Format, Pool, ppTexture, pSharedHandle); }
#endif

// vtable slot 24
#ifndef RF_GM_CUSTOM_CreateVolumeTexture
HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle) noexcept override { return real_->CreateVolumeTexture(Width, Height, Depth, Levels, Usage, Format, Pool, ppVolumeTexture, pSharedHandle); }
#endif

// vtable slot 25
#ifndef RF_GM_CUSTOM_CreateCubeTexture
HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle) noexcept override { return real_->CreateCubeTexture(EdgeLength, Levels, Usage, Format, Pool, ppCubeTexture, pSharedHandle); }
#endif

// vtable slot 26
#ifndef RF_GM_CUSTOM_CreateVertexBuffer
HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle) noexcept override { return real_->CreateVertexBuffer(Length, Usage, FVF, Pool, ppVertexBuffer, pSharedHandle); }
#endif

// vtable slot 27
#ifndef RF_GM_CUSTOM_CreateIndexBuffer
HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle) noexcept override { return real_->CreateIndexBuffer(Length, Usage, Format, Pool, ppIndexBuffer, pSharedHandle); }
#endif

// vtable slot 28
#ifndef RF_GM_CUSTOM_CreateRenderTarget
HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, WINBOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) noexcept override { return real_->CreateRenderTarget(Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pSharedHandle); }
#endif

// vtable slot 29
#ifndef RF_GM_CUSTOM_CreateDepthStencilSurface
HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, WINBOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) noexcept override { return real_->CreateDepthStencilSurface(Width, Height, Format, MultiSample, MultisampleQuality, Discard, ppSurface, pSharedHandle); }
#endif

// vtable slot 30
#ifndef RF_GM_CUSTOM_UpdateSurface
HRESULT STDMETHODCALLTYPE UpdateSurface(IDirect3DSurface9 *src_surface, const RECT *src_rect, IDirect3DSurface9 *dst_surface, const POINT *dst_point) noexcept override { return real_->UpdateSurface(src_surface, src_rect, dst_surface, dst_point); }
#endif

// vtable slot 31
#ifndef RF_GM_CUSTOM_UpdateTexture
HRESULT STDMETHODCALLTYPE UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture) noexcept override { return real_->UpdateTexture(pSourceTexture, pDestinationTexture); }
#endif

// vtable slot 32
#ifndef RF_GM_CUSTOM_GetRenderTargetData
HRESULT STDMETHODCALLTYPE GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface) noexcept override { return real_->GetRenderTargetData(pRenderTarget, pDestSurface); }
#endif

// vtable slot 33
#ifndef RF_GM_CUSTOM_GetFrontBufferData
HRESULT STDMETHODCALLTYPE GetFrontBufferData(UINT iSwapChain, IDirect3DSurface9* pDestSurface) noexcept override { return real_->GetFrontBufferData(iSwapChain, pDestSurface); }
#endif

// vtable slot 34
#ifndef RF_GM_CUSTOM_StretchRect
HRESULT STDMETHODCALLTYPE StretchRect(IDirect3DSurface9 *src_surface, const RECT *src_rect, IDirect3DSurface9 *dst_surface, const RECT *dst_rect, D3DTEXTUREFILTERTYPE filter) noexcept override { return real_->StretchRect(src_surface, src_rect, dst_surface, dst_rect, filter); }
#endif

// vtable slot 35
#ifndef RF_GM_CUSTOM_ColorFill
HRESULT STDMETHODCALLTYPE ColorFill(IDirect3DSurface9 *surface, const RECT *rect, D3DCOLOR color) noexcept override { return real_->ColorFill(surface, rect, color); }
#endif

// vtable slot 36
#ifndef RF_GM_CUSTOM_CreateOffscreenPlainSurface
HRESULT STDMETHODCALLTYPE CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) noexcept override { return real_->CreateOffscreenPlainSurface(Width, Height, Format, Pool, ppSurface, pSharedHandle); }
#endif

// vtable slot 37
#ifndef RF_GM_CUSTOM_SetRenderTarget
HRESULT STDMETHODCALLTYPE SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget) noexcept override { return real_->SetRenderTarget(RenderTargetIndex, pRenderTarget); }
#endif

// vtable slot 38
#ifndef RF_GM_CUSTOM_GetRenderTarget
HRESULT STDMETHODCALLTYPE GetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) noexcept override { return real_->GetRenderTarget(RenderTargetIndex, ppRenderTarget); }
#endif

// vtable slot 39
#ifndef RF_GM_CUSTOM_SetDepthStencilSurface
HRESULT STDMETHODCALLTYPE SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) noexcept override { return real_->SetDepthStencilSurface(pNewZStencil); }
#endif

// vtable slot 40
#ifndef RF_GM_CUSTOM_GetDepthStencilSurface
HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) noexcept override { return real_->GetDepthStencilSurface(ppZStencilSurface); }
#endif

// vtable slot 41
#ifndef RF_GM_CUSTOM_BeginScene
HRESULT STDMETHODCALLTYPE BeginScene() noexcept override { return real_->BeginScene(); }
#endif

// vtable slot 42
#ifndef RF_GM_CUSTOM_EndScene
HRESULT STDMETHODCALLTYPE EndScene() noexcept override { return real_->EndScene(); }
#endif

// vtable slot 43
#ifndef RF_GM_CUSTOM_Clear
HRESULT STDMETHODCALLTYPE Clear(DWORD rect_count, const D3DRECT *rects, DWORD flags, D3DCOLOR color, float z, DWORD stencil) noexcept override { return real_->Clear(rect_count, rects, flags, color, z, stencil); }
#endif

// vtable slot 44
#ifndef RF_GM_CUSTOM_SetTransform
HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) noexcept override { return real_->SetTransform(state, matrix); }
#endif

// vtable slot 45
#ifndef RF_GM_CUSTOM_GetTransform
HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) noexcept override { return real_->GetTransform(State, pMatrix); }
#endif

// vtable slot 46
#ifndef RF_GM_CUSTOM_MultiplyTransform
HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) noexcept override { return real_->MultiplyTransform(state, matrix); }
#endif

// vtable slot 47
#ifndef RF_GM_CUSTOM_SetViewport
HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9 *viewport) noexcept override { return real_->SetViewport(viewport); }
#endif

// vtable slot 48
#ifndef RF_GM_CUSTOM_GetViewport
HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9* pViewport) noexcept override { return real_->GetViewport(pViewport); }
#endif

// vtable slot 49
#ifndef RF_GM_CUSTOM_SetMaterial
HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9 *material) noexcept override { return real_->SetMaterial(material); }
#endif

// vtable slot 50
#ifndef RF_GM_CUSTOM_GetMaterial
HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9* pMaterial) noexcept override { return real_->GetMaterial(pMaterial); }
#endif

// vtable slot 51
#ifndef RF_GM_CUSTOM_SetLight
HRESULT STDMETHODCALLTYPE SetLight(DWORD index, const D3DLIGHT9 *light) noexcept override { return real_->SetLight(index, light); }
#endif

// vtable slot 52
#ifndef RF_GM_CUSTOM_GetLight
HRESULT STDMETHODCALLTYPE GetLight(DWORD Index, D3DLIGHT9* arg1) noexcept override { return real_->GetLight(Index, arg1); }
#endif

// vtable slot 53
#ifndef RF_GM_CUSTOM_LightEnable
HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index, WINBOOL Enable) noexcept override { return real_->LightEnable(Index, Enable); }
#endif

// vtable slot 54
#ifndef RF_GM_CUSTOM_GetLightEnable
HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index, WINBOOL* pEnable) noexcept override { return real_->GetLightEnable(Index, pEnable); }
#endif

// vtable slot 55
#ifndef RF_GM_CUSTOM_SetClipPlane
HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD index, const float *plane) noexcept override { return real_->SetClipPlane(index, plane); }
#endif

// vtable slot 56
#ifndef RF_GM_CUSTOM_GetClipPlane
HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index, float* pPlane) noexcept override { return real_->GetClipPlane(Index, pPlane); }
#endif

// vtable slot 57
#ifndef RF_GM_CUSTOM_SetRenderState
HRESULT STDMETHODCALLTYPE SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) noexcept override { return real_->SetRenderState(State, Value); }
#endif

// vtable slot 58
#ifndef RF_GM_CUSTOM_GetRenderState
HRESULT STDMETHODCALLTYPE GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) noexcept override { return real_->GetRenderState(State, pValue); }
#endif

// vtable slot 59
#ifndef RF_GM_CUSTOM_CreateStateBlock
HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB) noexcept override { return real_->CreateStateBlock(Type, ppSB); }
#endif

// vtable slot 60
#ifndef RF_GM_CUSTOM_BeginStateBlock
HRESULT STDMETHODCALLTYPE BeginStateBlock() noexcept override { return real_->BeginStateBlock(); }
#endif

// vtable slot 61
#ifndef RF_GM_CUSTOM_EndStateBlock
HRESULT STDMETHODCALLTYPE EndStateBlock(IDirect3DStateBlock9** ppSB) noexcept override { return real_->EndStateBlock(ppSB); }
#endif

// vtable slot 62
#ifndef RF_GM_CUSTOM_SetClipStatus
HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9 *clip_status) noexcept override { return real_->SetClipStatus(clip_status); }
#endif

// vtable slot 63
#ifndef RF_GM_CUSTOM_GetClipStatus
HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9* pClipStatus) noexcept override { return real_->GetClipStatus(pClipStatus); }
#endif

// vtable slot 64
#ifndef RF_GM_CUSTOM_GetTexture
HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture) noexcept override { return real_->GetTexture(Stage, ppTexture); }
#endif

// vtable slot 65
#ifndef RF_GM_CUSTOM_SetTexture
HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture) noexcept override { return real_->SetTexture(Stage, pTexture); }
#endif

// vtable slot 66
#ifndef RF_GM_CUSTOM_GetTextureStageState
HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue) noexcept override { return real_->GetTextureStageState(Stage, Type, pValue); }
#endif

// vtable slot 67
#ifndef RF_GM_CUSTOM_SetTextureStageState
HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value) noexcept override { return real_->SetTextureStageState(Stage, Type, Value); }
#endif

// vtable slot 68
#ifndef RF_GM_CUSTOM_GetSamplerState
HRESULT STDMETHODCALLTYPE GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) noexcept override { return real_->GetSamplerState(Sampler, Type, pValue); }
#endif

// vtable slot 69
#ifndef RF_GM_CUSTOM_SetSamplerState
HRESULT STDMETHODCALLTYPE SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) noexcept override { return real_->SetSamplerState(Sampler, Type, Value); }
#endif

// vtable slot 70
#ifndef RF_GM_CUSTOM_ValidateDevice
HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) noexcept override { return real_->ValidateDevice(pNumPasses); }
#endif

// vtable slot 71
#ifndef RF_GM_CUSTOM_SetPaletteEntries
HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT palette_idx, const PALETTEENTRY *entries) noexcept override { return real_->SetPaletteEntries(palette_idx, entries); }
#endif

// vtable slot 72
#ifndef RF_GM_CUSTOM_GetPaletteEntries
HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries) noexcept override { return real_->GetPaletteEntries(PaletteNumber, pEntries); }
#endif

// vtable slot 73
#ifndef RF_GM_CUSTOM_SetCurrentTexturePalette
HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT PaletteNumber) noexcept override { return real_->SetCurrentTexturePalette(PaletteNumber); }
#endif

// vtable slot 74
#ifndef RF_GM_CUSTOM_GetCurrentTexturePalette
HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT *PaletteNumber) noexcept override { return real_->GetCurrentTexturePalette(PaletteNumber); }
#endif

// vtable slot 75
#ifndef RF_GM_CUSTOM_SetScissorRect
HRESULT STDMETHODCALLTYPE SetScissorRect(const RECT *rect) noexcept override { return real_->SetScissorRect(rect); }
#endif

// vtable slot 76
#ifndef RF_GM_CUSTOM_GetScissorRect
HRESULT STDMETHODCALLTYPE GetScissorRect(RECT* pRect) noexcept override { return real_->GetScissorRect(pRect); }
#endif

// vtable slot 77
#ifndef RF_GM_CUSTOM_SetSoftwareVertexProcessing
HRESULT STDMETHODCALLTYPE SetSoftwareVertexProcessing(WINBOOL bSoftware) noexcept override { return real_->SetSoftwareVertexProcessing(bSoftware); }
#endif

// vtable slot 78
#ifndef RF_GM_CUSTOM_GetSoftwareVertexProcessing
WINBOOL STDMETHODCALLTYPE GetSoftwareVertexProcessing() noexcept override { return real_->GetSoftwareVertexProcessing(); }
#endif

// vtable slot 79
#ifndef RF_GM_CUSTOM_SetNPatchMode
HRESULT STDMETHODCALLTYPE SetNPatchMode(float nSegments) noexcept override { return real_->SetNPatchMode(nSegments); }
#endif

// vtable slot 80
#ifndef RF_GM_CUSTOM_GetNPatchMode
float STDMETHODCALLTYPE GetNPatchMode() noexcept override { return real_->GetNPatchMode(); }
#endif

// vtable slot 81
#ifndef RF_GM_CUSTOM_DrawPrimitive
HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) noexcept override { return real_->DrawPrimitive(PrimitiveType, StartVertex, PrimitiveCount); }
#endif

// vtable slot 82
#ifndef RF_GM_CUSTOM_DrawIndexedPrimitive
HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE arg0, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount) noexcept override { return real_->DrawIndexedPrimitive(arg0, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount); }
#endif

// vtable slot 83
#ifndef RF_GM_CUSTOM_DrawPrimitiveUP
HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE primitive_type, UINT primitive_count, const void *data, UINT stride) noexcept override { return real_->DrawPrimitiveUP(primitive_type, primitive_count, data, stride); }
#endif

// vtable slot 84
#ifndef RF_GM_CUSTOM_DrawIndexedPrimitiveUP
HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE primitive_type, UINT min_vertex_idx, UINT vertex_count, UINT primitive_count, const void *index_data, D3DFORMAT index_format, const void *data, UINT stride) noexcept override { return real_->DrawIndexedPrimitiveUP(primitive_type, min_vertex_idx, vertex_count, primitive_count, index_data, index_format, data, stride); }
#endif

// vtable slot 85
#ifndef RF_GM_CUSTOM_ProcessVertices
HRESULT STDMETHODCALLTYPE ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags) noexcept override { return real_->ProcessVertices(SrcStartIndex, DestIndex, VertexCount, pDestBuffer, pVertexDecl, Flags); }
#endif

// vtable slot 86
#ifndef RF_GM_CUSTOM_CreateVertexDeclaration
HRESULT STDMETHODCALLTYPE CreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **declaration) noexcept override { return real_->CreateVertexDeclaration(elements, declaration); }
#endif

// vtable slot 87
#ifndef RF_GM_CUSTOM_SetVertexDeclaration
HRESULT STDMETHODCALLTYPE SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) noexcept override { return real_->SetVertexDeclaration(pDecl); }
#endif

// vtable slot 88
#ifndef RF_GM_CUSTOM_GetVertexDeclaration
HRESULT STDMETHODCALLTYPE GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) noexcept override { return real_->GetVertexDeclaration(ppDecl); }
#endif

// vtable slot 89
#ifndef RF_GM_CUSTOM_SetFVF
HRESULT STDMETHODCALLTYPE SetFVF(DWORD FVF) noexcept override { return real_->SetFVF(FVF); }
#endif

// vtable slot 90
#ifndef RF_GM_CUSTOM_GetFVF
HRESULT STDMETHODCALLTYPE GetFVF(DWORD* pFVF) noexcept override { return real_->GetFVF(pFVF); }
#endif

// vtable slot 91
#ifndef RF_GM_CUSTOM_CreateVertexShader
HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD *byte_code, IDirect3DVertexShader9 **shader) noexcept override { return real_->CreateVertexShader(byte_code, shader); }
#endif

// vtable slot 92
#ifndef RF_GM_CUSTOM_SetVertexShader
HRESULT STDMETHODCALLTYPE SetVertexShader(IDirect3DVertexShader9* pShader) noexcept override { return real_->SetVertexShader(pShader); }
#endif

// vtable slot 93
#ifndef RF_GM_CUSTOM_GetVertexShader
HRESULT STDMETHODCALLTYPE GetVertexShader(IDirect3DVertexShader9** ppShader) noexcept override { return real_->GetVertexShader(ppShader); }
#endif

// vtable slot 94
#ifndef RF_GM_CUSTOM_SetVertexShaderConstantF
HRESULT STDMETHODCALLTYPE SetVertexShaderConstantF(UINT reg_idx, const float *data, UINT count) noexcept override { return real_->SetVertexShaderConstantF(reg_idx, data, count); }
#endif

// vtable slot 95
#ifndef RF_GM_CUSTOM_GetVertexShaderConstantF
HRESULT STDMETHODCALLTYPE GetVertexShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount) noexcept override { return real_->GetVertexShaderConstantF(StartRegister, pConstantData, Vector4fCount); }
#endif

// vtable slot 96
#ifndef RF_GM_CUSTOM_SetVertexShaderConstantI
HRESULT STDMETHODCALLTYPE SetVertexShaderConstantI(UINT reg_idx, const int *data, UINT count) noexcept override { return real_->SetVertexShaderConstantI(reg_idx, data, count); }
#endif

// vtable slot 97
#ifndef RF_GM_CUSTOM_GetVertexShaderConstantI
HRESULT STDMETHODCALLTYPE GetVertexShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount) noexcept override { return real_->GetVertexShaderConstantI(StartRegister, pConstantData, Vector4iCount); }
#endif

// vtable slot 98
#ifndef RF_GM_CUSTOM_SetVertexShaderConstantB
HRESULT STDMETHODCALLTYPE SetVertexShaderConstantB(UINT reg_idx, const WINBOOL *data, UINT count) noexcept override { return real_->SetVertexShaderConstantB(reg_idx, data, count); }
#endif

// vtable slot 99
#ifndef RF_GM_CUSTOM_GetVertexShaderConstantB
HRESULT STDMETHODCALLTYPE GetVertexShaderConstantB(UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) noexcept override { return real_->GetVertexShaderConstantB(StartRegister, pConstantData, BoolCount); }
#endif

// vtable slot 100
#ifndef RF_GM_CUSTOM_SetStreamSource
HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride) noexcept override { return real_->SetStreamSource(StreamNumber, pStreamData, OffsetInBytes, Stride); }
#endif

// vtable slot 101
#ifndef RF_GM_CUSTOM_GetStreamSource
HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* OffsetInBytes, UINT* pStride) noexcept override { return real_->GetStreamSource(StreamNumber, ppStreamData, OffsetInBytes, pStride); }
#endif

// vtable slot 102
#ifndef RF_GM_CUSTOM_SetStreamSourceFreq
HRESULT STDMETHODCALLTYPE SetStreamSourceFreq(UINT StreamNumber, UINT Divider) noexcept override { return real_->SetStreamSourceFreq(StreamNumber, Divider); }
#endif

// vtable slot 103
#ifndef RF_GM_CUSTOM_GetStreamSourceFreq
HRESULT STDMETHODCALLTYPE GetStreamSourceFreq(UINT StreamNumber, UINT* Divider) noexcept override { return real_->GetStreamSourceFreq(StreamNumber, Divider); }
#endif

// vtable slot 104
#ifndef RF_GM_CUSTOM_SetIndices
HRESULT STDMETHODCALLTYPE SetIndices(IDirect3DIndexBuffer9* pIndexData) noexcept override { return real_->SetIndices(pIndexData); }
#endif

// vtable slot 105
#ifndef RF_GM_CUSTOM_GetIndices
HRESULT STDMETHODCALLTYPE GetIndices(IDirect3DIndexBuffer9** ppIndexData) noexcept override { return real_->GetIndices(ppIndexData); }
#endif

// vtable slot 106
#ifndef RF_GM_CUSTOM_CreatePixelShader
HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD *byte_code, IDirect3DPixelShader9 **shader) noexcept override { return real_->CreatePixelShader(byte_code, shader); }
#endif

// vtable slot 107
#ifndef RF_GM_CUSTOM_SetPixelShader
HRESULT STDMETHODCALLTYPE SetPixelShader(IDirect3DPixelShader9* pShader) noexcept override { return real_->SetPixelShader(pShader); }
#endif

// vtable slot 108
#ifndef RF_GM_CUSTOM_GetPixelShader
HRESULT STDMETHODCALLTYPE GetPixelShader(IDirect3DPixelShader9** ppShader) noexcept override { return real_->GetPixelShader(ppShader); }
#endif

// vtable slot 109
#ifndef RF_GM_CUSTOM_SetPixelShaderConstantF
HRESULT STDMETHODCALLTYPE SetPixelShaderConstantF(UINT reg_idx, const float *data, UINT count) noexcept override { return real_->SetPixelShaderConstantF(reg_idx, data, count); }
#endif

// vtable slot 110
#ifndef RF_GM_CUSTOM_GetPixelShaderConstantF
HRESULT STDMETHODCALLTYPE GetPixelShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount) noexcept override { return real_->GetPixelShaderConstantF(StartRegister, pConstantData, Vector4fCount); }
#endif

// vtable slot 111
#ifndef RF_GM_CUSTOM_SetPixelShaderConstantI
HRESULT STDMETHODCALLTYPE SetPixelShaderConstantI(UINT reg_idx, const int *data, UINT count) noexcept override { return real_->SetPixelShaderConstantI(reg_idx, data, count); }
#endif

// vtable slot 112
#ifndef RF_GM_CUSTOM_GetPixelShaderConstantI
HRESULT STDMETHODCALLTYPE GetPixelShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount) noexcept override { return real_->GetPixelShaderConstantI(StartRegister, pConstantData, Vector4iCount); }
#endif

// vtable slot 113
#ifndef RF_GM_CUSTOM_SetPixelShaderConstantB
HRESULT STDMETHODCALLTYPE SetPixelShaderConstantB(UINT reg_idx, const WINBOOL *data, UINT count) noexcept override { return real_->SetPixelShaderConstantB(reg_idx, data, count); }
#endif

// vtable slot 114
#ifndef RF_GM_CUSTOM_GetPixelShaderConstantB
HRESULT STDMETHODCALLTYPE GetPixelShaderConstantB(UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) noexcept override { return real_->GetPixelShaderConstantB(StartRegister, pConstantData, BoolCount); }
#endif

// vtable slot 115
#ifndef RF_GM_CUSTOM_DrawRectPatch
HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT handle, const float *segment_count, const D3DRECTPATCH_INFO *patch_info) noexcept override { return real_->DrawRectPatch(handle, segment_count, patch_info); }
#endif

// vtable slot 116
#ifndef RF_GM_CUSTOM_DrawTriPatch
HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT handle, const float *segment_count, const D3DTRIPATCH_INFO *patch_info) noexcept override { return real_->DrawTriPatch(handle, segment_count, patch_info); }
#endif

// vtable slot 117
#ifndef RF_GM_CUSTOM_DeletePatch
HRESULT STDMETHODCALLTYPE DeletePatch(UINT Handle) noexcept override { return real_->DeletePatch(Handle); }
#endif

// vtable slot 118
#ifndef RF_GM_CUSTOM_CreateQuery
HRESULT STDMETHODCALLTYPE CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery) noexcept override { return real_->CreateQuery(Type, ppQuery); }
#endif
