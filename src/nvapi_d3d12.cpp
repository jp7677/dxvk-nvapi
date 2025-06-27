#include "nvapi_private.h"
#include "nvapi_globals.h"
#include "nvapi/nvapi_d3d_low_latency_device.h"
#include "nvapi/nvapi_d3d12_device.h"
#include "nvapi/nvapi_d3d12_graphics_command_list.h"
#include "nvapi/nvapi_d3d12_command_queue.h"
#include "nvapi/nvapi_as_convert.h"
#include "util/com_pointer.h"
#include "util/util_statuscode.h"
#include "util/util_op_code.h"
#include "util/util_pso_extension.h"
#include "util/util_raytracing_caps.h"
#include "util/util_string.h"
#include "util/util_env.h"

using namespace dxvk;

inline static std::unordered_set<NvU32> parsedwords(const std::vector<std::string_view>& dwords) {
    std::unordered_set<NvU32> result;
    result.reserve(dwords.size());

    for (auto& str : dwords) {
        NvU32 dword;
        if (str::parsedword(str, dword))
            result.insert(dword);
    }

    return result;
}

NVAPI_FUNCTION NvAPI_D3D12_IsNvShaderExtnOpCodeSupported(ID3D12Device* pDevice, NvU32 opCode, bool* pSupported) {
    static constexpr auto n = FUNC;
    static const auto nvapiForceNvShaderExtnOpCodesString = env::getEnvVariable("DXVK_NVAPI_FORCE_NV_SHADER_EXTN_OP_CODES");
    static const auto nvapiForceNvShaderExtnOpCodes = parsedwords(str::split<std::vector<std::string_view>>(nvapiForceNvShaderExtnOpCodesString, std::regex(",")));
    thread_local bool alreadyLoggedNoImplementation = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), opCode, log::fmt::ptr(pSupported));

    if (!pDevice || !pSupported)
        return InvalidArgument(n);

    if (nvapiForceNvShaderExtnOpCodes.contains(opCode)) {
        *pSupported = true;

        return Ok(str::format(n, " (", opCode, "/", fromCode(opCode), "): Forced"));
    }

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (env::isNvidiaRtxPathTracingSample()) {
        if (opCode == NV_EXTN_OP_SHFL) {
            // NVIDIA RTX Path Tracing sample queries NV_EXTN_OP_SHFL for detecting HLSL extension UAV support,
            // query NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD instead since we want it to detect SER support
            log::info("Querying NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD for HLSL support for NVIDIA RTX Path Tracing Sample");
            *pSupported = device->IsNvShaderExtnOpCodeSupported(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD);
        } else {
            *pSupported = device->IsNvShaderExtnOpCodeSupported(opCode);
        }
    } else if (env::isNvidiaRtxMegaGeometrySample()) {
        if (opCode == NV_EXTN_OP_SHFL) {
            // NVIDIA RTX Mega Geometry sample queries NV_EXTN_OP_SHFL for detecting HLSL extension UAV support,
            // query NV_EXTN_OP_RT_GET_CLUSTER_ID instead since we want it to detect CLAS support
            log::info("Querying NV_EXTN_OP_RT_GET_CLUSTER_ID for HLSL support for NVIDIA RTX Mega Geometry Sample");
            *pSupported = device->IsNvShaderExtnOpCodeSupported(NV_EXTN_OP_RT_GET_CLUSTER_ID);
        } else {
            *pSupported = device->IsNvShaderExtnOpCodeSupported(opCode);
        }
    } else
        *pSupported = env::isD3d12NvShaderExtnEnabled() && device->IsNvShaderExtnOpCodeSupported(opCode);

    return Ok(str::format(n, " (", opCode, "/", fromCode(opCode), ": ", *pSupported ? "Supported)" : "Unsupported)"));
}

