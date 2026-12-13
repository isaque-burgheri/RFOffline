// Native Windows PNG decoding: no extra image DLLs, no account database access.
struct IconTexture { IDirect3DTexture9* texture=nullptr; size_t bytes=0; int frame=0; };
static std::unordered_map<std::string,IconTexture> iconTextures;
static std::unordered_map<std::string,std::string> itemIconPaths;
static IWICImagingFactory* iconFactory;
static bool iconComInitialized=false, iconMapLoaded=false;
static size_t iconTextureBytes=0;
static void ReleaseIconTextures() {
    if(iconTextureBytes) {
        char line[96];snprintf(line,sizeof(line),"Imagens: cache liberado (%u KiB).",static_cast<unsigned>(iconTextureBytes/1024));Log(line);
    }
    for(auto& entry:iconTextures) if(entry.second.texture) entry.second.texture->Release();
    iconTextures.clear(); iconTextureBytes=0;
}
static void ShutdownIcons() {
    ReleaseIconTextures(); itemIconPaths.clear(); iconMapLoaded=false;
    if(iconFactory) {iconFactory->Release();iconFactory=nullptr;}
    if(iconComInitialized) {CoUninitialize();iconComInitialized=false;}
}
static void LoadIconMap() {
    if(iconMapLoaded) return;
    iconMapLoaded=true;
    std::ifstream input("gm-assets/items.tsv",std::ios::binary); std::string line;
    if(!std::getline(input,line) || line.rfind("# RFOffline item icons v1",0)!=0) return;
    while(std::getline(input,line)) {
        if(!line.empty() && line.back()=='\r') line.pop_back();
        size_t separator=line.find('\t');
        if(separator==std::string::npos || separator>32 || line.size()>256) continue;
        std::string code=line.substr(0,separator),path=line.substr(separator+1);
        if(path.rfind("items/",0)!=0 || path.find("..")!=std::string::npos) continue;
        bool safe=true;
        for(unsigned char c:path) if(!isalnum(c)&&c!='/'&&c!='_'&&c!='-'&&c!='.') safe=false;
        if(safe) itemIconPaths.emplace(code,path);
    }
}
static IDirect3DTexture9* GetIconTexture(const std::string& path) {
    if(!gameDevice) return nullptr;
    auto found=iconTextures.find(path);
    if(found!=iconTextures.end()) {found->second.frame=ImGui::GetFrameCount();return found->second.texture;}
    // Limit successful textures to 64 MiB. Never evict resources referenced by this frame.
    if(iconTextureBytes>=64*1024*1024 || iconTextures.size()>2048) return nullptr;
    IconTexture result;result.frame=ImGui::GetFrameCount();
    if(!iconFactory) {
        HRESULT initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(SUCCEEDED(initialized)) iconComInitialized=true;
        CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&iconFactory));
        if(!iconFactory) {if(iconComInitialized){CoUninitialize();iconComInitialized=false;}return nullptr;}
    }
    std::string full="gm-assets/"+path;
    std::wstring wide(full.begin(),full.end());
    IWICBitmapDecoder* decoder=nullptr; IWICBitmapFrameDecode* frame=nullptr; IWICFormatConverter* converter=nullptr;
    HRESULT hr=iconFactory->CreateDecoderFromFilename(wide.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder);
    if(SUCCEEDED(hr)) hr=decoder->GetFrame(0,&frame);
    UINT width=0,height=0;
    if(SUCCEEDED(hr)) hr=frame->GetSize(&width,&height);
    if(SUCCEEDED(hr) && (width==0 || height==0 || width>512 || height>512)) hr=E_INVALIDARG;
    if(SUCCEEDED(hr)) hr=iconFactory->CreateFormatConverter(&converter);
    if(SUCCEEDED(hr)) hr=converter->Initialize(frame,GUID_WICPixelFormat32bppBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom);
    std::vector<BYTE> pixels;
    if(SUCCEEDED(hr)) {
        pixels.resize(width*height*4);
        hr=converter->CopyPixels(nullptr,width*4,static_cast<UINT>(pixels.size()),pixels.data());
    }
    if(SUCCEEDED(hr)) hr=gameDevice->CreateTexture(width,height,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&result.texture,nullptr);
    if(SUCCEEDED(hr)) {
        D3DLOCKED_RECT locked={};hr=result.texture->LockRect(0,&locked,nullptr,0);
        if(SUCCEEDED(hr)) {
            for(UINT row=0;row<height;row++) memcpy(static_cast<BYTE*>(locked.pBits)+row*locked.Pitch,pixels.data()+row*width*4,width*4);
            result.texture->UnlockRect(0);result.bytes=pixels.size();
            if(!iconTextureBytes) Log("Imagens: textura PNG carregada no DirectX.");
            iconTextureBytes+=result.bytes;
        } else {result.texture->Release();result.texture=nullptr;}
    }
    if(converter) converter->Release();if(frame) frame->Release();if(decoder) decoder->Release();
    iconTextures.emplace(path,result);return result.texture;
}
static void BeginIconFrame() {
    int frame=ready?ImGui::GetFrameCount():0;
    if(iconTextureBytes<24*1024*1024 && iconTextures.size()<1024) return;
    for(auto it=iconTextures.begin();it!=iconTextures.end();) {
        if(it->second.frame<frame-120) {
            if(it->second.texture) it->second.texture->Release();
            iconTextureBytes-=it->second.bytes;it=iconTextures.erase(it);
        } else ++it;
    }
}
static void CategoryIcon(int kind,float size) {
    ImVec2 p=ImGui::GetCursorScreenPos(),center(p.x+size*.5f,p.y+size*.5f);
    auto* draw=ImGui::GetWindowDrawList();
    ImU32 edge=IM_COL32(188,166,111,255),ink=IM_COL32(220,228,235,255);
    draw->AddRectFilled(p,ImVec2(p.x+size,p.y+size),IM_COL32(31,43,55,255),5);
    draw->AddRect(p,ImVec2(p.x+size,p.y+size),IM_COL32(76,91,105,255),5);
    float r=size*.27f;
    if(kind==3) {
        draw->AddRect(ImVec2(center.x-r,center.y-r*.6f),ImVec2(center.x+r,center.y+r),edge,2.0f,2.0f);
        draw->AddLine(ImVec2(center.x-r,center.y),ImVec2(center.x+r,center.y),ink,2);
        draw->AddRectFilled(ImVec2(center.x-2,center.y-2),ImVec2(center.x+2,center.y+3),ink);
    } else if(kind==1) {
        draw->AddQuad(ImVec2(center.x-r,center.y-r),ImVec2(center.x+r,center.y-r),ImVec2(center.x+r*.7f,center.y+r*.4f),ImVec2(center.x,center.y+r),edge,2);
        draw->AddLine(ImVec2(center.x,center.y-r*.5f),ImVec2(center.x,center.y+r*.6f),ink,2);
    } else if(kind==2) {
        draw->AddQuad(ImVec2(center.x,center.y-r),ImVec2(center.x+r,center.y),ImVec2(center.x,center.y+r),ImVec2(center.x-r,center.y),edge,2);
        draw->AddLine(ImVec2(center.x-r,center.y),ImVec2(center.x+r,center.y),ink,1);
    } else if(kind>=4) {
        draw->AddCircle(center,r,edge,kind==5?6:12,2);
        draw->AddCircleFilled(ImVec2(center.x-r*.4f,center.y-r*.15f),size*.035f,ink);
        draw->AddCircleFilled(ImVec2(center.x+r*.4f,center.y-r*.15f),size*.035f,ink);
        draw->AddLine(ImVec2(center.x-r*.4f,center.y+r*.4f),ImVec2(center.x+r*.4f,center.y+r*.4f),ink,2);
    } else {
        draw->AddTriangle(ImVec2(center.x,center.y-r),ImVec2(center.x+r,center.y+r*.5f),ImVec2(center.x-r,center.y+r*.5f),edge,2);
        draw->AddLine(ImVec2(center.x,center.y-r*.5f),ImVec2(center.x,center.y+r),ink,2);
    }
    ImGui::Dummy(ImVec2(size,size));
}
static void ItemIcon(const char* code,float size=32) {
    LoadIconMap();auto image=itemIconPaths.find(code);
    IDirect3DTexture9* texture=image==itemIconPaths.end()?nullptr:GetIconTexture(image->second);
    if(texture) ImGui::Image(ImTextureRef(texture),ImVec2(size,size));
    else {
        int category=2;
        if(strlen(code)>=2) {
            if(code[0]=='b') category=3;
            else if(code[1]=='w') category=0;
            else if(strchr("hulgsk",code[1])) category=1;
        }
        CategoryIcon(category,size);
    }
    if(ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        if(texture) ImGui::Image(ImTextureRef(texture),ImVec2(80,80));
        ImGui::Text("%s",code);if(!texture) ImGui::TextUnformatted("Sem imagem confirmada; símbolo de categoria.");
        ImGui::EndTooltip();
    }
}
static void MonsterIcon(const char* code,bool boss,float size=32) {
    IDirect3DTexture9* texture=GetIconTexture("monsters/"+std::string(code)+".png");
    if(texture) ImGui::Image(ImTextureRef(texture),ImVec2(size,size));
    else CategoryIcon(boss?5:4,size);
    if(ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        if(texture) ImGui::Image(ImTextureRef(texture),ImVec2(192,192));
        else ImGui::TextUnformatted("Símbolo de categoria; miniatura 3D ainda não gerada.");
        ImGui::TextUnformatted(code);ImGui::EndTooltip();
    }
}
