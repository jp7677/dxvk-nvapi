#pragma once

#include "../../src/nvapi_private.h"
#include "../../src/shared/vk.h"

using namespace trompeloeil;

struct ConfigureProps {
    VkPhysicalDeviceProperties* props;
    VkPhysicalDeviceIDProperties* idProps;
    VkPhysicalDevicePCIBusInfoPropertiesEXT* pciBusInfoProps;
    VkPhysicalDeviceDriverPropertiesKHR* driverProps;
    VkPhysicalDeviceFragmentShadingRatePropertiesKHR* fragmentShadingRateProps;
    VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR* computeShaderDerivativesProps;
    VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV* rayTracingInvocationReorderProps;
    VkPhysicalDeviceOpticalFlowPropertiesNV* opticalFlowProps;
};

class VkDeviceMock {
    MAKE_MOCK4(vkCreateSemaphore, VkResult(VkDevice, const VkSemaphoreCreateInfo*, const VkAllocationCallbacks*, VkSemaphore*));
    MAKE_MOCK3(vkDestroySemaphore, void(VkDevice, VkSemaphore, const VkAllocationCallbacks*));
    MAKE_MOCK2(vkSignalSemaphore, VkResult(VkDevice, const VkSemaphoreSignalInfo*));
    MAKE_MOCK4(vkSetLatencySleepModeLegacyNV, void(VkDevice, VkBool32, VkBool32, uint32_t));
    MAKE_MOCK3(vkLatencySleepLegacyNV, void(VkDevice, VkSemaphore, uint64_t));
    MAKE_MOCK2(vkGetLatencyTimingsLegacyNV, void(VkDevice, void*));
    MAKE_MOCK3(vkSetLatencyMarkerLegacyNV, void(VkDevice, uint64_t, uint32_t));
    MAKE_MOCK2(vkGetSleepStatusLegacyNV, void(VkDevice, VkBool32*));
    MAKE_MOCK1(vkShutdownLatencyDeviceLegacyNV, void(VkDevice));
    MAKE_MOCK3(vkSetLatencySleepModeNV, VkResult(VkDevice, VkSwapchainKHR, const VkLatencySleepModeInfoNV*));
    MAKE_MOCK3(vkLatencySleepNV, VkResult(VkDevice, VkSwapchainKHR, const VkLatencySleepInfoNV*));
    MAKE_MOCK3(vkGetLatencyTimingsNV, void(VkDevice, VkSwapchainKHR, VkGetLatencyMarkerInfoNV*));
    MAKE_MOCK3(vkSetLatencyMarkerNV, void(VkDevice, VkSwapchainKHR, const VkSetLatencyMarkerInfoNV*));
    MAKE_MOCK4(vkGetDeviceQueue, void(VkDevice, uint32_t, uint32_t, VkQueue*));
    MAKE_MOCK4(vkCreateCommandPool, VkResult(VkDevice, const VkCommandPoolCreateInfo*, const VkAllocationCallbacks*, VkCommandPool*));
    MAKE_MOCK3(vkDestroyCommandPool, void(VkDevice, VkCommandPool, const VkAllocationCallbacks*));
    MAKE_MOCK3(vkAllocateCommandBuffers, VkResult(VkDevice, const VkCommandBufferAllocateInfo*, VkCommandBuffer*));
    MAKE_MOCK4(vkCreateOpticalFlowSessionNV, VkResult(VkDevice, const VkOpticalFlowSessionCreateInfoNV*, const VkAllocationCallbacks*, VkOpticalFlowSessionNV*));
    MAKE_MOCK3(vkDestroyOpticalFlowSessionNV, void(VkDevice, VkOpticalFlowSessionNV, const VkAllocationCallbacks*));
    MAKE_MOCK5(vkBindOpticalFlowSessionImageNV, VkResult(VkDevice, VkOpticalFlowSessionNV, VkOpticalFlowSessionBindingPointNV, VkImageView, VkImageLayout));