NVAPI_FUNCTION NvAPI_D3D12_EnumerateMetaCommands(ID3D12Device* pDevice, NvU32* pNumMetaCommands, NVAPI_META_COMMAND_DESC* pDescs) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pNumMetaCommands), log::fmt::ptr(pDescs));

    if (!pDevice || !pNumMetaCommands)
        return InvalidArgument(n);

    *pNumMetaCommands = 0; // No meta commands with this implementation

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_D3D12_CreateCubinComputeShaderEx(ID3D12Device* pDevice, const void* cubinData, NvU32 cubinSize, NvU32 blockX, NvU32 blockY, NvU32 blockZ, NvU32 smemSize, const char* shaderName, NVDX_ObjectHandle* pShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(cubinData), cubinSize, blockX, blockY, blockZ, smemSize, log::fmt::ptr(shaderName), log::fmt::ptr(pShader));

    if (!pDevice || !shaderName || !pShader)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateCubinComputeShaderEx(cubinData, cubinSize, blockX, blockY, blockZ, smemSize, shaderName, pShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_CreateCubinComputeShaderWithName(ID3D12Device* pDevice, const void* cubinData, NvU32 cubinSize, NvU32 blockX, NvU32 blockY, NvU32 blockZ, const char* shaderName, NVDX_ObjectHandle* pShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(cubinData), cubinSize, blockX, blockY, blockZ, log::fmt::ptr(shaderName), log::fmt::ptr(pShader));

    if (!pDevice || !shaderName || !pShader)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateCubinComputeShaderWithName(cubinData, cubinSize, blockX, blockY, blockZ, shaderName, pShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_CreateCubinComputeShader(ID3D12Device* pDevice, const void* cubinData, NvU32 cubinSize, NvU32 blockX, NvU32 blockY, NvU32 blockZ, NVDX_ObjectHandle* pShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(cubinData), cubinSize, blockX, blockY, blockZ, log::fmt::ptr(pShader));

    if (!pDevice || !pShader)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CreateCubinComputeShaderWithName(cubinData, cubinSize, blockX, blockY, blockZ, "", pShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_DestroyCubinComputeShader(ID3D12Device* pDevice, NVDX_ObjectHandle pShader) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::hnd(pShader));

    if (!pDevice)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->DestroyCubinComputeShader(pShader)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_GetCudaTextureObject(ID3D12Device* pDevice, D3D12_CPU_DESCRIPTOR_HANDLE srvHandle, D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle, NvU32* cudaTextureHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::d3d12_cpu_descriptor_handle(srvHandle), log::fmt::d3d12_cpu_descriptor_handle(samplerHandle), log::fmt::ptr(cudaTextureHandle));

    if (!pDevice || !cudaTextureHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->GetCudaTextureObject(srvHandle, samplerHandle, cudaTextureHandle)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_GetCudaSurfaceObject(ID3D12Device* pDevice, D3D12_CPU_DESCRIPTOR_HANDLE uavHandle, NvU32* cudaSurfaceHandle) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::d3d12_cpu_descriptor_handle(uavHandle), log::fmt::ptr(cudaSurfaceHandle));

    if (!pDevice || !cudaSurfaceHandle)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->GetCudaSurfaceObject(uavHandle, cudaSurfaceHandle)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_CreateCubinComputeShaderExV2(NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS* pParams) {
    static constexpr auto V1StructSize = offsetof(NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS, hShader) + sizeof(NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS::hShader);
    // static_assert(V1StructSize == sizeof(NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS));
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::nvapi_d3d12_create_cubin_shader_params(pParams));

    if (!NvapiD3d12Device::Cubin64bitSupportAvailable(resourceFactory.get(), nvapiAdapterRegistry.get()))
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (!pParams)
        return InvalidPointer(n);

    pParams->structSizeOut = V1StructSize;

    if (pParams->structSizeIn < V1StructSize)
        return IncompatibleStructVersion(n, pParams->structSizeIn);

    if (!pParams->pDevice || !pParams->pShaderName)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pParams->pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    D3D12_CREATE_CUBIN_SHADER_PARAMS params;
    params.pNext = nullptr;
    params.pCubin = pParams->pCubin;
    params.size = pParams->size;
    params.blockX = pParams->blockX;
    params.blockY = pParams->blockY;
    params.blockZ = pParams->blockZ;
    params.dynSharedMemBytes = pParams->dynSharedMemBytes;
    params.pShaderName = pParams->pShaderName;
    params.flags = pParams->flags;

    switch (device->CreateCubinComputeShaderExV2(&params)) {
        case S_OK:
            pParams->hShader = reinterpret_cast<NVDX_ObjectHandle>(params.hShader);
            return Ok(n, alreadyLoggedOk);
        case E_INVALIDARG:
            return InvalidArgument(n);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_GetCudaMergedTextureSamplerObject(NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS* pParams) {
    static constexpr auto V1StructSize = offsetof(NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS, textureHandle) + sizeof(NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS::textureHandle);
    // static_assert(V1StructSize == sizeof(NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS));
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::nvapi_d3d12_get_cuda_merged_texture_sampler_object_params(pParams));

    if (!NvapiD3d12Device::Cubin64bitSupportAvailable(resourceFactory.get(), nvapiAdapterRegistry.get()))
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (!pParams)
        return InvalidPointer(n);

    pParams->structSizeOut = V1StructSize;

    if (pParams->structSizeIn < V1StructSize)
        return IncompatibleStructVersion(n, pParams->structSizeIn);

    if (!pParams->pDevice || !pParams->texDesc.ptr)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pParams->pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS params;
    params.pNext = nullptr;
    params.texDesc = pParams->texDesc.ptr;
    params.smpDesc = pParams->smpDesc.ptr;

    switch (device->GetCudaMergedTextureSamplerObject(&params)) {
        case S_OK:
            pParams->textureHandle = params.textureHandle;
            return Ok(n, alreadyLoggedOk);
        case E_INVALIDARG:
            return InvalidArgument(n);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_GetCudaIndependentDescriptorObject(NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS* pParams) {
    static constexpr auto V1StructSize = offsetof(NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS, handle) + sizeof(NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS::handle);
    // static_assert(V1StructSize == sizeof(NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS));
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::nvapi_d3d12_get_cuda_independent_descriptor_object_params(pParams));

    if (!NvapiD3d12Device::Cubin64bitSupportAvailable(resourceFactory.get(), nvapiAdapterRegistry.get()))
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (!pParams)
        return InvalidPointer(n);

    pParams->structSizeOut = V1StructSize;

    if (pParams->structSizeIn < V1StructSize)
        return IncompatibleStructVersion(n, pParams->structSizeIn);

    if (!pParams->pDevice || !pParams->desc.ptr)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pParams->pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS params;
    params.pNext = nullptr;
    params.type = static_cast<D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_TYPE>(pParams->type);
    params.desc = pParams->desc.ptr;

    switch (device->GetCudaIndependentDescriptorObject(&params)) {
        case S_OK:
            pParams->handle = params.handle;
            return Ok(n, alreadyLoggedOk);
        case E_INVALIDARG:
            return InvalidArgument(n);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_LaunchCubinShader(ID3D12GraphicsCommandList* pCmdList, NVDX_ObjectHandle pShader, NvU32 blockX, NvU32 blockY, NvU32 blockZ, const void* params, NvU32 paramSize) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCmdList), log::fmt::hnd(pShader), blockX, blockY, blockZ, log::fmt::ptr(params), paramSize);

    if (!pCmdList)
        return InvalidArgument(n);

    auto device = NvapiD3d12GraphicsCommandList::GetOrCreate(pCmdList);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->LaunchCubinShader(pShader, blockX, blockY, blockZ, params, paramSize)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_CaptureUAVInfo(ID3D12Device* pDevice, NVAPI_UAV_INFO* pUAVInfo) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pUAVInfo));

    if (!pDevice || !pUAVInfo)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->CaptureUAVInfo(pUAVInfo)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_GetGraphicsCapabilities(IUnknown* pDevice, NvU32 structVersion, NV_D3D12_GRAPHICS_CAPS* pGraphicsCaps) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), structVersion, log::fmt::ptr(pGraphicsCaps));

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pDevice || !pGraphicsCaps)
        return InvalidArgument(n);

    if (structVersion != NV_D3D12_GRAPHICS_CAPS_VER1)
        return IncompatibleStructVersion(n, structVersion);

    pGraphicsCaps->majorSMVersion = 0;
    pGraphicsCaps->minorSMVersion = 0;
    pGraphicsCaps->majorCudaSMVersion = 0;
    pGraphicsCaps->minorCudaSMVersion = 0;
    // All Vulkan drivers are expected to support ZBC clear without padding
    pGraphicsCaps->bFastUAVClearSupported = true;
    pGraphicsCaps->bExclusiveScissorRectsSupported = false;
    pGraphicsCaps->bVariablePixelRateShadingSupported = false;

    NvapiAdapter* adapter = nullptr;

    Com<ID3D12Device> device;
    if (SUCCEEDED(pDevice->QueryInterface(IID_PPV_ARGS(&device)))) {
        LUID luid{};
#if defined(_MSC_VER)
        luid = device->GetAdapterLuid();
#else
        device->GetAdapterLuid(&luid);
#endif
        adapter = nvapiAdapterRegistry->FindAdapter(luid);
    }

    if (!adapter)
        return Ok(str::format(n, " (sm_0)"));

    // From https://arnon.dk/matching-sm-architectures-arch-and-gencode-for-various-nvidia-cards/ and https://en.wikipedia.org/wiki/CUDA#GPUs_supported
    // Note: One might think that SM here is D3D12 Shader Model, in fact it is the "Streaming Multiprocessor" architecture version
    if (adapter->HasNvProprietaryDriver() || adapter->HasNvkDriver()) {
        // Based on https://gitlab.freedesktop.org/mesa/mesa/-/blob/main/src/nouveau/winsys/nouveau_device.c
        auto architectureId = adapter->GetArchitectureId();
        if (architectureId >= NV_GPU_ARCHITECTURE_GB200) {
            pGraphicsCaps->majorSMVersion = 12; // Report highest known version also for future generations
            pGraphicsCaps->minorSMVersion = 0;
        } else if (architectureId == NV_GPU_ARCHITECTURE_AD100) {
            pGraphicsCaps->majorSMVersion = 8;
            pGraphicsCaps->minorSMVersion = 9;
        } else if (architectureId == NV_GPU_ARCHITECTURE_GA100) {
            pGraphicsCaps->majorSMVersion = 8;
            pGraphicsCaps->minorSMVersion = 6; // Take the risk that no one uses an NVIDIA A100 with this implementation
        } else if (architectureId == NV_GPU_ARCHITECTURE_TU100) {
            pGraphicsCaps->majorSMVersion = 7;
            pGraphicsCaps->minorSMVersion = 5;
        } else if (architectureId == NV_GPU_ARCHITECTURE_GV100) {
            pGraphicsCaps->majorSMVersion = 7;
            pGraphicsCaps->minorSMVersion = 0;
        } else if (architectureId == NV_GPU_ARCHITECTURE_GP100) {
            pGraphicsCaps->majorSMVersion = 6;
            pGraphicsCaps->minorSMVersion = 0;
        } else if (architectureId == NV_GPU_ARCHITECTURE_GM200) {
            pGraphicsCaps->majorSMVersion = 5;
            pGraphicsCaps->minorSMVersion = 2;
        } else if (architectureId == NV_GPU_ARCHITECTURE_GM000) {
            pGraphicsCaps->majorSMVersion = 5;
            pGraphicsCaps->minorSMVersion = 0;
        }
    }

    // Might be related to VK_NV_scissor_exclusive (which isn't used by VKD3D-Proton), but unknown in the context of D3D12
    // pGraphicsCaps->bExclusiveScissorRectsSupported = adapter->IsVkDeviceExtensionSupported(VK_NV_SCISSOR_EXCLUSIVE_EXTENSION_NAME);

    // Note that adapter->IsVkDeviceExtensionSupported returns the extensions supported by DXVK, not by VKD3D-Proton,
    // so we might be wrong here in case of an old VKD3D-Proton version or when VKD3D_DISABLE_EXTENSIONS is in use
    pGraphicsCaps->bVariablePixelRateShadingSupported = adapter->IsVkDeviceExtensionSupported(VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME);

    return Ok(str::format(n, " (sm_", pGraphicsCaps->majorSMVersion, pGraphicsCaps->minorSMVersion, ")"));
}

