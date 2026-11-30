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
#include "nvofapi/nvofapi_vk_instance.h"
#include "util/util_env.h"
#include "util/util_log.h"
#include "util/util_string.h"
#include "util/util_statuscode.h"
#include "../version.h"
#include "../config.h"

static auto initializationMutex = std::mutex{};

using namespace dxvk;

// VK entrypoints
NVOFAPI_FUNCTION CreateOpticalFlowVk(VkInstance vkInstance, VkPhysicalDevice vkPhysicalDevice, VkDevice vkDevice, NvOFHandle* hOFInstance) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{vkInstance}, log::fmt::Handle{vkPhysicalDevice}, log::fmt::Handle{vkDevice}, log::fmt::Pointer{hOFInstance});

    std::scoped_lock lock(initializationMutex);
    if (resourceFactory == nullptr)
        resourceFactory = std::make_unique<ResourceFactory>();

    auto nvOF = new NvOFInstanceVk(*resourceFactory, vkInstance, vkPhysicalDevice, vkDevice);

    if (!nvOF->Initialize()) {
        delete nvOF;
        return ErrorGeneric(n);
    }

    *hOFInstance = reinterpret_cast<NvOFHandle>(nvOF);
    return Success(n);
}

NVOFAPI_FUNCTION GetSurfaceFormatCountVk(NvOFHandle hOf, const NV_OF_BUFFER_USAGE bufferUsage, const NV_OF_MODE ofMode, uint32_t* const pCount) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hOf}, static_cast<int>(bufferUsage), static_cast<int>(ofMode), log::fmt::Pointer{pCount});

    return ErrorGeneric(n);
}

NVOFAPI_FUNCTION GetSurfaceFormatVk(NvOFHandle hOf, const NV_OF_BUFFER_USAGE bufferUsage, const NV_OF_MODE ofMode, VkFormat* const pFormat) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hOf}, static_cast<int>(bufferUsage), static_cast<int>(ofMode), log::fmt::Pointer{pFormat});

    return ErrorGeneric(n);
}

NVOFAPI_FUNCTION RegisterResourceVk(NvOFHandle hOf, NV_OF_REGISTER_RESOURCE_PARAMS_VK* registerParams) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hOf}, log::fmt::Pointer{registerParams});

    auto nvOF = reinterpret_cast<NvOFInstanceVk*>(hOf);
    nvOF->RegisterBuffer(registerParams);
    return Success(n);
}

NVOFAPI_FUNCTION UnregisterResourceVk(NV_OF_UNREGISTER_RESOURCE_PARAMS_VK* registerParams) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{registerParams});

    auto nvRes = reinterpret_cast<NvOFImage*>(registerParams->hOFGpuBuffer);
    delete nvRes;
    return ErrorGeneric(n);
}

NVOFAPI_FUNCTION ExecuteVk(NvOFHandle hOf, const NV_OF_EXECUTE_INPUT_PARAMS_VK* executeInParams, NV_OF_EXECUTE_OUTPUT_PARAMS_VK* executeOutParams) {
    static constexpr auto n = FUNC;
    thread_local bool alreadyLoggedOk = false;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hOf}, log::fmt::Pointer{executeInParams}, log::fmt::Pointer{executeOutParams});

    auto nvOF = reinterpret_cast<NvOFInstanceVk*>(hOf);

    if (nvOF->Execute(executeInParams, executeOutParams))
        return Success(n, alreadyLoggedOk);

    return ErrorGeneric(n);
}

NVOFAPI_CREATE_INSTANCE NvOFAPICreateInstanceVk(uint32_t apiVer, NV_OF_VK_API_FUNCTION_LIST* functionList) {
    uint32_t apiVerMajor = (apiVer & 0xfffffff0) >> 4;
    uint32_t apiVerMinor = (apiVer & 0xf);
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", apiVer, log::fmt::Pointer{functionList});

    if (log::enabled())
        log::info("DXVK-NVAPI {} NVOFAPI/VK {} {} {} {} ({})",
            DXVK_NVAPI_VERSION,
            DXVK_NVAPI_BUILD_COMPILER,
            DXVK_NVAPI_BUILD_COMPILER_VERSION,
            DXVK_NVAPI_BUILD_TARGET,
            DXVK_NVAPI_BUILD_TYPE,
            env::getExecutableName());

    log::info("OFAPI Client Version: {}.{}", apiVerMajor, apiVerMinor);

    if (apiVerMajor != 5)
        return InvalidVersion(n);

    functionList->nvCreateOpticalFlowVk = CreateOpticalFlowVk;
    functionList->nvOFInit = OFSessionInit;
    functionList->nvOFGetSurfaceFormatCountVk = GetSurfaceFormatCountVk;
    functionList->nvOFGetSurfaceFormatVk = GetSurfaceFormatVk;
    functionList->nvOFRegisterResourceVk = RegisterResourceVk;
    functionList->nvOFUnregisterResourceVk = UnregisterResourceVk;
    functionList->nvOFExecuteVk = ExecuteVk;
    functionList->nvOFDestroy = OFSessionDestroy;
    functionList->nvOFGetLastError = OFSessionGetLastError;
    functionList->nvOFGetCaps = OFSessionGetCaps;

    return Success(n);
}
