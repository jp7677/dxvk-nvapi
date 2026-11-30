#include "nvapi_private.h"
#include "nvapi_globals.h"
#include "util/util_statuscode.h"
#include "util/util_error.h"
#include "util/util_string.h"
#include "util/util_env.h"
#include "util/util_log.h"
#include "util/util_ngx_debug.h"
#include "../version.h"
#include "../config.h"

static auto initializationMutex = std::mutex{};

using namespace dxvk;

NVAPI_FUNCTION NvAPI_EnumLogicalGPUs(NvLogicalGpuHandle nvGPUHandle[NVAPI_MAX_LOGICAL_GPUS], NvU32* pGpuCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{nvGPUHandle}, log::fmt::Pointer{pGpuCount});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!nvGPUHandle || !pGpuCount)
        return InvalidArgument(n);

    for (auto i = 0U; i < nvapiAdapterRegistry->GetAdapterCount(); i++)
        nvGPUHandle[i] = reinterpret_cast<NvLogicalGpuHandle>(nvapiAdapterRegistry->GetAdapter(i));

    *pGpuCount = nvapiAdapterRegistry->GetAdapterCount();

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_EnumPhysicalGPUs(NvPhysicalGpuHandle nvGPUHandle[NVAPI_MAX_PHYSICAL_GPUS], NvU32* pGpuCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{nvGPUHandle}, log::fmt::Pointer{pGpuCount});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!nvGPUHandle || !pGpuCount)
        return InvalidArgument(n);

    for (auto i = 0U; i < nvapiAdapterRegistry->GetAdapterCount(); i++)
        nvGPUHandle[i] = reinterpret_cast<NvPhysicalGpuHandle>(nvapiAdapterRegistry->GetAdapter(i));

    *pGpuCount = nvapiAdapterRegistry->GetAdapterCount();

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_EnumTCCPhysicalGPUs(NvPhysicalGpuHandle nvGPUHandle[NVAPI_MAX_PHYSICAL_GPUS], NvU32* pGpuCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{nvGPUHandle}, log::fmt::Pointer{pGpuCount});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!nvGPUHandle || !pGpuCount)
        return InvalidArgument(n);

    // There is no TCC mode on Linux, see https://forums.developer.nvidia.com/t/gpudirect-is-tcc-mode-a-requirement/79248
    // TCC can be queried on Windows using NVML by using https://docs.nvidia.com/deploy/nvml-api/group__nvmlDeviceQueries.html#group__nvmlDeviceQueries_1g6ad5e9e80313f958515b36acd1cb27b7
    // But we assume that no sane person would use this NVAPI implementation on Windows with GPUs in TCC mode.
    // Please open an issue if otherwise.
    *pGpuCount = 0;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetGPUIDfromPhysicalGPU(NvPhysicalGpuHandle hPhysicalGpu, NvU32* pGpuId) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hPhysicalGpu}, log::fmt::Pointer{pGpuId});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pGpuId)
        return InvalidArgument(n);

    auto adapter = reinterpret_cast<NvapiAdapter*>(hPhysicalGpu);
    if (!nvapiAdapterRegistry->IsAdapter(adapter))
        return ExpectedPhysicalGpuHandle(n);

    // The GPU ID seems to be the same as Board ID
    *pGpuId = adapter->GetBoardId();

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetPhysicalGPUFromGPUID(NvU32 gpuId, NvPhysicalGpuHandle* hPhysicalGpu) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", gpuId, log::fmt::Pointer{hPhysicalGpu});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!hPhysicalGpu)
        return InvalidArgument(n);

    NvapiAdapter* adapter = nullptr;
    for (auto i = 0U; i < nvapiAdapterRegistry->GetAdapterCount(); i++)
        if (nvapiAdapterRegistry->GetAdapter(i)->GetBoardId() == gpuId)
            adapter = nvapiAdapterRegistry->GetAdapter(i);

    if (!adapter)
        return InvalidArgument(n);

    *hPhysicalGpu = reinterpret_cast<NvPhysicalGpuHandle>(adapter);

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetDisplayDriverVersion(NvDisplayHandle hNvDisplay, NV_DISPLAY_DRIVER_VERSION* pVersion) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hNvDisplay}, log::fmt::Pointer{pVersion});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pVersion) // Ignore hNvDisplay
        return InvalidArgument(n);

    if (pVersion->version != NV_DISPLAY_DRIVER_VERSION_VER)
        return IncompatibleStructVersion(n, pVersion->version);

    // Ignore hNvDisplay and query the first adapter
    auto adapter = nvapiAdapterRegistry->GetFirstAdapter();
    pVersion->drvVersion = adapter->GetDriverVersion();
    pVersion->bldChangeListNum = 0;
    str::tonvss(pVersion->szBuildBranchString, std::format("r{}_{}", NVAPI_SDK_VERSION, DXVK_NVAPI_VERSION));
    str::tonvss(pVersion->szAdapterString, adapter->GetDeviceName());

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetLogicalGPUFromPhysicalGPU(NvPhysicalGpuHandle hPhysicalGPU, NvLogicalGpuHandle* pLogicalGPU) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hPhysicalGPU}, log::fmt::Pointer{pLogicalGPU});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pLogicalGPU)
        return InvalidArgument(n);

    auto adapter = reinterpret_cast<NvapiAdapter*>(hPhysicalGPU);
    if (!nvapiAdapterRegistry->IsAdapter(adapter))
        return ExpectedPhysicalGpuHandle(n);

    *pLogicalGPU = reinterpret_cast<NvLogicalGpuHandle>(adapter);

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetLogicalGPUFromDisplay(NvDisplayHandle hNvDisp, NvLogicalGpuHandle* pLogicalGPU) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hNvDisp}, log::fmt::Pointer{pLogicalGPU});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pLogicalGPU)
        return InvalidArgument(n);

    auto output = reinterpret_cast<NvapiOutput*>(hNvDisp);
    if (!nvapiAdapterRegistry->IsOutput(output))
        return ExpectedDisplayHandle(n);

    *pLogicalGPU = reinterpret_cast<NvLogicalGpuHandle>(output->GetParent());

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetPhysicalGPUsFromLogicalGPU(NvLogicalGpuHandle hLogicalGPU, NvPhysicalGpuHandle hPhysicalGPU[NVAPI_MAX_PHYSICAL_GPUS], NvU32* pGpuCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hLogicalGPU}, log::fmt::Pointer{hPhysicalGPU}, log::fmt::Pointer{pGpuCount});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!hPhysicalGPU || !pGpuCount)
        return InvalidArgument(n);

    auto adapter = reinterpret_cast<NvapiAdapter*>(hLogicalGPU);
    if (!nvapiAdapterRegistry->IsAdapter(adapter))
        return ExpectedLogicalGpuHandle(n);

    hPhysicalGPU[0] = reinterpret_cast<NvPhysicalGpuHandle>(adapter);
    *pGpuCount = 1;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetPhysicalGPUsFromDisplay(NvDisplayHandle hNvDisp, NvPhysicalGpuHandle nvGPUHandle[NVAPI_MAX_PHYSICAL_GPUS], NvU32* pGpuCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hNvDisp}, log::fmt::Pointer{nvGPUHandle}, log::fmt::Pointer{pGpuCount});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!nvGPUHandle || !pGpuCount)
        return InvalidArgument(n);

    auto output = reinterpret_cast<NvapiOutput*>(hNvDisp);
    if (!nvapiAdapterRegistry->IsOutput(output))
        return ExpectedDisplayHandle(n);

    nvGPUHandle[0] = reinterpret_cast<NvPhysicalGpuHandle>(output->GetParent());
    *pGpuCount = 1;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_EnumNvidiaDisplayHandle(NvU32 thisEnum, NvDisplayHandle* pNvDispHandle) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", thisEnum, log::fmt::Pointer{pNvDispHandle});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!pNvDispHandle)
        return InvalidArgument(n);

    auto output = nvapiAdapterRegistry->GetOutput(thisEnum);
    if (!output)
        return EndEnumeration(n, "{}", thisEnum);

    *pNvDispHandle = reinterpret_cast<NvDisplayHandle>(output);

    return Ok(n, "{}", thisEnum);
}