NVAPI_FUNCTION NvAPI_D3D12_IsFatbinPTXSupported(ID3D12Device* pDevice, bool* isSupported) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(isSupported));

    if (!pDevice || !isSupported)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    *isSupported = device->IsFatbinPTXSupported();
    if (!*isSupported)
        return Error(n, alreadyLoggedError);

    return Ok(str::format(n, "(", *isSupported ? "Supported" : "Unsupported", ")"), alreadyLoggedOk);
}

inline static NvAPI_Status CreateGraphicsPipelineState(ID3D12Device* d3d12Device, const D3D12_GRAPHICS_PIPELINE_STATE_DESC* pipelineStateDescription, NvU32 numberOfExtensions, const NVAPI_D3D12_PSO_EXTENSION_DESC** extensions, ID3D12PipelineState** pipelineState) {
    if (numberOfExtensions != 0 && !extensions)
        return NVAPI_INVALID_ARGUMENT;

    auto device = NvapiD3d12Device::GetOrCreate(d3d12Device);
    if (!device)
        return NVAPI_INVALID_ARGUMENT;

    std::optional<NvapiD3d12Device::NvShaderExtnSlotSpace> previous;

    for (auto i = 0U; i < numberOfExtensions; i++) {
        if (extensions[i]->baseVersion != NV_PSO_EXTENSION_DESC_VER_1)
            return NVAPI_INCOMPATIBLE_STRUCT_VERSION;

        switch (extensions[i]->psoExtension) {
            case NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION: {
                auto extension = reinterpret_cast<const NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC*>(extensions[i]);
                if (extension->version != NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER_1)
                    return NVAPI_INCOMPATIBLE_STRUCT_VERSION;

                break;
            }
            case NV_PSO_SET_SHADER_EXTENSION_SLOT_AND_SPACE: {
                auto extension = reinterpret_cast<const NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC*>(extensions[i]);
                if (extension->version != NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1)
                    return NVAPI_INCOMPATIBLE_STRUCT_VERSION;

                if (!env::isD3d12NvShaderExtnEnabled())
                    return NVAPI_NO_IMPLEMENTATION;

                break;
            }
            default:
                return NVAPI_NOT_SUPPORTED;
        }
    }

    for (auto i = 0U; i < numberOfExtensions; i++) {
        if (extensions[i]->psoExtension == NV_PSO_SET_SHADER_EXTENSION_SLOT_AND_SPACE) {
            auto extension = reinterpret_cast<const NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC*>(extensions[i]);
            previous = device->GetThreadLocalNvShaderExtnSlotSpace();

            if (FAILED(device->SetNvShaderExtnSlotSpace(extension->uavSlot, extension->registerSpace, true)))
                return NVAPI_ERROR;
        }
    }

    if (FAILED(d3d12Device->CreateGraphicsPipelineState(pipelineStateDescription, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(pipelineState))))
        return NVAPI_ERROR;

    if (previous.has_value())
        if (FAILED(device->SetNvShaderExtnSlotSpace(previous.value().uavSlot, previous.value().uavSpace, true)))
            return NVAPI_ERROR;

    return NVAPI_OK;
}