    static VkResult CreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkCreateSemaphore(device, pCreateInfo, pAllocator, pSemaphore);
    }
    static void DestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator) {
        reinterpret_cast<VkDeviceMock*>(device)->vkDestroySemaphore(device, semaphore, pAllocator);
    }
    static VkResult SignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkSignalSemaphore(device, pSignalInfo);
    }
    static void SetLatencySleepModeLegacyNV(VkDevice device, VkBool32 lowLatencyMode, VkBool32 lowLatencyBoost, uint32_t minimumIntervalUs) {
        reinterpret_cast<VkDeviceMock*>(device)->vkSetLatencySleepModeLegacyNV(device, lowLatencyMode, lowLatencyBoost, minimumIntervalUs);
    }
    static void LatencySleepLegacyNV(VkDevice device, VkSemaphore signalSemaphore, uint64_t value) {
        reinterpret_cast<VkDeviceMock*>(device)->vkLatencySleepLegacyNV(device, signalSemaphore, value);
    }
    static void GetLatencyTimingsLegacyNV(VkDevice device, void* pTimings) {
        reinterpret_cast<VkDeviceMock*>(device)->vkGetLatencyTimingsLegacyNV(device, pTimings);
    }
    static void SetLatencyMarkerLegacyNV(VkDevice device, uint64_t frameID, uint32_t marker) {
        reinterpret_cast<VkDeviceMock*>(device)->vkSetLatencyMarkerLegacyNV(device, frameID, marker);
    }
    static void GetSleepStatusLegacyNV(VkDevice device, VkBool32* pLowLatencyMode) {
        reinterpret_cast<VkDeviceMock*>(device)->vkGetSleepStatusLegacyNV(device, pLowLatencyMode);
    }
    static void ShutdownLatencyDeviceLegacyNV(VkDevice device) {
        reinterpret_cast<VkDeviceMock*>(device)->vkShutdownLatencyDeviceLegacyNV(device);
    }
    static VkResult SetLatencySleepModeNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepModeInfoNV* pSleepModeInfo) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkSetLatencySleepModeNV(device, swapchain, pSleepModeInfo);
    }
    static VkResult LatencySleepNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepInfoNV* pSleepInfo) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkLatencySleepNV(device, swapchain, pSleepInfo);
    }
    static void GetLatencyTimingsNV(VkDevice device, VkSwapchainKHR swapchain, VkGetLatencyMarkerInfoNV* pLatencyMarkerInfo) {
        reinterpret_cast<VkDeviceMock*>(device)->vkGetLatencyTimingsNV(device, swapchain, pLatencyMarkerInfo);
    }
    static void SetLatencyMarkerNV(VkDevice device, VkSwapchainKHR swapchain, const VkSetLatencyMarkerInfoNV* pLatencyMarkerInfo) {
        reinterpret_cast<VkDeviceMock*>(device)->vkSetLatencyMarkerNV(device, swapchain, pLatencyMarkerInfo);
    }
    static void GetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue) {
        reinterpret_cast<VkDeviceMock*>(device)->vkGetDeviceQueue(device, queueFamilyIndex, queueIndex, pQueue);
    }
    static VkResult CreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkCreateCommandPool(device, pCreateInfo, pAllocator, pCommandPool);
    }
    static void DestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator) {
        reinterpret_cast<VkDeviceMock*>(device)->vkDestroyCommandPool(device, commandPool, pAllocator);
    }
    static VkResult AllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkAllocateCommandBuffers(device, pAllocateInfo, pCommandBuffers);
    }
    static VkResult CreateOpticalFlowSessionNV(VkDevice device, const VkOpticalFlowSessionCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkOpticalFlowSessionNV* pSession) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkCreateOpticalFlowSessionNV(device, pCreateInfo, pAllocator, pSession);
    }
    static void DestroyOpticalFlowSessionNV(VkDevice device, VkOpticalFlowSessionNV session, const VkAllocationCallbacks* pAllocator) {
        reinterpret_cast<VkDeviceMock*>(device)->vkDestroyOpticalFlowSessionNV(device, session, pAllocator);
    }
    static VkResult BindOpticalFlowSessionImageNV(VkDevice device, VkOpticalFlowSessionNV session, VkOpticalFlowSessionBindingPointNV bindingPoint, VkImageView view, VkImageLayout layout) {
        return reinterpret_cast<VkDeviceMock*>(device)->vkBindOpticalFlowSessionImageNV(device, session, bindingPoint, view, layout);
    }
};