NVAPI_FUNCTION NvAPI_EnumNvidiaUnAttachedDisplayHandle(NvU32 thisEnum, NvUnAttachedDisplayHandle* pNvUnAttachedDispHandle) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", thisEnum, log::fmt::Pointer{pNvUnAttachedDispHandle});

    // DXVK does not know about unattached displays
    return EndEnumeration(n, "{}", thisEnum);
}

NVAPI_FUNCTION NvAPI_GetAssociatedNvidiaDisplayName(NvDisplayHandle NvDispHandle, NvAPI_ShortString szDisplayName) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{NvDispHandle}, log::fmt::Pointer{szDisplayName});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!szDisplayName)
        return InvalidArgument(n);

    auto output = reinterpret_cast<NvapiOutput*>(NvDispHandle);
    if (!nvapiAdapterRegistry->IsOutput(output))
        return ExpectedDisplayHandle(n);

    str::tonvss(szDisplayName, output->GetDeviceName());

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetAssociatedNvidiaDisplayHandle(const char* szDisplayName, NvDisplayHandle* pNvDispHandle) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{szDisplayName}, log::fmt::Pointer{pNvDispHandle});

    if (!nvapiAdapterRegistry)
        return ApiNotInitialized(n);

    if (!szDisplayName || !pNvDispHandle)
        return InvalidArgument(n);

    auto output = nvapiAdapterRegistry->FindOutput(szDisplayName);
    if (!output)
        return NvidiaDeviceNotFound(n);

    *pNvDispHandle = reinterpret_cast<NvDisplayHandle>(output);

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetInterfaceVersionString(NvAPI_ShortString szDesc) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{szDesc});

    if (!szDesc)
        return InvalidArgument(n);

    // This is used in the field to detect DXVK-NVAPI, not a good idea to change it
    str::tonvss(szDesc, "NVAPI Open Source Interface (DXVK-NVAPI)");

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_GetErrorMessage(NvAPI_Status nr, NvAPI_ShortString szDesc) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", static_cast<int>(nr), log::fmt::Pointer{szDesc});

    if (!szDesc)
        return InvalidArgument(n);

    auto error = fromErrorNr(nr);
    str::tonvss(szDesc, error);

    return Ok(n, "{}/{}", static_cast<int>(nr), error);
}