NVAPI_FUNCTION NvAPI_D3D12_CreateGraphicsPipelineState(ID3D12Device* pDevice, const D3D12_GRAPHICS_PIPELINE_STATE_DESC* pPSODesc, NvU32 numExtensions, const NVAPI_D3D12_PSO_EXTENSION_DESC** ppExtensions, ID3D12PipelineState** ppPSO) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pPSODesc), numExtensions, log::fmt::ptr(ppExtensions), log::fmt::ptr(ppPSO));

    if (!pDevice || !pPSODesc || !ppPSO)
        return InvalidArgument(n);

    std::string extensionNames;
    for (auto i = 0U; i < numExtensions; i++)
        extensionNames += str::format(fromPsoExtension(ppExtensions[i]->psoExtension), ",");

    if (!extensionNames.empty())
        extensionNames.pop_back();

    switch (CreateGraphicsPipelineState(pDevice, pPSODesc, numExtensions, ppExtensions, ppPSO)) {
        case NVAPI_OK:
            return Ok(str::format(n, " (", numExtensions, "/", extensionNames, ")"), alreadyLoggedOk);
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
        case NVAPI_INCOMPATIBLE_STRUCT_VERSION:
            return IncompatibleStructVersion(n, ppExtensions[0]->baseVersion);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
        default:
            return Error(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
    }
}

inline static NvAPI_Status CreateComputePipelineState(ID3D12Device* d3d12Device, const D3D12_COMPUTE_PIPELINE_STATE_DESC* pipelineStateDescription, NvU32 numberOfExtensions, const NVAPI_D3D12_PSO_EXTENSION_DESC** extensions, ID3D12PipelineState** pipelineState) {
    if (numberOfExtensions == 0)
        return SUCCEEDED(d3d12Device->CreateComputePipelineState(pipelineStateDescription, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(pipelineState)))
            ? NVAPI_OK
            : NVAPI_ERROR;

    if (!extensions)
        return NVAPI_INVALID_ARGUMENT;

    if (numberOfExtensions == 1 && extensions[0]->psoExtension == NV_PSO_SET_SHADER_EXTENSION_SLOT_AND_SPACE) {
        if (extensions[0]->baseVersion != NV_PSO_EXTENSION_DESC_VER_1)
            return NVAPI_INCOMPATIBLE_STRUCT_VERSION;

        auto extension = reinterpret_cast<const NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC*>(extensions[0]);

        if (extension->version != NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1)
            return NVAPI_INCOMPATIBLE_STRUCT_VERSION;

        auto device = NvapiD3d12Device::GetOrCreate(d3d12Device);
        if (!device)
            return NVAPI_INVALID_ARGUMENT;

        if (!env::isD3d12NvShaderExtnEnabled())
            return NVAPI_NO_IMPLEMENTATION;

        auto previous = device->GetThreadLocalNvShaderExtnSlotSpace();

        if (FAILED(device->SetNvShaderExtnSlotSpace(extension->uavSlot, extension->registerSpace, true)))
            return NVAPI_ERROR;

        if (FAILED(d3d12Device->CreateComputePipelineState(pipelineStateDescription, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(pipelineState))))
            return NVAPI_ERROR;

        if (FAILED(device->SetNvShaderExtnSlotSpace(previous.uavSlot, previous.uavSpace, true)))
            return NVAPI_ERROR;

        return NVAPI_OK;
    }

    return NVAPI_NOT_SUPPORTED;
}

