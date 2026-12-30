// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: driver_cache_on_the_side
//
// VODKA has NVIDIA's shader cache opened once before the first picture, and the game waits 0.8 seconds for it. Here
// that is done on the side, while the world is loading (the early part switches VODKA's own off).

// Has the driver make a tiny shader it cannot know yet, for which it opens its cache.
DWORD WINAPI open_cache(void*)
{
    const ULONGLONG t = GetTickCount64();
    const HMODULE dx = LoadLibraryW(L"d3d12.dll"), gi = LoadLibraryW(L"dxgi.dll"), co = LoadLibraryW(L"d3dcompiler_47.dll");
    if (!dx || !gi || !co) return 0;
    const auto make = reinterpret_cast<PFN_D3D12_CREATE_DEVICE>(GetProcAddress(dx, "D3D12CreateDevice"));
    const auto factory = reinterpret_cast<HRESULT(WINAPI*)(REFIID, void**)>(GetProcAddress(gi, "CreateDXGIFactory1"));
    const auto compile = reinterpret_cast<pD3DCompile>(GetProcAddress(co, "D3DCompile"));
    IDXGIFactory1* f = nullptr; IDXGIAdapter1* a = nullptr; ID3D12Device* d = nullptr; ID3DBlob* code = nullptr; ID3DBlob* why = nullptr; ID3D12RootSignature* r = nullptr; ID3D12PipelineState* p = nullptr;
    bool done = false;
    if (make && factory && compile && SUCCEEDED(factory(IID_PPV_ARGS(&f)))) {
        for (UINT i = 0; f->EnumAdapters1(i, &a) == S_OK; ++i) {
            DXGI_ADAPTER_DESC1 x{};
            if (SUCCEEDED(a->GetDesc1(&x)) && x.VendorId == 0x10DE) break;
            a->Release(); a = nullptr;
        }
        char text[240];
        std::snprintf(text, sizeof text, "RWByteAddressBuffer u : register(u0); [RootSignature(\"UAV(u0)\")] [numthreads(1,1,1)] void main() { u.Store(0, %uu); }", static_cast<unsigned>(t ^ GetCurrentProcessId() << 8));
        if (a && SUCCEEDED(make(a, D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&d))) // the one the game has already
            && SUCCEEDED(compile(text, std::strlen(text), nullptr, nullptr, nullptr, "main", "cs_5_0", 0, 0, &code, &why))
            && SUCCEEDED(d->CreateRootSignature(0, code->GetBufferPointer(), code->GetBufferSize(), IID_PPV_ARGS(&r)))) {
            D3D12_COMPUTE_PIPELINE_STATE_DESC q{};
            q.pRootSignature = r; q.CS = {code->GetBufferPointer(), code->GetBufferSize()};
            done = SUCCEEDED(d->CreateComputePipelineState(&q, IID_PPV_ARGS(&p)));
        }
    }
    for (IUnknown* u : {static_cast<IUnknown*>(p), static_cast<IUnknown*>(r), static_cast<IUnknown*>(why), static_cast<IUnknown*>(code), static_cast<IUnknown*>(d), static_cast<IUnknown*>(a), static_cast<IUnknown*>(f)}) if (u) u->Release();
    char s[96]; std::snprintf(s, sizeof s, done ? "NVIDIA's shader cache opened on the side, %llu ms" : "NVIDIA's shader cache is left to the driver (%llu ms)", static_cast<unsigned long long>(GetTickCount64() - t)); say(s);
    return 0;
}
