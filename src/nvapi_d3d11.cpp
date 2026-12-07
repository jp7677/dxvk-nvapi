#include "nvapi_private.h"
#include "nvapi_globals.h"
#include "nvapi/nvapi_d3d11_device.h"
#include "util/util_statuscode.h"
#include "util/util_op_code.h"
#include "util/util_string.h"

using namespace dxvk;

NVAPI_FUNCTION NvAPI_D3D11_CreateDevice(IDXGIAdapter* pAdapter, D3D_DRIVER_TYPE DriverType, HMODULE Software, UINT Flags, CONST D3D_FEATURE_LEVEL* pFeatureLevels, UINT FeatureLevels, UINT SDKVersion, ID3D11Device** ppDevice, D3D_FEATURE_LEVEL* pFeatureLevel, ID3D11DeviceContext** ppImmediateContext, NVAPI_DEVICE_FEATURE_LEVEL* pSupportedLevel) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
            log::fmt::Pointer{pAdapter},
            static_cast<int>(DriverType),
            static_cast<const void*>(Software),
            log::fmt::Flags{Flags},
            log::fmt::Pointer{pFeatureLevels},
            FeatureLevels,
            SDKVersion,
            log::fmt::Pointer{ppDevice},
            log::fmt::Pointer{pFeatureLevel},
            log::fmt::Pointer{ppImmediateContext},
            log::fmt::Pointer{pSupportedLevel});

    if (!pSupportedLevel)
        return InvalidArgument(n);

    if (FAILED(::D3D11CreateDevice(pAdapter, DriverType, Software, Flags, pFeatureLevels, FeatureLevels, SDKVersion, ppDevice, pFeatureLevel, ppImmediateContext)))
        return Error(n);

    *pSupportedLevel = NVAPI_DEVICE_FEATURE_LEVEL_11_0; // We are safe to always return 11_0 since our minimum required DXVK version needs Maxwell or newer

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_D3D11_CreateDeviceAndSwapChain(IDXGIAdapter* pAdapter, D3D_DRIVER_TYPE DriverType, HMODULE Software, UINT Flags, CONST D3D_FEATURE_LEVEL* pFeatureLevels, UINT FeatureLevels, UINT SDKVersion, CONST DXGI_SWAP_CHAIN_DESC* pSwapChainDesc, IDXGISwapChain** ppSwapChain, ID3D11Device** ppDevice, D3D_FEATURE_LEVEL* pFeatureLevel, ID3D11DeviceContext** ppImmediateContext, NVAPI_DEVICE_FEATURE_LEVEL* pSupportedLevel) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
            log::fmt::Pointer{pAdapter},
            static_cast<int>(DriverType),
            static_cast<const void*>(Software),
            log::fmt::Flags{Flags},
            log::fmt::Pointer{pFeatureLevels},
            FeatureLevels,
            SDKVersion,
            log::fmt::Pointer{pSwapChainDesc},
            log::fmt::Pointer{ppSwapChain},
            log::fmt::Pointer{ppDevice},
            log::fmt::Pointer{pFeatureLevel},
            log::fmt::Pointer{ppImmediateContext},
            log::fmt::Pointer{pSupportedLevel});

    if (!pSupportedLevel)
        return InvalidArgument(n);

    if (FAILED(::D3D11CreateDeviceAndSwapChain(pAdapter, DriverType, Software, Flags, pFeatureLevels, FeatureLevels, SDKVersion, pSwapChainDesc, ppSwapChain, ppDevice, pFeatureLevel, ppImmediateContext)))
        return Error(n);

    *pSupportedLevel = NVAPI_DEVICE_FEATURE_LEVEL_11_0; // We are safe to always return 11_0 since our minimum required DXVK version needs Maxwell or newer

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_D3D11_IsNvShaderExtnOpCodeSupported(IUnknown* pDeviceOrContext, NvU32 code, bool* supported) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Pointer{pDeviceOrContext}, log::fmt::ShaderOpcode{code}, log::fmt::Pointer{supported});

    if (!pDeviceOrContext || !supported)
        return InvalidArgument(n);

    // DXVK does not know any NVIDIA intrinsics backdoors
    *supported = false;

    return Ok(n, "{}", log::fmt::ShaderOpcode{code});
}

NVAPI_FUNCTION NvAPI_D3D11_SetNvShaderExtnSlot(IUnknown* pDev, NvU32 uavSlot) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{pDev}, uavSlot);

    if (!pDev)
        return InvalidArgument(n);

    return NoImplementation(n, alreadyLoggedNoImplementation);
}