NVAPI_FUNCTION NvAPI_D3D12_CreateComputePipelineState(ID3D12Device* pDevice, const D3D12_COMPUTE_PIPELINE_STATE_DESC* pPSODesc, NvU32 numExtensions, const NVAPI_D3D12_PSO_EXTENSION_DESC** ppExtensions, ID3D12PipelineState** ppPSO) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pPSODesc), numExtensions, log::fmt::ptr(ppExtensions), log::fmt::ptr(ppPSO));

    if (!pDevice || !pPSODesc || !ppPSO)
        return InvalidArgument(n);

    std::string extensionNames;
    for (auto i = 0U; i < numExtensions; i++)
        extensionNames += str::format(fromPsoExtension(ppExtensions[i]->psoExtension), ",");

    if (!extensionNames.empty())
        extensionNames.pop_back();

    switch (CreateComputePipelineState(pDevice, pPSODesc, numExtensions, ppExtensions, ppPSO)) {
        case NVAPI_OK:
            return Ok(str::format(n, " (", numExtensions, "/", extensionNames, ")"), alreadyLoggedOk);
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
        case NVAPI_INCOMPATIBLE_STRUCT_VERSION:
            return IncompatibleStructVersion(n, ppExtensions[0]->baseVersion);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
        default:
            return Error(str::format(n, " (", numExtensions, "/", extensionNames, ")"));
    }
}

NVAPI_FUNCTION NvAPI_D3D12_SetNvShaderExtnSlotSpace(IUnknown* pDev, NvU32 uavSlot, NvU32 uavSpace) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDev), uavSlot, uavSpace);

    if (!pDev)
        return InvalidArgument(n);

    if (!env::isD3d12NvShaderExtnEnabled())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    Com<ID3D12Device> d3d12Device;
    if (!SUCCEEDED(pDev->QueryInterface(&d3d12Device)))
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(d3d12Device.ptr());
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->SetNvShaderExtnSlotSpace(uavSlot, uavSpace, false)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(IUnknown* pDev, NvU32 uavSlot, NvU32 uavSpace) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDev), uavSlot, uavSpace);

    if (!pDev)
        return InvalidArgument(n);

    if (!env::isD3d12NvShaderExtnEnabled())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    Com<ID3D12Device> d3d12Device;
    if (!SUCCEEDED(pDev->QueryInterface(&d3d12Device)))
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(d3d12Device.ptr());
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (device->SetNvShaderExtnSlotSpace(uavSlot, uavSpace, true)) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

inline static bool SetDepthBoundsTestValues(ID3D12GraphicsCommandList* commandList, const float minDepth, const float maxDepth) {
    Com<ID3D12GraphicsCommandList1> commandList1;
    if (FAILED(commandList->QueryInterface(IID_PPV_ARGS(&commandList1)))) // There is no VKD3D-Proton version out there that does not implement ID3D12GraphicsCommandList1, this should always succeed
        return false;

    commandList1->OMSetDepthBounds(minDepth, maxDepth);
    return true;
}

NVAPI_FUNCTION NvAPI_D3D12_SetDepthBoundsTestValues(ID3D12GraphicsCommandList* pCommandList, const float minDepth, const float maxDepth) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::flt(minDepth), log::fmt::flt(maxDepth));

    if (!pCommandList)
        return InvalidArgument(n);

    if (!SetDepthBoundsTestValues(pCommandList, minDepth, maxDepth))
        return Error(n, alreadyLoggedError);

    return Ok(n, alreadyLoggedOk);
}

inline static bool IsThreadReorderingSupported(ID3D12Device* pDevice, std::optional<NvapiD3d12Device>& device) {
    if (!env::isD3d12NvShaderExtnEnabled())
        return false;

    if (!device || !device->IsNvShaderExtnOpCodeSupported(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD))
        return false;

#if defined(_MSC_VER)
    LUID luid = pDevice->GetAdapterLuid();
#else
    LUID luid;
    pDevice->GetAdapterLuid(&luid);
#endif

    auto adapter = nvapiAdapterRegistry->FindAdapter(luid);
    if (!adapter)
        return false;

    return adapter->GetReorderingHint() == VK_RAY_TRACING_INVOCATION_REORDER_MODE_REORDER_NV;
}

NVAPI_FUNCTION NvAPI_D3D12_GetRaytracingCaps(ID3D12Device* pDevice, NVAPI_D3D12_RAYTRACING_CAPS_TYPE type, void* pData, size_t dataSize) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), type, log::fmt::ptr(pData), dataSize);

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pDevice || !pData)
        return InvalidPointer(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    auto supported = false;

    switch (type) {
        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_THREAD_REORDERING: {
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAPS))
                return InvalidArgument(n);

            supported = IsThreadReorderingSupported(pDevice, device);
            *static_cast<NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_NONE;
            break;
        }

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_OPACITY_MICROMAP:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS))
                return InvalidArgument(n);

            supported = NvapiD3d12Device::IsOpacityMicromapSupported(pDevice);
            *static_cast<NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_NONE;
            break;

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_DISPLACEMENT_MICROMAP:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_DISPLACEMENT_MICROMAP_CAPS))
                return InvalidArgument(n);

            *static_cast<NVAPI_D3D12_RAYTRACING_DISPLACEMENT_MICROMAP_CAPS*>(pData) = NVAPI_D3D12_RAYTRACING_DISPLACEMENT_MICROMAP_CAP_NONE;
            break;

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_CLUSTER_OPERATIONS:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAPS))
                return InvalidArgument(n);

            supported = env::isD3d12NvShaderExtnEnabled() && device && device->IsClusterAccelerationStructureSupported()
                ? NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAP_NONE;
            *static_cast<NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAP_NONE;
            break;

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_PARTITIONED_TLAS:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAPS))
                return InvalidArgument(n);

            supported = device && device->IsPartitionedAccelerationStructureSupported();
            *static_cast<NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAP_NONE;
            break;

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_SPHERES:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_SPHERES_CAPS))
                return InvalidArgument(n);

            supported = device && env::isD3d12NvShaderExtnEnabled() && device->IsSpheresSupported();
            *static_cast<NVAPI_D3D12_RAYTRACING_SPHERES_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_SPHERES_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_SPHERES_CAP_NONE;
            break;

        case NVAPI_D3D12_RAYTRACING_CAPS_TYPE_LINEAR_SWEPT_SPHERES:
            if (dataSize != sizeof(NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAPS))
                return InvalidArgument(n);

            supported = device && env::isD3d12NvShaderExtnEnabled() && device->IsLinearSweptSpheresSupported();
            *static_cast<NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAPS*>(pData) = supported
                ? NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAP_STANDARD
                : NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAP_NONE;
            break;

        default:
            return InvalidArgument(str::format(n, " (", type, ")"));
    }

    return Ok(str::format(n, " (", type, "/", fromRaytracingCaps(type), ": ", (supported ? "Supported" : "Unsupported"), ")"));
}