NVAPI_FUNCTION NvAPI_Unload() {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n);

    std::scoped_lock lock(initializationMutex);

    if (initializationCount == 0)
        return ApiNotInitialized(n);

    if (--initializationCount == 0)
        nvapiAdapterRegistry.reset();

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_Initialize() {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n);

    std::scoped_lock lock(initializationMutex);

    if (++initializationCount > 1)
        return Ok(n);

    if (log::enabled())
        log::info("DXVK-NVAPI {} NVAPI {} {} {} {} ({})",
            DXVK_NVAPI_VERSION,
            DXVK_NVAPI_BUILD_COMPILER,
            DXVK_NVAPI_BUILD_COMPILER_VERSION,
            DXVK_NVAPI_BUILD_TARGET,
            DXVK_NVAPI_BUILD_TYPE,
            env::getExecutableName());

    if (!resourceFactory)
        resourceFactory = std::make_unique<NvapiResourceFactory>();

    auto registry = std::make_unique<NvapiAdapterRegistry>(*resourceFactory);
    if (!registry->Initialize()) {
        --initializationCount;
        return NvidiaDeviceNotFound(n);
    }
    nvapiAdapterRegistry = std::move(registry);

#if _WIN64
    SetNgxDebugOptions(); // NGX is 64-bit only
#endif

    return Ok(n);
}
