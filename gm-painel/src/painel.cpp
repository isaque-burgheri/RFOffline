#define WIN32_LEAN_AND_MEAN
#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cwctype>
#include <unordered_map>
#include <wincodec.h>
#include "imgui.h"
#include "backends/imgui_impl_win32.h"
#include "backends/imgui_impl_dx9.h"
#include "../catalogo/catalogo_itens.h"
#include "../catalogo/itens_inativos.h"
#include "../catalogo/recomendacoes_accretia.h"
#include "../catalogo/equipamentos_accretia.h"
#include "../catalogo/bellato_cora.h"
#include "../catalogo/monstros_gm.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
static HMODULE systemD3D;
static HWND gameWindow;
static WNDPROC gameProc;
static bool ready, opened, initializationFailed;
static IDirect3DDevice9* gameDevice;
static std::string pending, statusText = "Pronto. Use com o personagem no mapa e o chat fechado.";
static ULONGLONG due;
static int sendStage;
static bool enterDown, escapeDown;
static char searchItems[128] = {}, searchCommands[128] = {}, custom[192] = {};
static int quantity = 1, selectedItem = -1, raceFilter, level = 65, money = 100000000;
static std::string confirmation;
using CreateDeviceFn = HRESULT (WINAPI*)(IDirect3D9*,UINT,D3DDEVTYPE,HWND,DWORD,D3DPRESENT_PARAMETERS*,IDirect3DDevice9**);
using PresentFn = HRESULT (WINAPI*)(IDirect3DDevice9*,const RECT*,const RECT*,HWND,const RGNDATA*);
using ResetFn = HRESULT (WINAPI*)(IDirect3DDevice9*,D3DPRESENT_PARAMETERS*);
using ChainPresentFn = HRESULT (WINAPI*)(IDirect3DSwapChain9*,const RECT*,const RECT*,HWND,const RGNDATA*,DWORD);
using EndSceneFn = HRESULT (WINAPI*)(IDirect3DDevice9*);
static CreateDeviceFn realCreateDevice;

static void Log(const char* s) {
    FILE* f = fopen("gm-painel.log", "ab");
    if (f) { SYSTEMTIME t; GetLocalTime(&t); fprintf(f,"%02u:%02u:%02u %s\r\n",t.wHour,t.wMinute,t.wSecond,s); fclose(f); }
}
#include "icones.inl"
static bool Patch(void** table, size_t slot, void* replacement, void** original) {
    if (table[slot] == replacement) return true;
    DWORD old;
    if (!VirtualProtect(table + slot, sizeof(void*), PAGE_READWRITE, &old)) return false;
    *original = table[slot];
    InterlockedExchangePointer(table + slot, replacement);
    DWORD unused; VirtualProtect(table + slot, sizeof(void*), old, &unused);
    return true;
}