NVAPI_FUNCTION NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(ID3D12Device5* pDevice, NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pParams));

    if (!pDevice || !pParams)
        return InvalidArgument(n);
    if (pParams->version != NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);
    if (!pParams->pDesc || !pParams->pInfo)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    const bool supportsOmm = device->IsOpacityMicromapSupported();
    const bool supportsSpheres = device->IsSpheresSupported();
    const bool supportsLss = device->IsLinearSweptSpheresSupported();

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs;
    /* Cannot cache the NvapiAsConverter per device, as device doesn't have to be thread safe, and NvapiAsConverter
     * is destructive */
    NvapiAsConverter asConverter;
    switch (asConverter.Convert(inputs, *pParams->pDesc, supportsOmm, supportsSpheres, supportsLss)) {
        case NVAPI_OK:
            break;
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(n);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(n);
        default:
            return Error(n);
    }

    pDevice->GetRaytracingAccelerationStructurePrebuildInfo(&inputs, pParams->pInfo);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(ID3D12GraphicsCommandList4* pCommandList, const NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidArgument(n);
    if (pParams->version != NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);
    if (!pParams->pDesc)
        return InvalidArgument(n);
    if (pParams->numPostbuildInfoDescs && !pParams->pPostbuildInfoDescs)
        return InvalidArgument(n);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    const bool supportsOmm = commandList->IsOpacityMicromapSupported();
    const bool supportsSpheres = commandList->IsSpheresSupported();
    const bool supportsLss = commandList->IsLinearSweptSpheresSupported();

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC buildDesc;
    buildDesc.SourceAccelerationStructureData = pParams->pDesc->sourceAccelerationStructureData;
    buildDesc.ScratchAccelerationStructureData = pParams->pDesc->scratchAccelerationStructureData;
    buildDesc.DestAccelerationStructureData = pParams->pDesc->destAccelerationStructureData;
    switch (commandList->GetAsConverter().Convert(buildDesc.Inputs, pParams->pDesc->inputs, supportsOmm, supportsSpheres, supportsLss)) {
        case NVAPI_OK:
            break;
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(n);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(n);
        default:
            return Error(n);
    }

    pCommandList->BuildRaytracingAccelerationStructure(&buildDesc, pParams->numPostbuildInfoDescs,
        pParams->pPostbuildInfoDescs);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(ID3D12Device5* pDevice, NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pParams));

    if (!pDevice || !pParams)
        return InvalidArgument(n);

    if (pParams->version != NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);
    if (!pParams->pDesc || !pParams->pInfo)
        return InvalidArgument(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (!device->IsOpacityMicromapSupported())
        return NotSupported(n);

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs;
    D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC arrayDesc;
    switch (OmmArrayInputsToD3d12(inputs, arrayDesc, *pParams->pDesc)) {
        case NVAPI_OK:
            break;
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(n);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(n);
        default:
            return Error(n);
    }

    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO d3d12Info;
    pDevice->GetRaytracingAccelerationStructurePrebuildInfo(&inputs, &d3d12Info);

    pParams->pInfo->resultDataMaxSizeInBytes = d3d12Info.ResultDataMaxSizeInBytes;
    pParams->pInfo->scratchDataSizeInBytes = d3d12Info.ScratchDataSizeInBytes;

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_SetCreatePipelineStateOptions(ID3D12Device5* pDevice, const NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS* pState) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pState));

    if (!pDevice || !pState)
        return InvalidArgument(n);

    if (pState->version != NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1)
        return IncompatibleStructVersion(n, pState->version);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    static constexpr auto supportedNvapiFlags =
        static_cast<NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS>(
            NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT | NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_CLUSTER_SUPPORT | NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT | NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT);

    if (pState->flags & ~supportedNvapiFlags)
        return NotSupported(n);

    auto flags = D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_NONE;

    if (pState->flags & NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT) {
        if (device->IsOpacityMicromapSupported())
            flags = static_cast<D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAG>(flags | D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT);
        else
            return NotSupported(n);
    }

    if (pState->flags & NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_CLUSTER_SUPPORT) {
        if (device->IsClusterAccelerationStructureSupported())
            flags = static_cast<D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAG>(flags | D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_CLUSTER_SUPPORT);
        else
            return NotSupported(n);
    }

    if (pState->flags & NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT) {
        if (device->IsSpheresSupported())
            flags = static_cast<D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAG>(flags | D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT);
        else
            return NotSupported(n);
    }

    if (pState->flags & NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT) {
        if (device->IsLinearSweptSpheresSupported())
            flags = static_cast<D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAG>(flags | D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT);
        else
            return NotSupported(n);
    }

    if (!device->SetCreatePipelineStateFlagsNVAPI(flags))
        return NotSupported(n);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_CheckDriverMatchingIdentifierEx(ID3D12Device5* pDevice, NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pParams));

    if (!pDevice || !pParams)
        return InvalidArgument(n);

    if (pParams->version != NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    D3D12_SERIALIZED_DATA_TYPE d3d12Type;
    switch (pParams->serializedDataType) {
        case NVAPI_D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE_EX:
        case NVAPI_D3D12_SERIALIZED_DATA_RAYTRACING_OPACITY_MICROMAP_ARRAY_EX:
            d3d12Type = D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE;
            break;
        default:
            pParams->checkStatus = D3D12_DRIVER_MATCHING_IDENTIFIER_UNSUPPORTED_TYPE;
            return Ok(n, alreadyLoggedOk);
    }

    if (!pParams->pIdentifierToCheck)
        return InvalidArgument(n);

    pParams->checkStatus = pDevice->CheckDriverMatchingIdentifier(d3d12Type, pParams->pIdentifierToCheck);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(ID3D12GraphicsCommandList4* pCommandList, NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidArgument(n);
    if (pParams->version != NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);
    if (!pParams->pDesc)
        return InvalidArgument(n);
    if (pParams->numPostbuildInfoDescs && !pParams->pPostbuildInfoDescs)
        return InvalidArgument(n);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    if (!commandList->IsOpacityMicromapSupported())
        return NotSupported(n);

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC buildDesc{};
    D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC arrayDesc;
    buildDesc.DestAccelerationStructureData = pParams->pDesc->destOpacityMicromapArrayData;
    buildDesc.ScratchAccelerationStructureData = pParams->pDesc->scratchOpacityMicromapArrayData;

    constexpr NvU32 postbuildStackCapacity = 16;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC postbuildStack[postbuildStackCapacity];
    std::unique_ptr<D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC[]> postbuildHeap;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC* postbuildDescs = postbuildStack;
    if (pParams->numPostbuildInfoDescs > postbuildStackCapacity) {
        postbuildHeap = std::make_unique<D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC[]>(pParams->numPostbuildInfoDescs);
        postbuildDescs = postbuildHeap.get();
    }
    for (auto i = 0U; i < pParams->numPostbuildInfoDescs; ++i) {
        auto& src = pParams->pPostbuildInfoDescs[i];
        auto& dst = postbuildDescs[i];
        dst = {};
        dst.DestBuffer = src.destBuffer;
        switch (src.infoType) {
            case NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE:
                dst.InfoType = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_CURRENT_SIZE;
                break;
            default:
                return InvalidArgument(n);
        }
    }

    switch (OmmArrayInputsToD3d12(buildDesc.Inputs, arrayDesc, pParams->pDesc->inputs)) {
        case NVAPI_OK:
            break;
        case NVAPI_INVALID_ARGUMENT:
            return InvalidArgument(n);
        case NVAPI_NOT_SUPPORTED:
            return NotSupported(n);
        default:
            return Error(n);
    }

    pCommandList->BuildRaytracingAccelerationStructure(
        &buildDesc,
        pParams->numPostbuildInfoDescs,
        pParams->numPostbuildInfoDescs ? postbuildDescs : nullptr);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(ID3D12GraphicsCommandList4* pCommandList, const NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidArgument(n);

    if (pParams->version != NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);
    if (!commandList->IsOpacityMicromapSupported())
        return NotSupported(n);

    if (!commandList->VerifyOpacityMicromapArrayNVAPI(pParams->opacityMicromapArray))
        return Error(n, alreadyLoggedError);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(ID3D12GraphicsCommandList4* pCommandList, const NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidArgument(n);
    if (pParams->version != NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1)
        return IncompatibleStructVersion(n, pParams->version);
    if (!pParams->pDesc || (pParams->numSources && !pParams->pSources))
        return InvalidArgument(n);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);
    if (!commandList->IsOpacityMicromapSupported())
        return NotSupported(n);

    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC d3d12Desc;
    d3d12Desc.DestBuffer = pParams->pDesc->destBuffer;
    switch (pParams->pDesc->infoType) {
        case NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE:
            d3d12Desc.InfoType = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_CURRENT_SIZE;
            break;
        default:
            log::info(str::format("Unsupported NVAPI OMM-Array postbuild info type: ",
                static_cast<int>(pParams->pDesc->infoType)));
            return InvalidArgument(n);
    }

    pCommandList->EmitRaytracingAccelerationStructurePostbuildInfo(
        &d3d12Desc,
        pParams->numSources,
        pParams->pSources);

    return Ok(n, alreadyLoggedOk);
}

NVAPI_FUNCTION NvAPI_D3D12_GetRaytracingMultiIndirectClusterOperationRequirementsInfo(ID3D12Device5* pDevice, const NVAPI_GET_RAYTRACING_MULTI_INDIRECT_CLUSTER_OPERATION_REQUIREMENTS_INFO_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pParams));

    if (!pDevice || !pParams)
        return InvalidPointer(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device || !device->IsClusterAccelerationStructureSupported())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto result = device->GetRaytracingMultiIndirectClusterOperationRequirementsInfo(pParams);
    if (result == NVAPI_OK)
        return Ok(n, alreadyLoggedOk);

    log::info(str::format("<-", n, ": ", result));
    return result;
}