NVAPI_FUNCTION NvAPI_D3D11_MultiGPU_GetCaps(PNV_MULTIGPU_CAPS pMultiGPUCaps) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{pMultiGPUCaps});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pMultiGPUCaps)
        return InvalidArgument(n);

    switch (auto version = pMultiGPUCaps->version) { // NOLINT(*-multiway-paths-covered)
        case NV_MULTIGPU_CAPS_VER2:
            pMultiGPUCaps->NvLinkPresent = 0;
            pMultiGPUCaps->fastNvLinkReads = 0;
            [[fallthrough]];
        default: {
            // NV_MULTIGPU_CAPS_V1 has no version field
            auto pMultiGPUCapsV1 = reinterpret_cast<NV_MULTIGPU_CAPS_V1*>(pMultiGPUCaps);
            *pMultiGPUCapsV1 = {};
            pMultiGPUCapsV1->reserved = version;  // This is a union field with version in V2
            pMultiGPUCapsV1->multiGPUVersion = 3; // Observed on Windows
            pMultiGPUCapsV1->nTotalGPUs = nvapiAdapterRegistry->GetAdapterCount();
            // Report on purpose that no SLI GPUs are available by
            // keeping pMultiGPUCapsV1->nSLIGPUs at zero
            break;
        }
    }

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_D3D11_MultiGPU_Init(bool bEnable) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{:d}", bEnable);

    // Just acknowledge the request since there is nothing to do here
    return Ok(n);
}

NVAPI_FUNCTION NvAPI_D3D11_SetDepthBoundsTest(IUnknown* pDeviceOrContext, NvU32 bEnable, float fMinDepth, float fMaxDepth) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Pointer{pDeviceOrContext}, bEnable, log::fmt::Float{fMinDepth}, log::fmt::Float{fMaxDepth});

    if (!pDeviceOrContext)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDeviceOrContext);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->SetDepthBoundsTest(bEnable, fMinDepth, fMaxDepth)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_BeginUAVOverlap(IUnknown* pDeviceOrContext) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{pDeviceOrContext});

    if (!pDeviceOrContext)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDeviceOrContext);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->BeginUAVOverlap()) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_EndUAVOverlap(IUnknown* pDeviceOrContext) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{pDeviceOrContext});

    if (!pDeviceOrContext)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDeviceOrContext);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->EndUAVOverlap()) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_MultiDrawInstancedIndirect(ID3D11DeviceContext* pDevContext11, NvU32 drawCount, ID3D11Buffer* pBuffer, NvU32 alignedByteOffsetForArgs, NvU32 alignedByteStrideForArgs) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}", log::fmt::Pointer{pDevContext11}, drawCount, log::fmt::Pointer{pBuffer}, alignedByteOffsetForArgs, alignedByteStrideForArgs);

    if (!pDevContext11 || !pBuffer)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevContext11);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->MultiDrawInstancedIndirect(drawCount, pBuffer, alignedByteOffsetForArgs, alignedByteStrideForArgs)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_MultiDrawIndexedInstancedIndirect(ID3D11DeviceContext* pDevContext11, NvU32 drawCount, ID3D11Buffer* pBuffer, NvU32 alignedByteOffsetForArgs, NvU32 alignedByteStrideForArgs) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}", log::fmt::Pointer{pDevContext11}, drawCount, log::fmt::Pointer{pBuffer}, alignedByteOffsetForArgs, alignedByteStrideForArgs);

    if (!pDevContext11 || !pBuffer)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevContext11);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->MultiDrawIndexedInstancedIndirect(drawCount, pBuffer, alignedByteOffsetForArgs, alignedByteStrideForArgs)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_CreateCubinComputeShader(ID3D11Device* pDevice, const void* pCubin, NvU32 size, NvU32 blockX, NvU32 blockY, NvU32 blockZ, NVDX_ObjectHandle* phShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pCubin}, size, blockX, blockY, blockZ, log::fmt::Pointer{phShader});

    if (!pDevice || !pCubin || !phShader)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateCubinComputeShaderWithName(pCubin, size, blockX, blockY, blockZ, "", phShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_CreateCubinComputeShaderWithName(ID3D11Device* pDevice, const void* pCubin, NvU32 size, NvU32 blockX, NvU32 blockY, NvU32 blockZ, const char* pShaderName, NVDX_ObjectHandle* phShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}, {}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pCubin}, size, blockX, blockY, blockZ, log::fmt::Pointer{pShaderName}, log::fmt::Pointer{phShader});

    if (!pDevice || !pCubin || !pShaderName || !phShader)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateCubinComputeShaderWithName(pCubin, size, blockX, blockY, blockZ, pShaderName, phShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_LaunchCubinShader(ID3D11DeviceContext* pDeviceContext, NVDX_ObjectHandle hShader, NvU32 gridX, NvU32 gridY, NvU32 gridZ, const void* pParams, NvU32 paramSize, const NVDX_ObjectHandle* pReadResources, NvU32 numReadResources, const NVDX_ObjectHandle* pWriteResources, NvU32 numWriteResources) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
            log::fmt::Pointer{pDeviceContext},
            log::fmt::Handle{hShader},
            gridX,
            gridY,
            gridZ,
            log::fmt::Pointer{pParams},
            paramSize,
            log::fmt::Pointer{pReadResources},
            numReadResources,
            log::fmt::Pointer{pWriteResources},
            numWriteResources);

    if (!pDeviceContext)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDeviceContext);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->LaunchCubinShader(hShader, gridX, gridY, gridZ, pParams, paramSize, pReadResources, numReadResources, pWriteResources, numWriteResources)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_DestroyCubinComputeShader(ID3D11Device* pDevice, NVDX_ObjectHandle hShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{pDevice}, log::fmt::Handle{hShader});

    if (!pDevice)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->DestroyCubinShader(hShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_IsFatbinPTXSupported(ID3D11Device* pDevice, bool* pSupported) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pSupported});

    if (!pDevice || !pSupported)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    *pSupported = device->IsFatbinPTXSupported();

    return Ok(n, alreadyLoggedOk, "{}", *pSupported ? "Supported" : "Unsupported");
}

