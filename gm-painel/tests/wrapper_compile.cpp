#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <type_traits>
class ForwardingCheck final : public IDirect3DDevice9 {
public:
    IDirect3DDevice9* real_ = nullptr;
#include "../src/device_forward.inl"
};
static_assert(!std::is_abstract_v<ForwardingCheck>, "Missing COM override");
static_assert(sizeof(void*) == 4, "Compile with the 32-bit compiler");
ForwardingCheck compileOnlyInstance;