NVAPI_FUNCTION NvAPI_D3D12_RaytracingExecuteMultiIndirectClusterOperation(ID3D12GraphicsCommandList4* pCommandList, const NVAPI_RAYTRACING_EXECUTE_MULTI_INDIRECT_CLUSTER_OPERATION_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidPointer(n);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto result = commandList->RaytracingExecuteMultiIndirectClusterOperation(pParams);
    if (result == NVAPI_OK)
        return Ok(n, alreadyLoggedOk);

    log::info(str::format("<-", n, ": ", result));
    return result;
}

NVAPI_FUNCTION NvAPI_D3D12_GetRaytracingPartitionedTlasIndirectPrebuildInfo(ID3D12Device5* pDevice, const NVAPI_GET_BUILD_RAYTRACING_PARTITIONED_TLAS_INDIRECT_PREBUILD_INFO_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pDevice), log::fmt::ptr(pParams));

    if (!pDevice || !pParams)
        return InvalidPointer(n);

    auto device = NvapiD3d12Device::GetOrCreate(pDevice);
    if (!device || !device->IsPartitionedAccelerationStructureSupported())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto result = device->GetRaytracingPartitionedTlasIndirectPrebuildInfo(pParams);
    if (result == NVAPI_OK)
        return Ok(n, alreadyLoggedOk);

    log::info(str::format("<-", n, ": ", result));
    return result;
}