NVAPI_FUNCTION NvAPI_D3D11_CreateUnorderedAccessView(ID3D11Device* pDevice, ID3D11Resource* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC* pDesc, ID3D11UnorderedAccessView** ppUAV, NvU32* pDriverHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pResource}, log::fmt::Pointer{pDesc}, log::fmt::Pointer{ppUAV}, log::fmt::Pointer{pDriverHandle});

    if (!pDevice || !pResource || !pDesc || !ppUAV || !pDriverHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateUnorderedAccessViewAndGetDriverHandle(pResource, pDesc, ppUAV, pDriverHandle)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_CreateShaderResourceView(ID3D11Device* pDevice, ID3D11Resource* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppSRV, NvU32* pDriverHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pResource}, log::fmt::Pointer{pDesc}, log::fmt::Pointer{ppSRV}, log::fmt::Pointer{pDriverHandle});

    if (!pDevice || !pResource || !pDesc || !ppSRV || !pDriverHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateShaderResourceViewAndGetDriverHandle(pResource, pDesc, ppSRV, pDriverHandle)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_GetResourceHandle(ID3D11Device* pDevice, ID3D11Resource* pResource, NVDX_ObjectHandle* phObject) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pResource}, log::fmt::Pointer{phObject});

    if (!pDevice || !pResource || !phObject)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    device->GetResourceDriverHandle(pResource, phObject);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D11_GetResourceGPUVirtualAddress(ID3D11Device* pDevice, const NVDX_ObjectHandle hResource, NvU64* pGpuVA) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedError = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Handle{hResource}, log::fmt::Pointer{pGpuVA});

    if (!pDevice || hResource == NVDX_OBJECT_NONE || !pGpuVA)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    NvU64 dummy;
    switch (device->GetResourceHandleGPUVirtualAddressAndSize(hResource, pGpuVA, &dummy)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_GetResourceGPUVirtualAddressEx(ID3D11Device* pDevice, NV_GET_GPU_VIRTUAL_ADDRESS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedError = false;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pParams});

    if (!pDevice || !pParams)
        return InvalidArgument(n);

    if (pParams->version != NV_GET_GPU_VIRTUAL_ADDRESS_VER1)
        return IncompatibleStructVersion(n, pParams->version);

    if (pParams->hResource == NVDX_OBJECT_NONE)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->GetResourceHandleGPUVirtualAddressAndSize(pParams->hResource, &pParams->gpuVAStart, &pParams->gpuVASize)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_CreateSamplerState(ID3D11Device* pDevice, const D3D11_SAMPLER_DESC* pSamplerDesc, ID3D11SamplerState** ppSamplerState, NvU32* pDriverHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Pointer{pDevice}, log::fmt::Pointer{pSamplerDesc}, log::fmt::Pointer{ppSamplerState}, log::fmt::Pointer{pDriverHandle});

    if (!pDevice || !pSamplerDesc || !ppSamplerState || !pDriverHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateSamplerStateAndGetDriverHandle(pSamplerDesc, ppSamplerState, reinterpret_cast<uint32_t*>(pDriverHandle))) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D11_GetCudaTextureObject(ID3D11Device* pDevice, NvU32 srvDriverHandle, NvU32 samplerDriverHandle, NvU32* pCudaTextureHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Pointer{pDevice}, srvDriverHandle, samplerDriverHandle, log::fmt::Pointer{pCudaTextureHandle});

    if (!pDevice || !pCudaTextureHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d11Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->GetCudaTextureObject(srvDriverHandle, samplerDriverHandle, reinterpret_cast<uint32_t*>(pCudaTextureHandle))) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}
