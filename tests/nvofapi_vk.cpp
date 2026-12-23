#include "nvofapi_tests_private.h"
#include "nvofapi/mock_factory.h"

using namespace trompeloeil;

TEST_CASE("Vk methods succeed", "[.vk]") {

    SECTION("CreateInstanceVk fails to initialize with major version other than 5") {
        NV_OF_VK_API_FUNCTION_LIST functionList{};
        REQUIRE(NvOFAPICreateInstanceVk(0, &functionList) == NV_OF_ERR_INVALID_VERSION);
    }

    SECTION("CreateInstanceVk initializes") {
        auto vk = std::make_unique<VkMock>();
        auto vkDevice = std::make_unique<VkDeviceMock>();

        NV_OF_VK_API_FUNCTION_LIST functionList{};
        REQUIRE(NvOFAPICreateInstanceVk(80, &functionList) == NV_OF_SUCCESS);

        SECTION("CreateInstanceVk fails to initialize when Vulkan is not available") {
            ALLOW_CALL(*vk, IsAvailable()).RETURN(false);
            FORBID_CALL(*vk, GetInstanceProcAddr(_, _));
            FORBID_CALL(*vk, GetDeviceProcAddr(_, _));

            resourceFactory = std::make_unique<MockFactory>(std::move(vk));

            VkInstance vkInstance{};
            VkPhysicalDevice vkPhysicalDevice{};
            NvOFHandle hOFInstance;
            REQUIRE(functionList.nvCreateOpticalFlowVk(vkInstance, vkPhysicalDevice, reinterpret_cast<VkDevice>(vkDevice.get()), &hOFInstance) == NV_OF_ERR_GENERIC);
        }

        SECTION("CreateInstanceVk fails to initialize without VK_NV_optical_flow") {
            ALLOW_CALL(*vk, IsAvailable()).RETURN(false);
            ALLOW_CALL(*vk, GetInstanceProcAddr(_, eq(std::string_view("vkGetPhysicalDeviceQueueFamilyProperties"))))
                .RETURN(reinterpret_cast<PFN_vkVoidFunction>(VkPhysicalDeviceMock::GetPhysicalDeviceQueueFamilyProperties));
            ALLOW_CALL(*vk, GetDeviceProcAddr(_, _))
                .RETURN(nullptr);

            resourceFactory = std::make_unique<MockFactory>(std::move(vk));

            VkInstance vkInstance{};
            VkPhysicalDevice vkPhysicalDevice{};
            NvOFHandle hOFInstance;
            REQUIRE(functionList.nvCreateOpticalFlowVk(vkInstance, vkPhysicalDevice, reinterpret_cast<VkDevice>(vkDevice.get()), &hOFInstance) == NV_OF_ERR_GENERIC);
        }

        SECTION("CreateInstanceVk succeeds") {
            auto vkPhysicalDevice = std::make_unique<VkPhysicalDeviceMock>();

            auto e = VkMock::ConfigureOpticalFlowPFN(*vk);
            ALLOW_CALL(*vk, IsAvailable()).RETURN(true);
            ALLOW_CALL(*vk, GetPhysicalDeviceProperties2(_, _, _))
                .SIDE_EFFECT(
                    VkMock::ConfigureGetPhysicalDeviceProperties2(_3,
                        [](auto vkProps) {
                            vkProps.opticalFlowProps->supportedOutputGridSizes = VK_OPTICAL_FLOW_GRID_SIZE_1X1_BIT_NV | VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV | VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV;
                            vkProps.opticalFlowProps->supportedHintGridSizes = VK_OPTICAL_FLOW_GRID_SIZE_4X4_BIT_NV | VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV;
                            vkProps.opticalFlowProps->hintSupported = VK_TRUE;
                            vkProps.opticalFlowProps->costSupported = VK_TRUE;
                            vkProps.opticalFlowProps->bidirectionalFlowSupported = VK_TRUE;
                            vkProps.opticalFlowProps->globalFlowSupported = VK_TRUE;
                            vkProps.opticalFlowProps->minWidth = 32;
                            vkProps.opticalFlowProps->minHeight = 16;
                            vkProps.opticalFlowProps->maxWidth = 8192;
                            vkProps.opticalFlowProps->maxHeight = 4096;
                            vkProps.opticalFlowProps->maxNumRegionsOfInterest = 4;
                        }));

            ALLOW_CALL(*vkPhysicalDevice, vkGetPhysicalDeviceQueueFamilyProperties(_, _, nullptr))
                .SIDE_EFFECT(*_2 = 1);
            ALLOW_CALL(*vkPhysicalDevice, vkGetPhysicalDeviceQueueFamilyProperties(_, _, ne(nullptr)))
                .SIDE_EFFECT(_3[0].queueFlags = VK_QUEUE_OPTICAL_FLOW_BIT_NV);

            ALLOW_CALL(*vkDevice, vkGetDeviceQueue(_, 0U, 0U, _));
            ALLOW_CALL(*vkDevice, vkCreateCommandPool(_, _, _, _)).RETURN(VK_SUCCESS);
            ALLOW_CALL(*vkDevice, vkDestroyCommandPool(_, _, _));
            ALLOW_CALL(*vkDevice, vkAllocateCommandBuffers(_, _, _)).RETURN(VK_SUCCESS);
            ALLOW_CALL(*vkDevice, vkDestroyOpticalFlowSessionNV(_, _, _));

            auto* vkMock = vk.get();
            resourceFactory = std::make_unique<MockFactory>(std::move(vk));

            VkInstance vkInstance{};
            NvOFHandle hOFInstance{};

            NV_OF_INIT_PARAMS initParams{};
            initParams.width = 1920;
            initParams.height = 1080;
            initParams.outGridSize = NV_OF_OUTPUT_VECTOR_GRID_SIZE_2;
            initParams.mode = NV_OF_MODE_OPTICALFLOW;
            initParams.perfLevel = NV_OF_PERF_LEVEL_MEDIUM;
            initParams.inputBufferFormat = NV_OF_BUFFER_FORMAT_ABGR8;

            SECTION("InitSession rejects features unsupported by the device") {
                ALLOW_CALL(*vkMock, GetPhysicalDeviceProperties2(_, _, _))
                    .SIDE_EFFECT(
                        VkMock::ConfigureGetPhysicalDeviceProperties2(_3,
                            [](auto vkProps) {
                                vkProps.opticalFlowProps->supportedOutputGridSizes = VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV;
                            }));
                FORBID_CALL(*vkDevice, vkCreateOpticalFlowSessionNV(_, _, _, _));

                REQUIRE(functionList.nvCreateOpticalFlowVk(vkInstance, reinterpret_cast<VkPhysicalDevice>(vkPhysicalDevice.get()), reinterpret_cast<VkDevice>(vkDevice.get()), &hOFInstance) == NV_OF_SUCCESS);

                SECTION("Output cost") {
                    initParams.enableOutputCost = NV_OF_TRUE;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                SECTION("Bidirectional flow") {
                    initParams.predDirection = NV_OF_PRED_DIRECTION_BOTH;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                SECTION("Global flow") {
                    initParams.enableGlobalFlow = NV_OF_TRUE;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                SECTION("Regions of interest") {
                    initParams.enableRoi = NV_OF_TRUE;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                SECTION("External hints") {
                    initParams.enableExternalHints = NV_OF_TRUE;
                    initParams.hintGridSize = NV_OF_HINT_VECTOR_GRID_SIZE_4;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                CHECK(functionList.nvOFDestroy(hOFInstance) == NV_OF_SUCCESS);
            }

            SECTION("Instance methods succeed") {
                REQUIRE(functionList.nvCreateOpticalFlowVk(vkInstance, reinterpret_cast<VkPhysicalDevice>(vkPhysicalDevice.get()), reinterpret_cast<VkDevice>(vkDevice.get()), &hOFInstance) == NV_OF_SUCCESS);

                SECTION("GetCaps returns supported grid sizes") {
                    struct Data {
                        NV_OF_CAPS param;
                        std::vector<uint32_t> expectedGridSizes;
                    };
                    auto args = GENERATE(
                        Data{NV_OF_CAPS_SUPPORTED_OUTPUT_GRID_SIZES, {NV_OF_OUTPUT_VECTOR_GRID_SIZE_1, NV_OF_OUTPUT_VECTOR_GRID_SIZE_2, NV_OF_OUTPUT_VECTOR_GRID_SIZE_4}},
                        Data{NV_OF_CAPS_SUPPORTED_HINT_GRID_SIZES, {NV_OF_HINT_VECTOR_GRID_SIZE_4, NV_OF_HINT_VECTOR_GRID_SIZE_8}});

                    uint32_t size = 0;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, args.param, nullptr, &size) == NV_OF_SUCCESS);
                    REQUIRE(size == args.expectedGridSizes.size());

                    std::vector<uint32_t> gridSizes(size);
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, args.param, gridSizes.data(), &size) == NV_OF_SUCCESS);
                    REQUIRE(gridSizes == args.expectedGridSizes);

                    size = 1;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, args.param, gridSizes.data(), &size) == NV_OF_ERR_INVALID_PTR);
                }

                SECTION("GetCaps returns scalar values") {
                    auto [param, expectedValue] = GENERATE(
                        std::make_pair(NV_OF_CAPS_SUPPORT_HINT_WITH_OF_MODE, 1U),
                        std::make_pair(NV_OF_CAPS_SUPPORT_HINT_WITH_ST_MODE, 0U),
                        std::make_pair(NV_OF_CAPS_WIDTH_MIN, 32U),
                        std::make_pair(NV_OF_CAPS_HEIGHT_MIN, 16U),
                        std::make_pair(NV_OF_CAPS_WIDTH_MAX, 8192U),
                        std::make_pair(NV_OF_CAPS_HEIGHT_MAX, 4096U),
                        std::make_pair(NV_OF_CAPS_SUPPORT_ROI, 1U),
                        std::make_pair(NV_OF_CAPS_SUPPORT_ROI_MAX_NUM, 4U));

                    uint32_t size = 0;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, param, nullptr, &size) == NV_OF_SUCCESS);
                    REQUIRE(size == 1);

                    uint32_t value = 0xdeadbeef;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, param, &value, &size) == NV_OF_SUCCESS);
                    REQUIRE(value == expectedValue);
                }

                SECTION("GetCaps with invalid arguments returns error") {
                    uint32_t value = 0;
                    uint32_t size = 1;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, NV_OF_CAPS_WIDTH_MIN, &value, nullptr) == NV_OF_ERR_INVALID_PTR);
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, NV_OF_CAPS_SUPPORT_MAX, nullptr, &size) == NV_OF_ERR_GENERIC);
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, NV_OF_CAPS_SUPPORT_MAX, &value, &size) == NV_OF_ERR_GENERIC);
                    REQUIRE(functionList.nvOFGetCaps(nullptr, NV_OF_CAPS_WIDTH_MIN, &value, &size) == NV_OF_ERR_GENERIC);

                    size = 0;
                    REQUIRE(functionList.nvOFGetCaps(hOFInstance, NV_OF_CAPS_WIDTH_MIN, &value, &size) == NV_OF_ERR_INVALID_PTR);
                    REQUIRE(value == 0);
                }

                SECTION("InitSession forwards session parameters") {
                    VkOpticalFlowSessionCreateInfoNV createInfo{};
                    REQUIRE_CALL(*vkDevice, vkCreateOpticalFlowSessionNV(_, _, _, _))
                        .LR_SIDE_EFFECT(createInfo = *_2)
                        .RETURN(VK_SUCCESS);

                    SECTION("Without optional features") {
                        REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_SUCCESS);
                        REQUIRE(createInfo.width == 1920);
                        REQUIRE(createInfo.height == 1080);
                        REQUIRE(createInfo.imageFormat == VK_FORMAT_B8G8R8A8_UNORM);
                        REQUIRE(createInfo.flowVectorFormat == VK_FORMAT_R16G16_SFIXED5_NV);
                        REQUIRE(createInfo.outputGridSize == VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV);
                        REQUIRE(createInfo.performanceLevel == VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_NV);
                        REQUIRE(createInfo.costFormat == VK_FORMAT_UNDEFINED);
                        REQUIRE(createInfo.hintGridSize == VK_OPTICAL_FLOW_GRID_SIZE_UNKNOWN_NV);
                        REQUIRE(createInfo.flags == 0);
                    }

                    SECTION("With optional features") {
                        initParams.hintGridSize = NV_OF_HINT_VECTOR_GRID_SIZE_8;
                        initParams.enableExternalHints = NV_OF_TRUE;
                        initParams.enableOutputCost = NV_OF_TRUE;
                        initParams.enableRoi = NV_OF_TRUE;
                        initParams.predDirection = NV_OF_PRED_DIRECTION_BOTH;
                        initParams.enableGlobalFlow = NV_OF_TRUE;

                        REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_SUCCESS);
                        REQUIRE(createInfo.width == 1920);
                        REQUIRE(createInfo.height == 1080);
                        REQUIRE(createInfo.imageFormat == VK_FORMAT_B8G8R8A8_UNORM);
                        REQUIRE(createInfo.flowVectorFormat == VK_FORMAT_R16G16_SFIXED5_NV);
                        REQUIRE(createInfo.outputGridSize == VK_OPTICAL_FLOW_GRID_SIZE_2X2_BIT_NV);
                        REQUIRE(createInfo.performanceLevel == VK_OPTICAL_FLOW_PERFORMANCE_LEVEL_MEDIUM_NV);
                        REQUIRE(createInfo.costFormat == VK_FORMAT_R8_UINT);
                        REQUIRE(createInfo.hintGridSize == VK_OPTICAL_FLOW_GRID_SIZE_8X8_BIT_NV);
                        REQUIRE(createInfo.flags == (VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_HINT_BIT_NV | VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_COST_BIT_NV | VK_OPTICAL_FLOW_SESSION_CREATE_ENABLE_GLOBAL_FLOW_BIT_NV | VK_OPTICAL_FLOW_SESSION_CREATE_ALLOW_REGIONS_BIT_NV | VK_OPTICAL_FLOW_SESSION_CREATE_BOTH_DIRECTIONS_BIT_NV));
                    }
                }

                SECTION("InitSession forwards private data") {
                    struct {
                        uint32_t size;
                        uint32_t id;
                        void* data;
                    } privData{4, 7, &initParams};
                    initParams.hPrivData = reinterpret_cast<NvOFPrivDataHandle>(&privData);

                    VkOpticalFlowSessionCreatePrivateDataInfoNV privateDataInfo{};
                    REQUIRE_CALL(*vkDevice, vkCreateOpticalFlowSessionNV(_, _, _, _))
                        .WITH(_2->flowVectorFormat == VK_FORMAT_R16G16_SFIXED5_NV && _2->pNext != nullptr)
                        .LR_SIDE_EFFECT(privateDataInfo = *static_cast<VkOpticalFlowSessionCreatePrivateDataInfoNV*>(_2->pNext))
                        .RETURN(VK_SUCCESS);

                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_SUCCESS);
                    REQUIRE(privateDataInfo.sType == VK_STRUCTURE_TYPE_OPTICAL_FLOW_SESSION_CREATE_PRIVATE_DATA_INFO_NV);
                    REQUIRE(privateDataInfo.size == privData.size);
                    REQUIRE(privateDataInfo.id == privData.id);
                    REQUIRE(privateDataInfo.pPrivateData == privData.data);
                }

                SECTION("InitSession rejects unsupported grid sizes") {
                    FORBID_CALL(*vkDevice, vkCreateOpticalFlowSessionNV(_, _, _, _));

                    auto [outGridSize, hintGridSize] = GENERATE(
                        std::make_pair(0, 8),
                        std::make_pair(3, 8),
                        std::make_pair(2, 0),
                        std::make_pair(2, 2),
                        std::make_pair(2, 12));

                    initParams.outGridSize = static_cast<NV_OF_OUTPUT_VECTOR_GRID_SIZE>(outGridSize);
                    initParams.hintGridSize = static_cast<NV_OF_HINT_VECTOR_GRID_SIZE>(hintGridSize);
                    initParams.enableExternalHints = NV_OF_TRUE;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_INVALID_PARAM);
                }

                SECTION("InitSession rejects stereo disparity mode") {
                    FORBID_CALL(*vkDevice, vkCreateOpticalFlowSessionNV(_, _, _, _));

                    initParams.mode = NV_OF_MODE_STEREODISPARITY;
                    REQUIRE(functionList.nvOFInit(hOFInstance, &initParams) == NV_OF_ERR_UNSUPPORTED_FEATURE);
                }

                SECTION("GetSurfaceFormat returns supported formats") {
                    auto [bufferUsage, vkUsage] = GENERATE(
                        std::make_pair(NV_OF_BUFFER_USAGE_INPUT, VK_OPTICAL_FLOW_USAGE_INPUT_BIT_NV),
                        std::make_pair(NV_OF_BUFFER_USAGE_OUTPUT, VK_OPTICAL_FLOW_USAGE_OUTPUT_BIT_NV),
                        std::make_pair(NV_OF_BUFFER_USAGE_HINT, VK_OPTICAL_FLOW_USAGE_HINT_BIT_NV),
                        std::make_pair(NV_OF_BUFFER_USAGE_COST, VK_OPTICAL_FLOW_USAGE_COST_BIT_NV),
                        std::make_pair(NV_OF_BUFFER_USAGE_GLOBAL_FLOW, VK_OPTICAL_FLOW_USAGE_GLOBAL_FLOW_BIT_NV));

                    ALLOW_CALL(*vkPhysicalDevice, vkGetPhysicalDeviceOpticalFlowImageFormatsNV(_, _, _, nullptr))
                        .LR_WITH(_2->usage == static_cast<VkOpticalFlowUsageFlagsNV>(vkUsage))
                        .SIDE_EFFECT(*_3 = 2)
                        .RETURN(VK_SUCCESS);
                    ALLOW_CALL(*vkPhysicalDevice, vkGetPhysicalDeviceOpticalFlowImageFormatsNV(_, _, _, ne(nullptr)))
                        .LR_WITH(_2->usage == static_cast<VkOpticalFlowUsageFlagsNV>(vkUsage) && *_3 == 2)
                        .SIDE_EFFECT(_4[0].format = VK_FORMAT_R32_UINT)
                        .SIDE_EFFECT(_4[1].format = VK_FORMAT_R8_UINT)
                        .RETURN(VK_SUCCESS);

                    uint32_t count = 0;
                    REQUIRE(functionList.nvOFGetSurfaceFormatCountVk(hOFInstance, bufferUsage, NV_OF_MODE_OPTICALFLOW, &count) == NV_OF_SUCCESS);
                    REQUIRE(count == 2);

                    std::array<VkFormat, 2> formats{};
                    REQUIRE(functionList.nvOFGetSurfaceFormatVk(hOFInstance, bufferUsage, NV_OF_MODE_OPTICALFLOW, formats.data()) == NV_OF_SUCCESS);
                    REQUIRE(formats[0] == VK_FORMAT_R32_UINT);
                    REQUIRE(formats[1] == VK_FORMAT_R8_UINT);
                }

                SECTION("GetSurfaceFormat with invalid usage or mode returns error") {
                    FORBID_CALL(*vkPhysicalDevice, vkGetPhysicalDeviceOpticalFlowImageFormatsNV(_, _, _, _));

                    auto [bufferUsage, ofMode] = GENERATE(
                        std::make_pair(NV_OF_BUFFER_USAGE_UNDEFINED, NV_OF_MODE_OPTICALFLOW),
                        std::make_pair(NV_OF_BUFFER_USAGE_INPUT, NV_OF_MODE_STEREODISPARITY));

                    uint32_t count = 0;
                    VkFormat format{};
                    REQUIRE(functionList.nvOFGetSurfaceFormatCountVk(hOFInstance, bufferUsage, ofMode, &count) == NV_OF_ERR_GENERIC);
                    REQUIRE(functionList.nvOFGetSurfaceFormatVk(hOFInstance, bufferUsage, ofMode, &format) == NV_OF_ERR_GENERIC);
                }

                CHECK(functionList.nvOFDestroy(hOFInstance) == NV_OF_SUCCESS);
            }
        }
    }
}