NVAPI_FUNCTION NvAPI_D3D12_BuildRaytracingPartitionedTlasIndirect(ID3D12GraphicsCommandList4* pCommandList, const NVAPI_BUILD_RAYTRACING_PARTITIONED_TLAS_INDIRECT_PARAMS* pParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandList), log::fmt::ptr(pParams));

    if (!pCommandList || !pParams)
        return InvalidPointer(n);

    auto commandList = NvapiD3d12GraphicsCommandList::GetOrCreate(pCommandList);
    if (!commandList)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto result = commandList->BuildRaytracingPartitionedTlasIndirect(pParams);
    if (result == NVAPI_OK)
        return Ok(n, alreadyLoggedOk);

    log::info(str::format("<-", n, ": ", result));
    return result;
}

NVAPI_FUNCTION NvAPI_D3D12_NotifyOutOfBandCommandQueue(ID3D12CommandQueue* pCommandQueue, NV_OUT_OF_BAND_CQ_TYPE cqType) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedTypeIgnore = false;
    thread_local bool alreadyLoggedTypeRenderPresent = false;
    thread_local bool alreadyLoggedError = false;

    if (log::tracing())
        log::trace(n, cqType);

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pCommandQueue)
        return InvalidPointer(n);

    if (env::needsUnsupportedLowLatencyDevice())
        return NoImplementation(n);

    auto lowLatencyDevice = NvapiD3dLowLatencyDevice::GetOrCreate(pCommandQueue);
    if (!lowLatencyDevice || !lowLatencyDevice->SupportsLowLatency())
        return NoImplementation(n);

    if (cqType == OUT_OF_BAND_IGNORE && !std::exchange(alreadyLoggedTypeIgnore, true))
        log::info("NvAPI_D3D12_NotifyOutOfBandCommandQueue is called with OUT_OF_BAND_IGNORE");

    if (cqType == OUT_OF_BAND_RENDER_PRESENT && !std::exchange(alreadyLoggedTypeRenderPresent, true))
        log::info("NvAPI_D3D12_NotifyOutOfBandCommandQueue is called with OUT_OF_BAND_RENDER_PRESENT");

    auto queue = NvapiD3d12CommandQueue::GetOrCreate(pCommandQueue);
    if (!queue)
        return NoImplementation(n, alreadyLoggedNoImplementation);

    switch (queue->NotifyOutOfBandCommandQueue(static_cast<D3D12_OUT_OF_BAND_CQ_TYPE>(cqType))) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}

NVAPI_FUNCTION NvAPI_D3D12_SetAsyncFrameMarker(ID3D12CommandQueue* pCommandQueue, NV_ASYNC_FRAME_MARKER_PARAMS* pSetAsyncFrameMarkerParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;
    thread_local bool alreadyLoggedNoImplementation = false;
    thread_local bool alreadyLoggedError = false;
    thread_local bool alreadyLoggedMarkerTypeNotSupported = false;

    if (log::tracing())
        log::trace(n, log::fmt::ptr(pCommandQueue), log::fmt::nv_async_frame_marker_params(pSetAsyncFrameMarkerParams));

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pCommandQueue || !pSetAsyncFrameMarkerParams)
        return InvalidPointer(n);

    if (pSetAsyncFrameMarkerParams->version != NV_LATENCY_MARKER_PARAMS_VER1)
        return IncompatibleStructVersion(n, pSetAsyncFrameMarkerParams->version);

    if (env::needsUnsupportedLowLatencyDevice())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto lowLatencyDevice = NvapiD3dLowLatencyDevice::GetOrCreate(pCommandQueue);
    if (!lowLatencyDevice || !lowLatencyDevice->SupportsLowLatency())
        return NoImplementation(n, alreadyLoggedNoImplementation);

    auto markerType = NvapiD3dLowLatencyDevice::ToMarkerType(pSetAsyncFrameMarkerParams->markerType);
    if (!markerType.has_value()) {
        // Silently drop unsupported marker types
        if (!std::exchange(alreadyLoggedMarkerTypeNotSupported, true))
            log::info(str::format("Not supported NV_LATENCY_MARKER_TYPE: ", pSetAsyncFrameMarkerParams->markerType));

        return Ok(n, alreadyLoggedOk);
    }

    switch (lowLatencyDevice->SetLatencyMarker(pSetAsyncFrameMarkerParams->frameID, markerType.value())) {
        case S_OK:
            return Ok(n, alreadyLoggedOk);
        case E_NOTIMPL:
            return NoImplementation(n, alreadyLoggedNoImplementation);
        default:
            return Error(n, alreadyLoggedError);
    }
}