class VkPhysicalDeviceMock {
    MAKE_MOCK3(vkGetPhysicalDeviceQueueFamilyProperties, void(VkPhysicalDevice, uint32_t*, VkQueueFamilyProperties*));
    MAKE_MOCK4(vkGetPhysicalDeviceOpticalFlowImageFormatsNV, VkResult(VkPhysicalDevice, const VkOpticalFlowImageFormatInfoNV*, uint32_t*, VkOpticalFlowImageFormatPropertiesNV*));

    static void GetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties) {
        reinterpret_cast<VkPhysicalDeviceMock*>(physicalDevice)->vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
    }
    static VkResult GetPhysicalDeviceOpticalFlowImageFormatsNV(VkPhysicalDevice physicalDevice, const VkOpticalFlowImageFormatInfoNV* pOpticalFlowImageFormatInfo, uint32_t* pFormatCount, VkOpticalFlowImageFormatPropertiesNV* pImageFormatProperties) {
        return reinterpret_cast<VkPhysicalDeviceMock*>(physicalDevice)->vkGetPhysicalDeviceOpticalFlowImageFormatsNV(physicalDevice, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties);
    }
};

class VkCommandBufferMock {
    MAKE_MOCK3(vkCmdOpticalFlowExecuteNV, void(VkCommandBuffer, VkOpticalFlowSessionNV, const VkOpticalFlowExecuteInfoNV*));

    static void CmdOpticalFlowExecuteNV(VkCommandBuffer commandBuffer, VkOpticalFlowSessionNV session, const VkOpticalFlowExecuteInfoNV* pExecuteInfo) {
        reinterpret_cast<VkCommandBufferMock*>(commandBuffer)->vkCmdOpticalFlowExecuteNV(commandBuffer, session, pExecuteInfo);
    }
};

class VkQueueMock {
    MAKE_MOCK2(vkQueueNotifyOutOfBandLegacyNV, void(VkQueue, uint32_t));
    MAKE_MOCK2(vkQueueNotifyOutOfBandNV, void(VkQueue, const VkOutOfBandQueueTypeInfoNV*));

    static void QueueNotifyOutOfBandLegacyNV(VkQueue queue, uint32_t queueType) {
        reinterpret_cast<VkQueueMock*>(queue)->vkQueueNotifyOutOfBandLegacyNV(queue, queueType);
    }
    static void QueueNotifyOutOfBandNV(VkQueue queue, const VkOutOfBandQueueTypeInfoNV* pQueueTypeInfo) {
        reinterpret_cast<VkQueueMock*>(queue)->vkQueueNotifyOutOfBandNV(queue, pQueueTypeInfo);
    }
};

class VkMock final : public mock_interface<dxvk::Vk> {
    IMPLEMENT_CONST_MOCK0(IsAvailable);
    IMPLEMENT_CONST_MOCK2(GetInstanceProcAddr);
    IMPLEMENT_CONST_MOCK2(GetDeviceProcAddr);
    IMPLEMENT_CONST_MOCK2(GetDeviceExtensions);
    IMPLEMENT_CONST_MOCK3(GetPhysicalDeviceProperties2);

