/*
 * SPDX-FileCopyrightText: Copyright (c) 2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#include "nvofapi_entrypoints.h"
#include "nvofapi_globals.h"
#include "nvofapi/nvofapi_image.h"
#include "nvofapi/nvofapi_d3d12_instance.h"
#include "util/util_env.h"
#include "util/util_log.h"
#include "util/util_string.h"
#include "util/util_statuscode.h"
#include "../version.h"
#include "../config.h"

static auto initializationMutex = std::mutex{};

using namespace dxvk;

// D3D12 entrypoints
NVOFAPI_FUNCTION CreateOpticalFlowD3D12(ID3D12Device* pD3D12Device, NvOFHandle* hOFInstance) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Pointer{pD3D12Device}, log::fmt::Pointer{hOFInstance});

    std::scoped_lock lock(initializationMutex);
    if (resourceFactory == nullptr)
        resourceFactory = std::make_unique<ResourceFactory>();

    NvOFInstanceD3D12* nvOF = nullptr;
    try {
        nvOF = new NvOFInstanceD3D12(*resourceFactory, pD3D12Device);
    } catch (std::exception const& e) {
        log::info("CreateOpticalFlowD3D12 exception, {}", e.what());
        return ErrorGeneric(n);
    }

    if (!nvOF->Initialize()) {
        delete nvOF;
        return ErrorGeneric(n);
    }

    *hOFInstance = reinterpret_cast<NvOFHandle>(nvOF);
    return Success(n);
}

NVOFAPI_FUNCTION GetSurfaceFormatCountD3D12(NvOFHandle hOf, const NV_OF_BUFFER_USAGE bufferUsage, const NV_OF_MODE ofMode, uint32_t* const pCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hOf}, static_cast<int>(bufferUsage), static_cast<int>(ofMode), log::fmt::Pointer{pCount});

    *pCount = 1;
    return Success(n);
}

NVOFAPI_FUNCTION GetSurfaceFormatD3D12(NvOFHandle hOf, const NV_OF_BUFFER_USAGE bufferUsage, const NV_OF_MODE ofMode, DXGI_FORMAT* const pFormat) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hOf}, static_cast<int>(bufferUsage), static_cast<int>(ofMode), log::fmt::Pointer{pFormat});

    if (bufferUsage == NV_OF_BUFFER_USAGE_INPUT)
        *pFormat = DXGI_FORMAT_R8_UNORM;
    else
        *pFormat = DXGI_FORMAT_R16G16_SINT;
    return Success(n);
}

NVOFAPI_FUNCTION RegisterResourceD3D12(NvOFHandle hOf, NV_OF_REGISTER_RESOURCE_PARAMS_D3D12* registerParams) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hOf}, log::fmt::Pointer{registerParams});

    auto nvOF = reinterpret_cast<NvOFInstanceD3D12*>(hOf);

    nvOF->RegisterBuffer(registerParams);
    return Success(n);
}

NVOFAPI_FUNCTION UnregisterResourceD3D12(NV_OF_UNREGISTER_RESOURCE_PARAMS_D3D12* registerParams) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{registerParams});

    auto nvRes = reinterpret_cast<NvOFImage*>(registerParams->hOFGpuBuffer);
    delete nvRes;
    return Success(n);
}

NVOFAPI_FUNCTION ExecuteD3D12(NvOFHandle hOf, const NV_OF_EXECUTE_INPUT_PARAMS_D3D12* executeInParams, NV_OF_EXECUTE_OUTPUT_PARAMS_D3D12* executeOutParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hOf}, log::fmt::Pointer{executeInParams}, log::fmt::Pointer{executeOutParams});

    auto nvOF = reinterpret_cast<NvOFInstanceD3D12*>(hOf);

    nvOF->Execute(executeInParams, executeOutParams);
    return Success(n, alreadyLoggedOk);
}

// ETBLs
NVOFAPI_FUNCTION NvOFAPICreateInstanceD3D12(uint32_t apiVer, NV_OF_D3D12_API_FUNCTION_LIST* functionList) {
    uint32_t apiVerMajor = (apiVer & 0xfffffff0) >> 4;
    uint32_t apiVerMinor = (apiVer & 0xf);
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", apiVer, log::fmt::Pointer{functionList});

    if (log::enabled())
        log::info("DXVK-NVAPI {} NVOFAPI/D3D12 {} {} {} {} ({})",
            DXVK_NVAPI_VERSION,
            DXVK_NVAPI_BUILD_COMPILER,
            DXVK_NVAPI_BUILD_COMPILER_VERSION,
            DXVK_NVAPI_BUILD_TARGET,
            DXVK_NVAPI_BUILD_TYPE,
            env::getExecutableName());
    log::info("OFAPI Client Version: {}.{}", apiVerMajor, apiVerMinor);

    if (apiVerMajor != 5)
        return InvalidVersion(n);

    functionList->nvCreateOpticalFlowD3D12 = CreateOpticalFlowD3D12;
    functionList->nvOFInit = OFSessionInit;
    functionList->nvOFGetSurfaceFormatCountD3D12 = GetSurfaceFormatCountD3D12;
    functionList->nvOFGetSurfaceFormatD3D12 = GetSurfaceFormatD3D12;
    functionList->nvOFRegisterResourceD3D12 = RegisterResourceD3D12;
    functionList->nvOFUnregisterResourceD3D12 = UnregisterResourceD3D12;
    functionList->nvOFExecuteD3D12 = ExecuteD3D12;
    functionList->nvOFDestroy = OFSessionDestroy;
    functionList->nvOFGetLastError = OFSessionGetLastError;
    functionList->nvOFGetCaps = OFSessionGetCaps;

    return Success(n);
}