// Shared DirectInput vtables: keep the game's real input path, but suppress it
// while our panel consumes the mouse/keyboard. No game offsets are patched.
using StateFn = HRESULT (WINAPI*)(IDirectInputDevice8W*,DWORD,void*);
using DataFn = HRESULT (WINAPI*)(IDirectInputDevice8W*,DWORD,DIDEVICEOBJECTDATA*,DWORD*,DWORD);
struct InputHooks { void** table; StateFn state; DataFn data; };
static InputHooks inputHooks[8] = {};
static int inputHookCount;
static bool BlockGameInput(IDirectInputDevice8W* device) {
    if(!opened) return false;
    if(pending.empty()) return true;
    // Keep the panel visible while the macro uses the game's keyboard path.
    // Mouse input remains blocked throughout the send.
    DIDEVCAPS info={}; info.dwSize=sizeof(info);
    return FAILED(device->GetCapabilities(&info)) || GET_DIDEVICE_TYPE(info.dwDevType)!=DI8DEVTYPE_KEYBOARD;
}
static HRESULT WINAPI InputState(IDirectInputDevice8W* d, DWORD size, void* out) {
    void** v = *reinterpret_cast<void***>(d);
    for (int i=0;i<inputHookCount;i++) if(inputHooks[i].table==v) {
        HRESULT hr=inputHooks[i].state(d,size,out);
        if (BlockGameInput(d) && SUCCEEDED(hr) && out) memset(out,0,size);
        return hr;
    }
    return DIERR_GENERIC;
}
static HRESULT WINAPI InputData(IDirectInputDevice8W* d,DWORD size,DIDEVICEOBJECTDATA* out,DWORD* count,DWORD flags) {
    void** v=*reinterpret_cast<void***>(d);
    for(int i=0;i<inputHookCount;i++) if(inputHooks[i].table==v) {
        HRESULT hr=inputHooks[i].data(d,size,out,count,flags);
        if(BlockGameInput(d) && SUCCEEDED(hr) && count) *count=0;
        return hr;
    }
    return DIERR_GENERIC;
}
static void HookInput() {
    HMODULE lib=LoadLibraryW(L"dinput8.dll");
    if(!lib) return;
    using Factory=HRESULT (WINAPI*)(HINSTANCE,DWORD,REFIID,void**,IUnknown*);
    auto create=reinterpret_cast<Factory>(GetProcAddress(lib,"DirectInput8Create"));
    if(!create) return;
    const GUID* guids[]={&GUID_SysKeyboard,&GUID_SysMouse};
    const IID* interfaces[]={&IID_IDirectInput8W,&IID_IDirectInput8A};
    for(auto iid:interfaces) {
      // A/W interfaces have identical ABI for CreateDevice, GetDeviceState,
      // GetDeviceData and Release. Patch both: RF is an ANSI-era application.
      IDirectInput8W* di=nullptr;
      if(FAILED(create(GetModuleHandleW(nullptr),DIRECTINPUT_VERSION,*iid,reinterpret_cast<void**>(&di),nullptr))) continue;
      for(auto guid:guids) {
        IDirectInputDevice8W* d=nullptr;
        if(FAILED(di->CreateDevice(*guid,&d,nullptr))) continue;
        void** table=*reinterpret_cast<void***>(d);
        bool seen=false;
        for(int i=0;i<inputHookCount;i++) if(inputHooks[i].table==table) seen=true;
        if(!seen && inputHookCount<8) {
            auto& h=inputHooks[inputHookCount++]; h.table=table;
            Patch(table,9,reinterpret_cast<void*>(InputState),reinterpret_cast<void**>(&h.state));
            Patch(table,10,reinterpret_cast<void*>(InputData),reinterpret_cast<void**>(&h.data));
        }
        d->Release();
      }
      di->Release();
    }
    Log("DirectInput protegido durante o painel.");
}
static void Key(WORD key,bool down) {
    INPUT input={}; input.type=INPUT_KEYBOARD; input.ki.wVk=key;
    input.ki.wScan=static_cast<WORD>(MapVirtualKeyW(key,MAPVK_VK_TO_VSC));
    input.ki.dwFlags=down?0:KEYEVENTF_KEYUP;
    SendInput(1,&input,sizeof(input));
}
static bool ValidCommand(const std::string& cmd) {
    if(cmd.empty() || cmd.size()>180 || cmd[0]!='%') return false;
    for(unsigned char c:cmd) if(c<32 || c>126) return false;
    return true;
}
static void Queue(const std::string& cmd) {
    if(!ValidCommand(cmd)) { statusText="Comando inválido: use % e uma única linha."; return; }
    if(!pending.empty()) return;
    pending=cmd; sendStage=0; due=GetTickCount64()+350;
    statusText="Preparando envio...";
}
static void CancelSend() {
    if(enterDown) { Key(VK_RETURN,false); enterDown=false; }
    if(escapeDown) { Key(VK_ESCAPE,false); escapeDown=false; }
    pending.clear(); sendStage=0;
    statusText="Envio cancelado: o RF perdeu o foco. Tente novamente no jogo.";
    Log("Envio cancelado por perda de foco.");
}
static void SendPending() {
    if(pending.empty()) return;
    if(GetForegroundWindow()!=gameWindow) { CancelSend(); return; }
    if(GetTickCount64()<due) return;
    switch(sendStage++) {
        case 0: Key(VK_RETURN,true); enterDown=true; due=GetTickCount64()+75; break;
        case 1: Key(VK_RETURN,false); enterDown=false; due=GetTickCount64()+150; break;
        case 2:
            // RF's edit widgets receive the normal WM_CHAR path; all text is
            // validated ASCII, without newlines or control-key sequences.
            for(unsigned char c:pending) PostMessageA(gameWindow,WM_CHAR,c,1);
            due=GetTickCount64()+150; break;
        case 3: Key(VK_RETURN,true); enterDown=true; due=GetTickCount64()+75; break;
        case 4:
            Key(VK_RETURN,false); enterDown=false;
            due=GetTickCount64()+150; break;
        case 5:
            Key(VK_ESCAPE,true); escapeDown=true; due=GetTickCount64()+75; break;
        default:
            Key(VK_ESCAPE,false); escapeDown=false;
            statusText="Enviado: "+pending+" — confira a resposta no chat.";
            Log(("Comando enviado ao chat: "+pending).c_str());
            pending.clear(); break;
    }
}
static LRESULT CALLBACK WindowProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    if(ready) {
        if(pending.empty()) ImGui_ImplWin32_WndProcHandler(w,msg,wp,lp);
        if(msg==WM_KEYDOWN && wp==VK_DELETE && !(lp & (1L<<30)) && pending.empty()) {
            opened=!opened;
            if(!opened) confirmation.clear();
            Log(opened?"Painel aberto.":"Painel fechado.");
            return 0;
        }
        if(msg==WM_ACTIVATEAPP && !wp) { opened=false; confirmation.clear(); if(!pending.empty()) CancelSend(); }
        if(!pending.empty() && (msg==WM_CHAR ||
           ((msg==WM_KEYDOWN || msg==WM_KEYUP) && (wp==VK_RETURN || wp==VK_ESCAPE))))
            return CallWindowProcW(gameProc,w,msg,wp,lp);
        if(opened) {
            switch(msg) {
                case WM_KEYDOWN: case WM_KEYUP: case WM_SYSKEYDOWN: case WM_SYSKEYUP:
                    if(wp==VK_F4 && (lp & (1L<<29))) break;
                    return 0;
                case WM_CHAR: case WM_MOUSEMOVE: case WM_MOUSEWHEEL: case WM_MOUSEHWHEEL:
                case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
                case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MBUTTONDOWN: case WM_MBUTTONUP:
                case WM_XBUTTONDOWN: case WM_XBUTTONUP: return 0;
            }
        }
        if((msg==WM_KEYDOWN || msg==WM_KEYUP) && wp==VK_DELETE) return 0;
    }
    return CallWindowProcW(gameProc,w,msg,wp,lp);
}
static bool Contains(const char* text,const char* query) {
    if(!*query) return true;
    std::string a=text,b=query;
    auto lower=[](unsigned char c){return c<128?static_cast<char>(tolower(c)):static_cast<char>(c);};
    std::transform(a.begin(),a.end(),a.begin(),lower); std::transform(b.begin(),b.end(),b.begin(),lower);
    return a.find(b)!=std::string::npos;
}
static void Action(const char* label,const char* cmd,const char* tip=nullptr,bool confirm=false) {
    if(ImGui::Button(label,ImVec2(-1,38))) { if(confirm) confirmation=cmd; else Queue(cmd); }
    if(tip && ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s",cmd,tip);
}
static bool InactiveItem(const char* code) {
    for(size_t i=0;i<rf_gm::kInactiveItemCount;i++) if(strcmp(code,rf_gm::kInactiveItemCodes[i])==0) return true;
    return false;
}
static void Shortcuts() {
    ImGui::TextWrapped("Use com o chat fechado. Os botões de modos alternam ligado/desligado; confira o retorno no chat.");
    ImGui::Separator();
    if(ImGui::BeginTable("quick",2,ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableNextColumn(); Action("Curar HP / FP / SP","%heal");
        Action("Alternar imortalidade","%neverdie","Dano fatal deixa 1 HP. Reinicia ao sair.");
        Action("Alternar golpe mortal","%matchless","Monstros, corpo a corpo. Reinicia ao sair.");
        Action("Alternar upgrade garantido","%godhand");
        ImGui::TableNextColumn(); Action("Ajuda do servidor","%help");
        Action("Alternar sorte de drop","%beggar");
        Action("Maximizar perícias / forças","%allskills","Forças aparecem após relogar.",true);
        Action("Concluir missão atual","%pass quest","Conclui a primeira missão pendente.",true);
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Personagem");
    ImGui::SetNextItemWidth(130); ImGui::InputInt("Nível",&level);
    level=std::clamp(level,1,65);
    if(ImGui::Button("Aplicar nível (zera a EXP atual)")) confirmation="%lv "+std::to_string(level);
    ImGui::SetNextItemWidth(190); ImGui::InputInt("Dalant",&money,100000,10000000);
    money=std::clamp(money,0,2000000000);
    if(ImGui::Button("Definir saldo de dalant")) confirmation="%money "+std::to_string(money);
    ImGui::SeparatorText("Teleportar para o QG");
    if(ImGui::Button("Bellato")) confirmation="%hq 0";
    ImGui::SameLine(); if(ImGui::Button("Cora")) confirmation="%hq 1";
    ImGui::SameLine(); if(ImGui::Button("Accretia")) confirmation="%hq 2";
}
static void LegacyItems() {
    ImGui::SetNextItemWidth(-1); ImGui::InputTextWithHint("##itemsearch","Buscar nome, código, classe ou conjunto...",searchItems,sizeof(searchItems));
    const char* races[]={"Todas as raças","Accretia","Bellato","Cora","Sem raça"};
    ImGui::SetNextItemWidth(180); ImGui::Combo("Raça",&raceFilter,races,5);
    ImGui::SameLine(); ImGui::SetNextItemWidth(120); ImGui::InputInt("Quantidade",&quantity);
    quantity=std::clamp(quantity,1,99);
    ImGui::TextDisabled("%d códigos encontrados na base local; 9 estão marcados como desativados.",static_cast<int>(rf_gm::kItemCount));
    float tableHeight=std::max(140.0f,ImGui::GetContentRegionAvail().y-145);
    if(ImGui::BeginTable("items",3,ImGuiTableFlags_ScrollY|ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH,ImVec2(0,tableHeight))) {
        ImGui::TableSetupColumn("Item",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Código",ImGuiTableColumnFlags_WidthFixed,105);
        ImGui::TableSetupColumn("Raça / classe",ImGuiTableColumnFlags_WidthFixed,160);
        ImGui::TableSetupScrollFreeze(0,1); ImGui::TableHeadersRow();
        for(size_t i=0;i<rf_gm::kItemCount;i++) {
            const auto& item=rf_gm::kItems[i];
            if(raceFilter && strcmp(item.race,raceFilter==4?"":races[raceFilter])!=0) continue;
            std::string hay=std::string(item.name)+" "+item.code+" "+item.category+" "+item.characterClass+" "+item.itemSet;
            if(!Contains(hay.c_str(),searchItems)) continue;
            ImGui::PushID(static_cast<int>(i)); ImGui::TableNextRow(); ImGui::TableNextColumn();
            if(ImGui::Selectable(item.name,selectedItem==static_cast<int>(i),ImGuiSelectableFlags_SpanAllColumns)) selectedItem=static_cast<int>(i);
            if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s",item.description,item.category);
            ImGui::TableNextColumn(); ImGui::TextUnformatted(item.code);
            ImGui::TableNextColumn(); ImGui::Text("%s %s",item.race,item.characterClass); ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if(selectedItem>=0) {
        const auto& item=rf_gm::kItems[selectedItem];
        ImGui::TextWrapped("Selecionado: %s (%s) — %s",item.name,item.code,item.description);
        if(InactiveItem(item.code)) ImGui::TextWrapped("AVISO: item desativado nos dados originais. O servidor pode recusar a criação.");
        if(ImGui::Button("Criar item na mochila",ImVec2(-1,36))) Queue("%* "+std::string(item.code)+" "+std::to_string(quantity));
    } else ImGui::TextWrapped("Selecione um item da lista. Armas e armaduras criadas podem precisar de reparo.");
}
#include "catalogo_ui.inl"
#include "monstros_ui.inl"
static void Commands() {
    ImGui::SetNextItemWidth(-1); ImGui::InputTextWithHint("##cmdsearch","Buscar comando...",searchCommands,sizeof(searchCommands));
    ImGui::TextWrapped("Lista Old School Ops do seu HTML. Comandos com argumentos abrem o campo para completar antes de enviar.");
    ImGui::BeginChild("cmdlist",ImVec2(0,-105));
    for(size_t i=0;i<rf_gm::kCommandCount;i++) {
        const auto& c=rf_gm::kCommands[i];
        if(!c.oldSchoolOps || !Contains((std::string(c.name)+" "+c.code).c_str(),searchCommands)) continue;
        ImGui::PushID(static_cast<int>(i));
        if(ImGui::Button(c.code,ImVec2(160,29))) snprintf(custom,sizeof(custom),"%s%s",c.code,c.requiresArguments?" ":"");
        ImGui::SameLine(); ImGui::TextUnformatted(c.name);
        if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s",c.description,c.warning);
        ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::SetNextItemWidth(-1); ImGui::InputTextWithHint("##custom","%comando argumentos",custom,sizeof(custom));
    if(ImGui::Button("Executar comando acima",ImVec2(-1,35))) confirmation=custom;
}
static void Draw() {
    if(!opened) {
        confirmation.clear();
        ImGui::SetNextWindowPos(ImVec2(18,85),ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(.85f);
        ImGui::Begin("##gmBadge",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoFocusOnAppearing|ImGuiWindowFlags_NoInputs);
        ImGui::TextUnformatted("GM  [Delete]");
        ImGui::End(); return;
    }
    ImVec2 screen=ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowSize(ImVec2(std::min(1100.0f,screen.x-32),std::min(820.0f,screen.y-48)),ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(screen.x*.5f,screen.y*.5f),ImGuiCond_FirstUseEver,ImVec2(.5f,.5f));
    ImGui::SetNextWindowSizeConstraints(ImVec2(std::min(700.0f,screen.x-24),std::min(520.0f,screen.y-48)),ImVec2(screen.x-24,screen.y-48));
    const bool sending=!pending.empty();
    if(ImGui::Begin("RF OFFLINE  /  ARSENAL GM###RFOfflinePanel",&opened,ImGuiWindowFlags_NoCollapse | (sending?ImGuiWindowFlags_NoInputs:0))) {
        ImGui::BeginDisabled(sending);
        ImGui::TextColored(ImVec4(.86f,.75f,.47f,1),"CENTRAL DO GAME MASTER");
        ImGui::SameLine(); ImGui::TextDisabled("   Delete abre / fecha  |  Conta GM necessária");
        ImGui::Separator();
        ImGui::BeginChild("tabsbody",ImVec2(0,-55));
        if(ImGui::BeginTabBar("tabs")) {
            if(ImGui::BeginTabItem("Atalhos")) { Shortcuts(); ImGui::EndTabItem(); }
            if(ImGui::BeginTabItem("Itens")) { Items(); ImGui::EndTabItem(); }
            if(ImGui::BeginTabItem("Upgrades")) { Upgrades(); ImGui::EndTabItem(); }
            if(ImGui::BeginTabItem("Builds")) { Recommendations(); ImGui::EndTabItem(); }
            if(ImGui::BeginTabItem("Monstros")) { Monsters(); ImGui::EndTabItem(); }
            if(ImGui::BeginTabItem("Comandos")) { Commands(); ImGui::EndTabItem(); }
            ImGui::EndTabBar();
        }
        ImGui::EndChild(); ImGui::Separator(); ImGui::TextWrapped("%s",statusText.c_str());
        if(!confirmation.empty()) { ImGui::OpenPopup("Confirmar comando"); }
        if(ImGui::BeginPopupModal("Confirmar comando",nullptr,ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Executar: %s",confirmation.c_str());
            if(confirmation.rfind("%moncall ",0)==0)
                ImGui::TextUnformatted("Invoca inimigos ao redor do personagem. Confira a área e a quantidade.");
            else ImGui::TextUnformatted("Pode alterar o personagem, saldo, missão ou localização.");
            if(ImGui::Button("Executar",ImVec2(150,32))) { auto cmd=confirmation; confirmation.clear(); ImGui::CloseCurrentPopup(); Queue(cmd); }
            ImGui::SameLine(); if(ImGui::Button("Cancelar",ImVec2(150,32))) { confirmation.clear(); ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }
        ImGui::EndDisabled();
    }
    ImGui::End();
}
static void Initialize(IDirect3DDevice9* device) {
    D3DDEVICE_CREATION_PARAMETERS cp={};
    HRESULT creationResult=device->GetCreationParameters(&cp);
    if(FAILED(creationResult)) { Log("ERRO GetCreationParameters."); initializationFailed=true; return; }
    gameWindow=cp.hFocusWindow; gameDevice=device;
    IMGUI_CHECKVERSION(); ImGui::CreateContext();
    auto& io=ImGui::GetIO(); io.IniFilename="gm-painel.ini";
    io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigWindowsMoveFromTitleBarOnly=true;
    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf",18.0f);
    ImGui::StyleColorsDark(); auto& style=ImGui::GetStyle();
    style.WindowRounding=10; style.FrameRounding=5; style.GrabRounding=4;
    style.ScrollbarSize=16; style.TabRounding=5; style.WindowBorderSize=1;
    style.WindowPadding=ImVec2(18,16); style.FramePadding=ImVec2(10,6);
    style.ItemSpacing=ImVec2(10,9); style.CellPadding=ImVec2(8,6);
    style.Colors[ImGuiCol_WindowBg]=ImVec4(.045f,.06f,.08f,.99f);
    style.Colors[ImGuiCol_ChildBg]=ImVec4(.055f,.075f,.10f,1);
    style.Colors[ImGuiCol_TitleBgActive]=ImVec4(.09f,.135f,.18f,1);
    style.Colors[ImGuiCol_Border]=ImVec4(.27f,.32f,.37f,.85f);
    style.Colors[ImGuiCol_FrameBg]=ImVec4(.10f,.14f,.185f,1);
    style.Colors[ImGuiCol_Button]=ImVec4(.13f,.23f,.29f,1);
    style.Colors[ImGuiCol_ButtonHovered]=ImVec4(.22f,.36f,.42f,1);
    style.Colors[ImGuiCol_ButtonActive]=ImVec4(.29f,.43f,.47f,1);
    style.Colors[ImGuiCol_Header]=ImVec4(.15f,.25f,.30f,1);
    style.Colors[ImGuiCol_HeaderHovered]=ImVec4(.22f,.34f,.40f,1);
    style.Colors[ImGuiCol_TabSelected]=ImVec4(.25f,.29f,.28f,1);
    style.Colors[ImGuiCol_TabSelectedOverline]=ImVec4(.85f,.71f,.42f,1);
    style.Colors[ImGuiCol_Text]=ImVec4(.91f,.93f,.95f,1);
    style.Colors[ImGuiCol_TextDisabled]=ImVec4(.61f,.67f,.72f,1);
    ImGui_ImplWin32_Init(gameWindow); ImGui_ImplDX9_Init(device);
    SetLastError(0);
    gameProc=reinterpret_cast<WNDPROC>(SetWindowLongPtrW(gameWindow,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(WindowProc)));
    if(!gameProc) {
        Log("ERRO instalando entrada do painel; painel desativado.");
        ImGui_ImplDX9_Shutdown(); ImGui_ImplWin32_Shutdown(); ImGui::DestroyContext();
        initializationFailed=true; return;
    }
    HookInput(); ready=true;
    Log("Painel inicializado no DirectX 9. Delete abre/fecha.");
}
static void RenderPanel(IDirect3DDevice9* device,bool inScene=false) {
    if(!ready && !initializationFailed) Initialize(device);
    if(ready && device==gameDevice && device->TestCooperativeLevel()==D3D_OK) {
        bool foreground=GetForegroundWindow()==gameWindow;
        if(!foreground) { opened=false; confirmation.clear(); }
        SendPending();
        BeginIconFrame();
        ImGui_ImplDX9_NewFrame(); ImGui_ImplWin32_NewFrame();
        ImGui::GetIO().MouseDrawCursor=opened;
        ImGui::NewFrame(); Draw(); ImGui::EndFrame();
        if(inScene || SUCCEEDED(device->BeginScene())) {
            ImGui::Render(); ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
            if(!inScene) device->EndScene();
        }
    }
}
#include "device_proxy.inl"
static HRESULT WINAPI CreateDevice(IDirect3D9* self,UINT adapter,D3DDEVTYPE type,HWND window,DWORD flags,D3DPRESENT_PARAMETERS* pp,IDirect3DDevice9** out) {
    HRESULT hr=realCreateDevice(self,adapter,type,window,flags,pp,out);
    if(SUCCEEDED(hr) && out && *out) {
        *out=new PanelDevice(*out);
        char line[160]; snprintf(line,sizeof(line),"Dispositivo %ux%u %s criado.",pp->BackBufferWidth,pp->BackBufferHeight,pp->Windowed?"janela":"TELA CHEIA"); Log(line);
    }
    return hr;
}
static HMODULE SystemLibrary() {
    if(!systemD3D) {
        wchar_t path[MAX_PATH]; GetSystemDirectoryW(path,MAX_PATH); wcscat_s(path,L"\\d3d9.dll");
        systemD3D=LoadLibraryW(path);
        Log(systemD3D?"Proxy carregou DirectX do Windows.":"ERRO carregando DirectX do Windows.");
    }
    return systemD3D;
}
extern "C" IDirect3D9* WINAPI PanelDirect3DCreate9(UINT version) {
    using Factory=IDirect3D9* (WINAPI*)(UINT);
    auto factory=reinterpret_cast<Factory>(GetProcAddress(SystemLibrary(),"Direct3DCreate9"));
    if(!factory) return nullptr;
    IDirect3D9* obj=factory(version);
    if(obj) Patch(*reinterpret_cast<void***>(obj),16,reinterpret_cast<void*>(CreateDevice),reinterpret_cast<void**>(&realCreateDevice));
    return obj;
}
// Forward the remaining public exports too: helper DLLs may import PERF APIs.
extern "C" HRESULT WINAPI PanelDirect3DCreate9Ex(UINT v,IDirect3D9Ex** out) { using F=HRESULT(WINAPI*)(UINT,IDirect3D9Ex**); auto f=(F)GetProcAddress(SystemLibrary(),"Direct3DCreate9Ex"); return f?f(v,out):E_NOTIMPL; }
extern "C" void* WINAPI PanelShaderValidator() { using F=void*(WINAPI*)(); auto f=(F)GetProcAddress(SystemLibrary(),"Direct3DShaderValidatorCreate9"); return f?f():nullptr; }
extern "C" void WINAPI PanelDebugMute() { using F=void(WINAPI*)(); auto f=(F)GetProcAddress(SystemLibrary(),"DebugSetMute"); if(f) f(); }
extern "C" int WINAPI PanelBeginEvent(D3DCOLOR c,LPCWSTR n) { using F=int(WINAPI*)(D3DCOLOR,LPCWSTR); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_BeginEvent"); return f?f(c,n):0; }
extern "C" int WINAPI PanelEndEvent() { using F=int(WINAPI*)(); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_EndEvent"); return f?f():0; }
extern "C" DWORD WINAPI PanelGetStatus() { using F=DWORD(WINAPI*)(); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_GetStatus"); return f?f():0; }
extern "C" BOOL WINAPI PanelQueryRepeatFrame() { using F=BOOL(WINAPI*)(); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_QueryRepeatFrame"); return f?f():FALSE; }
extern "C" void WINAPI PanelSetOptions(DWORD o) { using F=void(WINAPI*)(DWORD); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_SetOptions"); if(f) f(o); }
extern "C" void WINAPI PanelSetMarker(D3DCOLOR c,LPCWSTR n) { using F=void(WINAPI*)(D3DCOLOR,LPCWSTR); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_SetMarker"); if(f) f(c,n); }
extern "C" void WINAPI PanelSetRegion(D3DCOLOR c,LPCWSTR n) { using F=void(WINAPI*)(D3DCOLOR,LPCWSTR); auto f=(F)GetProcAddress(SystemLibrary(),"D3DPERF_SetRegion"); if(f) f(c,n); }
BOOL WINAPI DllMain(HINSTANCE,DWORD,LPVOID) { return TRUE; }