    [[nodiscard]] static std::array<std::unique_ptr<expectation>, 2> ConfigureDefaultPFN(VkMock& mock) {
        return {
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkCreateSemaphore"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::CreateSemaphore)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkDestroySemaphore"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::DestroySemaphore))};
    }

    [[nodiscard]] static std::array<std::unique_ptr<expectation>, 2> ConfigureSignalSemaphorePFN(VkMock& mock, bool khr) {
        return {
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSignalSemaphore"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(khr ? nullptr : VkDeviceMock::SignalSemaphore)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSignalSemaphoreKHR"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(khr ? VkDeviceMock::SignalSemaphore : nullptr))};
    }

    [[nodiscard]] static std::array<std::unique_ptr<expectation>, 8> ConfigureLLLegacyPFN(VkMock& mock) {
        return {
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSignalSemaphore"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SignalSemaphore)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencySleepModeLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SetLatencySleepModeLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkLatencySleepLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::LatencySleepLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetLatencyTimingsLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::GetLatencyTimingsLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencyMarkerLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SetLatencyMarkerLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkQueueNotifyOutOfBandLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkQueueMock::QueueNotifyOutOfBandLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetSleepStatusLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::GetSleepStatusLegacyNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkShutdownLatencyDeviceLegacyNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::ShutdownLatencyDeviceLegacyNV))};
    }

    [[nodiscard]] static std::array<std::unique_ptr<expectation>, 13> ConfigureLL2PFN(VkMock& mock) {
        return {
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSignalSemaphore"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SignalSemaphore)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencySleepModeLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkLatencySleepLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetLatencyTimingsLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencyMarkerLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkQueueNotifyOutOfBandLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetSleepStatusLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkShutdownLatencyDeviceLegacyNV"))))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencySleepModeNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SetLatencySleepModeNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkLatencySleepNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::LatencySleepNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetLatencyTimingsNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::GetLatencyTimingsNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkSetLatencyMarkerNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::SetLatencyMarkerNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkQueueNotifyOutOfBandNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkQueueMock::QueueNotifyOutOfBandNV))};
    }

    [[nodiscard]] static std::array<std::unique_ptr<expectation>, 11> ConfigureOpticalFlowPFN(VkMock& mock) {
        return {
            NAMED_ALLOW_CALL(mock, GetInstanceProcAddr(_, eq(std::string_view("vkGetPhysicalDeviceQueueFamilyProperties"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkPhysicalDeviceMock::GetPhysicalDeviceQueueFamilyProperties)),
            NAMED_ALLOW_CALL(mock, GetInstanceProcAddr(_, eq(std::string_view("vkGetPhysicalDeviceOpticalFlowImageFormatsNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkPhysicalDeviceMock::GetPhysicalDeviceOpticalFlowImageFormatsNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, _))
                .RETURN(nullptr),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkGetDeviceQueue"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::GetDeviceQueue)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkCreateCommandPool"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::CreateCommandPool)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkDestroyCommandPool"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::DestroyCommandPool)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkAllocateCommandBuffers"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::AllocateCommandBuffers)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkCreateOpticalFlowSessionNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::CreateOpticalFlowSessionNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkDestroyOpticalFlowSessionNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::DestroyOpticalFlowSessionNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkBindOpticalFlowSessionImageNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkDeviceMock::BindOpticalFlowSessionImageNV)),
            NAMED_ALLOW_CALL(mock, GetDeviceProcAddr(_, eq(std::string_view("vkCmdOpticalFlowExecuteNV"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkCommandBufferMock::CmdOpticalFlowExecuteNV))};
    }

    static void ConfigureGetPhysicalDeviceProperties2(
        VkPhysicalDeviceProperties2* props,
        std::function<void(ConfigureProps)> configure) { // NOLINT(performance-unnecessary-value-param)
        auto vkProps = ConfigureProps{
            .props = &props->properties,
            .idProps = nullptr,
            .pciBusInfoProps = nullptr,
            .driverProps = nullptr,
            .fragmentShadingRateProps = nullptr,
            .computeShaderDerivativesProps = nullptr,
            .rayTracingInvocationReorderProps = nullptr,
            .opticalFlowProps = nullptr};

        auto next = reinterpret_cast<VkBaseOutStructure*>(props);
        while (next != nullptr) {
            switch (next->sType) {
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES: {
                    vkProps.idProps = reinterpret_cast<VkPhysicalDeviceIDProperties*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT: {
                    vkProps.pciBusInfoProps = reinterpret_cast<VkPhysicalDevicePCIBusInfoPropertiesEXT*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES_KHR: {
                    vkProps.driverProps = reinterpret_cast<VkPhysicalDeviceDriverPropertiesKHR*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR: {
                    vkProps.fragmentShadingRateProps = reinterpret_cast<VkPhysicalDeviceFragmentShadingRatePropertiesKHR*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_PROPERTIES_KHR: {
                    vkProps.computeShaderDerivativesProps = reinterpret_cast<VkPhysicalDeviceComputeShaderDerivativesPropertiesKHR*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_PROPERTIES_NV: {
                    vkProps.rayTracingInvocationReorderProps = reinterpret_cast<VkPhysicalDeviceRayTracingInvocationReorderPropertiesNV*>(next);
                    break;
                }
                case VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_OPTICAL_FLOW_PROPERTIES_NV: {
                    vkProps.opticalFlowProps = reinterpret_cast<VkPhysicalDeviceOpticalFlowPropertiesNV*>(next);
                    break;
                }
                default:
                    break;
            }

            next = next->pNext;
        }

        configure(vkProps);
    }
};
