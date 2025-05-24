#include "nvapi_tests_private.h"
#include "nvShaderExtnEnums.h"
#include "mocks/d3d_mocks.h"
#include "mocks/d3d12_mocks.h"
#include "nvapi/default_test_environment.h"

using namespace trompeloeil;

// previous version of this structure before the union gained a new dmmTriangles member in R535
typedef struct _NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520 {
    NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_EX type; //!< The type of geometry stored in the union of this structure.
    D3D12_RAYTRACING_GEOMETRY_FLAGS flags;        //!< Flags affecting how this geometry is processed by the raytracing pipeline.
    union {
        D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC triangles;              //!< Describes triangle geometry if \c type is #NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX.
                                                                         //!< Otherwise, this parameter is unused (space repurposed in a union).
        D3D12_RAYTRACING_GEOMETRY_AABBS_DESC aabbs;                      //!< Describes AABB geometry if \c type is #NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX.
                                                                         //!< Otherwise, this parameter is unused (space repurposed in a union).
        NVAPI_D3D12_RAYTRACING_GEOMETRY_OMM_TRIANGLES_DESC ommTriangles; //!< Describes triangle geometry which may optionally use Opacity Micromaps, if \c type is #NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX.
                                                                         //!< Otherwise, this parameter is unused (space repurposed in a union).
    };
} NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520;

TEST_CASE("D3D12 methods succeed", "[.d3d12]") {
    D3D12Vkd3dDeviceMock device;
    D3D12Vkd3dCommandQueueMock commandQueue;
    D3DLowLatencyDeviceMock lowLatencyDevice;
    D3D12Vkd3dGraphicsCommandListMock commandList;
    auto deviceRefCount = 0;
    auto commandListRefCount = 0;
    auto commandQueueRefCount = 0;
    auto lowLatencyDeviceRefCount = 0;

    ALLOW_CALL(device, QueryInterface(__uuidof(IUnknown), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt2*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt3), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt3*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt4*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt5*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt6), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(device, AddRef())
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(deviceRefCount);
    ALLOW_CALL(device, Release())
        .LR_SIDE_EFFECT(deviceRefCount--)
        .RETURN(deviceRefCount);

    ALLOW_CALL(device, QueryInterface(__uuidof(ID3DLowLatencyDevice), _))
        .RETURN(E_NOINTERFACE);

    ALLOW_CALL(device, GetExtensionSupport(_))
        .RETURN(true);
    ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
        .RETURN(false);
    ALLOW_CALL(device, SupportsCubin64bit())
        .RETURN(true);
    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
        .RETURN(false);
    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
        .RETURN(false);

    ALLOW_CALL(commandList, QueryInterface(__uuidof(IUnknown), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<IUnknown*>(static_cast<ID3D12GraphicsCommandList1*>(&commandList)))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandList), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandList*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandList1), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandList1*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt1), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt2), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt2*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt3), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(commandList, AddRef())
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(commandListRefCount);
    ALLOW_CALL(commandList, Release())
        .LR_SIDE_EFFECT(commandListRefCount--)
        .RETURN(commandListRefCount);
    ALLOW_CALL(commandList, GetDevice(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);

    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D12CommandQueue), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12CommandQueue*>(&commandQueue))
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D12CommandQueueExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12CommandQueueExt*>(&commandQueue))
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D11DeviceChild), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(commandQueue, AddRef())
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(commandQueueRefCount);
    ALLOW_CALL(commandQueue, Release())
        .LR_SIDE_EFFECT(commandQueueRefCount--)
        .RETURN(commandQueueRefCount);
    ALLOW_CALL(commandQueue, GetDevice(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);

    SECTION("D3D12 methods without VKD3D-Proton return error") {
        ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt), _))
            .RETURN(E_NOINTERFACE);
        ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt), _))
            .RETURN(E_NOINTERFACE);
        ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt1), _))
            .RETURN(E_NOINTERFACE);

        FORBID_CALL(device, CreateCubinComputeShaderWithName(_, _, _, _, _, _, _));
        FORBID_CALL(device, DestroyCubinComputeShader(_));
        FORBID_CALL(device, GetCudaTextureObject(_, _, _));
        FORBID_CALL(device, GetCudaSurfaceObject(_, _));
        FORBID_CALL(device, CaptureUAVInfo(_));
        FORBID_CALL(device, SetCreatePipelineStateFlagsNVAPI(_));
        FORBID_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, _));
        FORBID_CALL(commandList, LaunchCubinShader(_, _, _, _, _, _));
        FORBID_CALL(commandList, LaunchCubinShaderEx(_, _, _, _, _, _, _, _, _));
        FORBID_CALL(commandList, BuildRaytracingAccelerationStructure(_, _, _));
        FORBID_CALL(commandList, VerifyOpacityMicromapArrayNVAPI(_));
        FORBID_CALL(commandList, EmitRaytracingAccelerationStructurePostbuildInfo(_, _, _));

        const void* cubinData = nullptr;
        NVDX_ObjectHandle handle{};
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderWithName(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, "shader_name", &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShader(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderEx(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, 0, "shader_name", &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_DestroyCubinComputeShader(static_cast<ID3D12Device*>(&device), handle) == NVAPI_NO_IMPLEMENTATION);

        D3D12_CPU_DESCRIPTOR_HANDLE srvHandle;
        NvU32 textureHandle;
        NvU32 surfaceHandle;
        REQUIRE(NvAPI_D3D12_GetCudaTextureObject(static_cast<ID3D12Device*>(&device), srvHandle, srvHandle, &textureHandle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_GetCudaSurfaceObject(static_cast<ID3D12Device*>(&device), srvHandle, &surfaceHandle) == NVAPI_NO_IMPLEMENTATION);

        NVAPI_UAV_INFO info{};
        REQUIRE(NvAPI_D3D12_CaptureUAVInfo(static_cast<ID3D12Device*>(&device), &info) == NVAPI_NO_IMPLEMENTATION);
        bool isPTXSupported;
        REQUIRE(NvAPI_D3D12_IsFatbinPTXSupported(static_cast<ID3D12Device*>(&device), &isPTXSupported) == NVAPI_NO_IMPLEMENTATION);

        REQUIRE(NvAPI_D3D12_LaunchCubinShader(static_cast<ID3D12GraphicsCommandList*>(&commandList), handle, 0, 0, 0, nullptr, 0) == NVAPI_NO_IMPLEMENTATION);

        {
            NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_INPUTS inputs{};
            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO info{};
            NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1;
            params.pDesc = &inputs;
            params.pInfo = &info;
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NO_IMPLEMENTATION);
        }
        {
            NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
            params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1;
            params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT;
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NO_IMPLEMENTATION);
        }
        {
            NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS params{};
            params.version = NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER1;
            params.serializedDataType = NVAPI_D3D12_SERIALIZED_DATA_RAYTRACING_OPACITY_MICROMAP_ARRAY_EX;
            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NO_IMPLEMENTATION);
        }
        {
            NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC ommArrayDesc{};
            NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            params.pDesc = &ommArrayDesc;
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NO_IMPLEMENTATION);
        }
        {
            NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NO_IMPLEMENTATION);
        }
        {
            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_DESC postbuildDesc{};
            postbuildDesc.infoType = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE;
            NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
            params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1;
            params.pDesc = &postbuildDesc;
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NO_IMPLEMENTATION);
        }
    }

    SECTION("D3D12 methods without cubin extension return error") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_NVX_BINARY_IMPORT))
            .RETURN(false);
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_NVX_IMAGE_VIEW_HANDLE))
            .RETURN(false);

        FORBID_CALL(device, CreateCubinComputeShaderWithName(_, _, _, _, _, _, _));
        FORBID_CALL(device, DestroyCubinComputeShader(_));
        FORBID_CALL(device, GetCudaTextureObject(_, _, _));
        FORBID_CALL(device, GetCudaSurfaceObject(_, _));
        FORBID_CALL(device, CaptureUAVInfo(_));

        const void* cubinData = nullptr;
        NVDX_ObjectHandle handle{};
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderWithName(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, "shader_name", &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShader(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderEx(static_cast<ID3D12Device*>(&device), cubinData, 0, 0, 0, 0, 0, "shader_name", &handle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_DestroyCubinComputeShader(static_cast<ID3D12Device*>(&device), handle) == NVAPI_NO_IMPLEMENTATION);

        D3D12_CPU_DESCRIPTOR_HANDLE srvHandle;
        NvU32 textureHandle;
        NvU32 surfaceHandle;
        REQUIRE(NvAPI_D3D12_GetCudaTextureObject(static_cast<ID3D12Device*>(&device), srvHandle, srvHandle, &textureHandle) == NVAPI_NO_IMPLEMENTATION);
        REQUIRE(NvAPI_D3D12_GetCudaSurfaceObject(static_cast<ID3D12Device*>(&device), srvHandle, &surfaceHandle) == NVAPI_NO_IMPLEMENTATION);

        NVAPI_UAV_INFO info{};
        REQUIRE(NvAPI_D3D12_CaptureUAVInfo(static_cast<ID3D12Device*>(&device), &info) == NVAPI_NO_IMPLEMENTATION);
        bool isPTXSupported;
        REQUIRE(NvAPI_D3D12_IsFatbinPTXSupported(static_cast<ID3D12Device*>(&device), &isPTXSupported) == NVAPI_ERROR);
    }

    SECTION("IsNvShaderExtnOpCodeSupported returns OK") {
        // DXVK_NVAPI_D3D12_NV_SHADER_EXTN = 1 is set in section starting listener

        SECTION("IsNvShaderExtnOpCodeSupported without VKD3D-Proton support") {
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
                .RETURN(E_NOTIMPL);
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
                .RETURN(E_NOTIMPL);

            auto supported = true;
            REQUIRE(NvAPI_D3D12_IsNvShaderExtnOpCodeSupported(&device, NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD, &supported) == NVAPI_OK);
            REQUIRE_FALSE(supported);
        }

        SECTION("IsNvShaderExtnOpCodeSupported without VKD3D-Proton shader support") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(_))
                .RETURN(false);

            auto supported = true;
            REQUIRE(NvAPI_D3D12_IsNvShaderExtnOpCodeSupported(&device, NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD, &supported) == NVAPI_OK);
            REQUIRE_FALSE(supported);
        }

        SECTION("IsNvShaderExtnOpCodeSupported with VKD3D-Proton shader support") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD)))
                .RETURN(true);

            auto supported = false;
            REQUIRE(NvAPI_D3D12_IsNvShaderExtnOpCodeSupported(&device, NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD, &supported) == NVAPI_OK);
            REQUIRE(supported == true);
        }
    }

    SECTION("EnumerateMetaCommands returns OK") {
        NvU32 count = 1U;
        NVAPI_META_COMMAND_DESC descs{};
        REQUIRE(NvAPI_D3D12_EnumerateMetaCommands(&device, &count, &descs) == NVAPI_OK);
        REQUIRE(count == 0);
    }

    SECTION("SetNvShaderExtnSlotSpace succeds") {
        // DXVK_NVAPI_D3D12_NV_SHADER_EXTN = 1 is set in section starting listener

        SECTION("SetNvShaderExtnSlotSpace returns OK") {
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(1U, 2U, false))
                .RETURN(S_OK);
            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpace(static_cast<ID3D12Device*>(&device), 1U, 2U) == NVAPI_OK);
        }

        SECTION("SetNvShaderExtnSlotSpace without VKD3D-Proton support returns no-implementation") {
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
                .RETURN(E_NOTIMPL);
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
                .RETURN(E_NOTIMPL);

            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpace(static_cast<ID3D12Device*>(&device), 1U, 2U) == NVAPI_NO_IMPLEMENTATION);
        }
    }

    SECTION("SetNvShaderExtnSlotSpaceLocalThread succeds") {
        // DXVK_NVAPI_D3D12_NV_SHADER_EXTN = 1 is set in section starting listener

        SECTION("SetNvShaderExtnSlotSpaceLocalThread returns OK") {
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(1U, 2U, true))
                .RETURN(S_OK);
            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<ID3D12Device*>(&device), 1U, 2U) == NVAPI_OK);
        }

        SECTION("SetNvShaderExtnSlotSpaceLocalThread without VKD3D-Proton support returns no-implementation") {
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
                .RETURN(E_NOTIMPL);
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
                .RETURN(E_NOTIMPL);

            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<ID3D12Device*>(&device), 1U, 2U) == NVAPI_NO_IMPLEMENTATION);
        }
    }

    SECTION("GetGraphicsCapabilities succeeds") {
        LUID luid{};
        auto t = std::make_unique<DefaultTestEnvironment>();
        auto e = t->ConfigureExpectations();

        ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12Device), _))
            .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
            .LR_SIDE_EFFECT(deviceRefCount++)
            .RETURN(S_OK);
        ALLOW_CALL(device, AddRef())
            .LR_SIDE_EFFECT(deviceRefCount++)
            .RETURN(deviceRefCount);
        ALLOW_CALL(device, Release())
            .LR_SIDE_EFFECT(deviceRefCount--)
            .RETURN(deviceRefCount);

#if defined(_MSC_VER)
        ALLOW_CALL(device, GetAdapterLuid())
            .LR_RETURN(luid);
#else
        ALLOW_CALL(device, GetAdapterLuid(_))
            .LR_SIDE_EFFECT(*_1 = luid)
            .LR_RETURN(_1);
#endif

        SECTION("GetGraphicsCapabilities without matching adapter returns OK with sm_0") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NV_D3D12_GRAPHICS_CAPS graphicsCaps{};
            REQUIRE(NvAPI_D3D12_GetGraphicsCapabilities(static_cast<ID3D12Device*>(&device), NV_D3D12_GRAPHICS_CAPS_VER1, &graphicsCaps) == NVAPI_OK);
            REQUIRE(graphicsCaps.bFastUAVClearSupported == true);
            REQUIRE(graphicsCaps.majorSMVersion == 0);
            REQUIRE(graphicsCaps.majorSMVersion == 0);
        }

        SECTION("GetGraphicsCapabilities returns OK with valid SM") {
            struct Data {
                VkDriverId driverId;
                uint32_t deviceId;
                std::set<std::string> extensionNames;
                uint16_t expectedMajorSMVersion;
                uint16_t expectedMinorSMVersion;
                bool variablePixelRateShadingSupported;
            };
            auto args = GENERATE(
                Data{VK_DRIVER_ID_NVIDIA_PROPRIETARY, 0x2000, {VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME}, 8, 6, true},
                Data{VK_DRIVER_ID_NVIDIA_PROPRIETARY, 0x2000, {}, 0, 0, false},
                Data{VK_DRIVER_ID_MESA_NVK, 0x2600, {VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME}, 8, 9, true},
                Data{VK_DRIVER_ID_MESA_NVK, 0x2600, {}, 8, 9, false},
                Data{VK_DRIVER_ID_AMD_OPEN_SOURCE, 0x2000, {}, 0, 0, false},
                Data{VK_DRIVER_ID_NVIDIA_PROPRIETARY, 0x2000, {}, 0, 0, false});

            ::SetEnvironmentVariableA("DXVK_NVAPI_ALLOW_OTHER_DRIVERS", "1");

            auto extensionNames = std::set<std::string>{VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME};
            extensionNames.insert(args.extensionNames.begin(), args.extensionNames.end());

            luid.HighPart = 0x00000002;
            luid.LowPart = 0x00000001;

            ALLOW_CALL(*t->Vk(), GetDeviceExtensions(_, _))
                .RETURN(extensionNames);
            ALLOW_CALL(*t->Vk(), GetPhysicalDeviceProperties2(_, _, _))
                .SIDE_EFFECT(
                    VkMock::ConfigureGetPhysicalDeviceProperties2(_3,
                        [&args, &luid](auto vkProps) {
                            memcpy(&vkProps.idProps->deviceLUID, &luid, sizeof(luid));
                            vkProps.idProps->deviceLUIDValid = VK_TRUE;
                            vkProps.driverProps->driverID = args.driverId;
                            vkProps.props->deviceID = args.deviceId;
                            if (args.extensionNames.contains(VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME))
                                vkProps.fragmentShadingRateProps->primitiveFragmentShadingRateWithMultipleViewports = VK_TRUE;
                        }));

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NV_D3D12_GRAPHICS_CAPS graphicsCaps;
            REQUIRE(NvAPI_D3D12_GetGraphicsCapabilities(static_cast<ID3D12Device*>(&device), NV_D3D12_GRAPHICS_CAPS_VER1, &graphicsCaps) == NVAPI_OK);
            REQUIRE(graphicsCaps.majorSMVersion == args.expectedMajorSMVersion);
            REQUIRE(graphicsCaps.minorSMVersion == args.expectedMinorSMVersion);
            REQUIRE(graphicsCaps.bFastUAVClearSupported == true);
            REQUIRE(graphicsCaps.bExclusiveScissorRectsSupported == false);
            REQUIRE(graphicsCaps.bVariablePixelRateShadingSupported == args.variablePixelRateShadingSupported);
        }

        SECTION("GetGraphicsCapabilities with unknown struct version returns incompatible-struct-version") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NV_D3D12_GRAPHICS_CAPS graphicsCaps{};
            REQUIRE(NvAPI_D3D12_GetGraphicsCapabilities(static_cast<ID3D12Device*>(&device), NV_D3D12_GRAPHICS_CAPS_VER1 + 1, &graphicsCaps) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("GetGraphicsCapabilities with current struct version returns not incompatible-struct-version") {
            // This test should fail when a header update provides a newer not yet implemented struct version
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NV_D3D12_GRAPHICS_CAPS graphicsCaps{};
            REQUIRE(NvAPI_D3D12_GetGraphicsCapabilities(static_cast<ID3D12Device*>(&device), NV_D3D12_GRAPHICS_CAPS_VER, &graphicsCaps) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("CreateGraphicsPipelineState succeeds") {
        // See https://developer.nvidia.com/unlocking-gpu-intrinsics-hlsl how to use NvAPI_D3D12_CreateGraphicsPipelineState

        SECTION("CreateGraphicsPipelineState without extensions returns OK") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            ID3D12PipelineState* pipelineState = nullptr;

            REQUIRE_CALL(device, CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 0, nullptr, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateGraphicsPipelineState for unsupported extension returns not-supported") {
            FORBID_CALL(device, CreateGraphicsPipelineState(_, _, _));

            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_RASTERIZER_STATE_DESC extensionDesc;
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_RASTER_EXTENSION;
            extensionDesc.version = NV_RASTERIZER_PSO_EXTENSION_DESC_VER_2;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_NOT_SUPPORTED);
        }

        SECTION("CreateGraphicsPipelineState with all supported returns OK") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC_V1 dbtEextensionDesc{};
            dbtEextensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            dbtEextensionDesc.psoExtension = NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION;
            dbtEextensionDesc.version = NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER_1;
            dbtEextensionDesc.EnableDBT = true;
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC sesExtensionDesc{};
            sesExtensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            sesExtensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            sesExtensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            sesExtensionDesc.uavSlot = 5;
            sesExtensionDesc.registerSpace = 2;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&dbtEextensionDesc, &sesExtensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            ALLOW_CALL(device, SetNvShaderExtnSlotSpace(_, _, _))
                .RETURN(S_OK);
            REQUIRE_CALL(device, CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateGraphicsPipelineState for SetDepthBounds returns OK") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC_V1 extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION;
            extensionDesc.version = NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.EnableDBT = true;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            REQUIRE_CALL(device, CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateGraphicsPipelineState for SetShaderExtensionSlotAndSpace resets to default slot/space and returns OK") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            extensionDesc.uavSlot = 5;
            extensionDesc.registerSpace = 2;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            sequence seq1, seq2, seq3;
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(5U, 2U, true))
                .IN_SEQUENCE(seq1)
                .RETURN(S_OK);
            REQUIRE_CALL(device, CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .IN_SEQUENCE(seq2)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(0xffffffffU, 0U, true))
                .IN_SEQUENCE(seq3)
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateGraphicsPipelineState for SetShaderExtensionSlotAndSpace resets to previous slot/space and returns OK") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            extensionDesc.uavSlot = 5;
            extensionDesc.registerSpace = 3;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            sequence seq1, seq2, seq3, seq4, seq5;
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(1U, 2U, true))
                .IN_SEQUENCE(seq1)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(3U, 4U, true))
                .IN_SEQUENCE(seq2)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(5U, 3U, true))
                .IN_SEQUENCE(seq3)
                .RETURN(S_OK);
            REQUIRE_CALL(device, CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .IN_SEQUENCE(seq4)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(3U, 4U, true))
                .IN_SEQUENCE(seq5)
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)), 1, 2) == NVAPI_OK);
            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)), 3, 4) == NVAPI_OK);
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateGraphicsPipelineState with unknown struct version for SetDepthBounds returns incompatible-struct-version") {
            // See https://developer.nvidia.com/unlocking-gpu-intrinsics-hlsl how to use NvAPI_D3D12_CreateGraphicsPipelineState
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC_V1 extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION;
            extensionDesc.version = NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER_1 + 1;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("CreateGraphicsPipelineState with unknown struct version for SetShaderExtensionSlotAndSpace returns incompatible-struct-version") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1 + 1;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("CreateGraphicsPipelineState with unknown base struct version returns incompatible-struct-version") {
            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC extensionDesc;
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1 + 1;
            extensionDesc.psoExtension = NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION;
            extensionDesc.version = NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("CreateGraphicsPipelineState with current struct version returns not incompatible-struct-version") {
            // This test should fail when a header update provides a newer not yet implemented struct version
            ALLOW_CALL(device, CreateGraphicsPipelineState(_, _, _))
                .RETURN(S_OK);

            auto desc = D3D12_GRAPHICS_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_ENABLE_DEPTH_BOUND_TEST_DESC extensionDesc;
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER;
            extensionDesc.psoExtension = NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION;
            extensionDesc.version = NV_ENABLE_DEPTH_BOUND_TEST_PSO_EXTENSION_DESC_VER;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateGraphicsPipelineState(&device, &desc, 1, extensions, &pipelineState) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("CreateComputePipelineState succeeds") {
        // See https://developer.nvidia.com/unlocking-gpu-intrinsics-hlsl how to use NvAPI_D3D12_CreateGraphicsPipelineState

        SECTION("CreateComputePipelineState without extensions returns OK") {
            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            ID3D12PipelineState* pipelineState = nullptr;

            REQUIRE_CALL(device, CreateComputePipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 0, nullptr, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateComputePipelineState for unsupported extension returns not-supported") {
            FORBID_CALL(device, CreateGraphicsPipelineState(_, _, _));

            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_RASTERIZER_STATE_DESC extensionDesc;
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_RASTER_EXTENSION;
            extensionDesc.version = NV_RASTERIZER_PSO_EXTENSION_DESC_VER_2;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_NOT_SUPPORTED);
        }

        SECTION("CreateComputePipelineState for SetShaderExtensionSlotAndSpace resets to default slot/space and returns OK") {
            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            extensionDesc.uavSlot = 5;
            extensionDesc.registerSpace = 2;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            sequence seq1, seq2, seq3;
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(5U, 2U, true))
                .IN_SEQUENCE(seq1)
                .RETURN(S_OK);
            REQUIRE_CALL(device, CreateComputePipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .IN_SEQUENCE(seq2)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(0xffffffffU, 0U, true))
                .IN_SEQUENCE(seq3)
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateComputePipelineState for SetShaderExtensionSlotAndSpace resets to previous slot/space and returns OK") {
            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            extensionDesc.uavSlot = 5;
            extensionDesc.registerSpace = 3;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;

            sequence seq1, seq2, seq3, seq4, seq5;
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(1U, 2U, true))
                .IN_SEQUENCE(seq1)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(3U, 4U, true))
                .IN_SEQUENCE(seq2)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(5U, 3U, true))
                .IN_SEQUENCE(seq3)
                .RETURN(S_OK);
            REQUIRE_CALL(device, CreateComputePipelineState(&desc, __uuidof(ID3D12PipelineState), reinterpret_cast<void**>(&pipelineState)))
                .IN_SEQUENCE(seq4)
                .RETURN(S_OK);
            REQUIRE_CALL(device, SetNvShaderExtnSlotSpace(3U, 4U, true))
                .IN_SEQUENCE(seq5)
                .RETURN(S_OK);

            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)), 1, 2) == NVAPI_OK);
            REQUIRE(NvAPI_D3D12_SetNvShaderExtnSlotSpaceLocalThread(static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)), 3, 4) == NVAPI_OK);
            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_OK);
        }

        SECTION("CreateComputePipelineState with unknown struct version for SetShaderExtensionSlotAndSpace returns incompatible-struct-version") {
            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1 + 1;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("CreateComputePipelineState with unknown base struct version returns incompatible-struct-version") {
            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER_1 + 1;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER_1;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("CreateComputePipelineState with current struct version returns not incompatible-struct-version") {
            // This test should fail when a header update provides a newer not yet implemented struct version
            ALLOW_CALL(device, SetNvShaderExtnSlotSpace(_, _, _))
                .RETURN(S_OK);
            ALLOW_CALL(device, CreateComputePipelineState(_, _, _))
                .RETURN(S_OK);

            auto desc = D3D12_COMPUTE_PIPELINE_STATE_DESC{};
            NVAPI_D3D12_PSO_SET_SHADER_EXTENSION_SLOT_DESC extensionDesc{};
            extensionDesc.baseVersion = NV_PSO_EXTENSION_DESC_VER;
            extensionDesc.psoExtension = NV_PSO_SET_SHADER_EXTNENSION_SLOT_AND_SPACE;
            extensionDesc.version = NV_SET_SHADER_EXTENSION_SLOT_DESC_VER;
            const NVAPI_D3D12_PSO_EXTENSION_DESC* extensions[] = {&extensionDesc};
            ID3D12PipelineState* pipelineState = nullptr;
            REQUIRE(NvAPI_D3D12_CreateComputePipelineState(&device, &desc, 1, extensions, &pipelineState) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("SetDepthBoundsTestValues returns OK") {
        auto min = 0.4f;
        auto max = 0.7f;
        REQUIRE_CALL(commandList, OMSetDepthBounds(min, max));

        REQUIRE(NvAPI_D3D12_SetDepthBoundsTestValues(&commandList, min, max) == NVAPI_OK);
    }

    SECTION("CreateCubinComputeShader returns OK") {
        const void* cubinData = nullptr;
        auto cubinSize = 2U;
        auto blockX = 3U;
        auto blockY = 4U;
        auto blockZ = 5U;
        NVDX_ObjectHandle handle{};
        REQUIRE_CALL(device, CreateCubinComputeShaderWithName(cubinData, cubinSize, blockX, blockY, blockZ, _, _))
            .WITH(_6 == std::string(""))
            .SIDE_EFFECT(*_7 = reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_CreateCubinComputeShader(static_cast<ID3D12Device*>(&device), cubinData, cubinSize, blockX, blockY, blockZ, &handle) == NVAPI_OK);
        REQUIRE(handle == reinterpret_cast<NVDX_ObjectHandle>(0x912122));
    }

    SECTION("CreateCubinComputeShader with null device returns invalid-argument") {
        const void* cubinData = nullptr;
        auto cubinSize = 2U;
        auto blockX = 3U;
        auto blockY = 4U;
        auto blockZ = 5U;
        NVDX_ObjectHandle handle{};
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShader(nullptr, cubinData, cubinSize, blockX, blockY, blockZ, &handle) == NVAPI_INVALID_ARGUMENT);
    }

    SECTION("CreateCubinComputeShaderWithName returns OK") {
        const void* cubinData = nullptr;
        auto cubinSize = 2U;
        auto blockX = 3U;
        auto blockY = 4U;
        auto blockZ = 5U;
        auto shaderName = "shader";
        NVDX_ObjectHandle handle{};
        REQUIRE_CALL(device, CreateCubinComputeShaderWithName(cubinData, cubinSize, blockX, blockY, blockZ, shaderName, _))
            .WITH(_6 == std::string("shader"))
            .SIDE_EFFECT(*_7 = reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderWithName(static_cast<ID3D12Device*>(&device), cubinData, cubinSize, blockX, blockY, blockZ, shaderName, &handle) == NVAPI_OK);
        REQUIRE(handle == reinterpret_cast<NVDX_ObjectHandle>(0x912122));
    }

    SECTION("CreateCubinComputeShaderWithName with null device returns invalid-argument") {
        const void* cubinData = nullptr;
        auto cubinSize = 2U;
        auto blockX = 3U;
        auto blockY = 4U;
        auto blockZ = 5U;
        auto shaderName = "shader";
        NVDX_ObjectHandle handle{};
        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderWithName(nullptr, cubinData, cubinSize, blockX, blockY, blockZ, shaderName, &handle) == NVAPI_INVALID_ARGUMENT);
    }

    SECTION("DestroyCubinComputeShader returns OK") {
        auto handle = reinterpret_cast<NVDX_ObjectHandle>(0x912122);
        REQUIRE_CALL(device, DestroyCubinComputeShader(_))
            .WITH(_1 == reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_DestroyCubinComputeShader(static_cast<ID3D12Device*>(&device), handle) == NVAPI_OK);
    }

    SECTION("GetCudaTextureObject/GetCudaSurfaceObject returns OK") {
        NvU32 handle;
        D3D12_CPU_DESCRIPTOR_HANDLE srvHandle = {0x123456};
        D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle = {0x654321};
        REQUIRE_CALL(device, GetCudaTextureObject(_, _, _))
            .LR_WITH(_1.ptr == srvHandle.ptr && _2.ptr == samplerHandle.ptr)
            .RETURN(S_OK)
            .TIMES(1);
        REQUIRE_CALL(device, GetCudaSurfaceObject(_, _))
            .LR_WITH(_1.ptr == srvHandle.ptr)
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_GetCudaTextureObject(static_cast<ID3D12Device*>(&device), srvHandle, samplerHandle, &handle) == NVAPI_OK);
        REQUIRE(NvAPI_D3D12_GetCudaSurfaceObject(static_cast<ID3D12Device*>(&device), srvHandle, &handle) == NVAPI_OK);
    }

    SECTION("CaptureUAVInfo returns OK") {
        REQUIRE_CALL(device, CaptureUAVInfo(_))
            .RETURN(S_OK)
            .TIMES(1);

        NVAPI_UAV_INFO info{};
        REQUIRE(NvAPI_D3D12_CaptureUAVInfo(static_cast<ID3D12Device*>(&device), &info) == NVAPI_OK);
    }

    SECTION("IsFatbinPTXSupported returns OK") {
        auto isPTXSupported = false;
        REQUIRE(NvAPI_D3D12_IsFatbinPTXSupported(static_cast<ID3D12Device*>(&device), &isPTXSupported) == NVAPI_OK);
        REQUIRE(isPTXSupported == true);
    }

    SECTION("LaunchCubinShader returns OK") {
        auto handle = reinterpret_cast<NVDX_ObjectHandle>(0x912122);
        auto blockX = 1U;
        auto blockY = 2U;
        auto blockZ = 3U;
        auto smemSize = 0U;
        const void* params = nullptr;
        auto paramSize = 4U;
        const void* rawParam = nullptr;
        auto rawParamCount = 0U;
        REQUIRE_CALL(commandList, LaunchCubinShaderEx(_, blockX, blockY, blockZ, smemSize, params, paramSize, rawParam, rawParamCount))
            .SIDE_EFFECT(_1 = reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_LaunchCubinShader(static_cast<ID3D12GraphicsCommandList*>(&commandList), handle, blockX, blockY, blockZ, params, paramSize) == NVAPI_OK);
    }

    SECTION("Create and Launch CuBIN with SMEM returns OK") {
        const void* cubinData = nullptr;
        auto cubinSize = 2U;
        auto blockX = 3U;
        auto blockY = 4U;
        auto blockZ = 5U;
        auto smemSize = 6U;
        auto shaderName = "shader";
        NVDX_ObjectHandle handle{};
        const void* params = nullptr;
        auto paramSize = 7U;
        const void* rawParam = nullptr;
        auto rawParamCount = 0U;
        REQUIRE_CALL(device, CreateCubinComputeShaderWithName(cubinData, cubinSize, blockX, blockY, blockZ, shaderName, _))
            .SIDE_EFFECT(*_7 = reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);
        REQUIRE_CALL(commandList, LaunchCubinShaderEx(_, blockX, blockY, blockZ, smemSize, params, paramSize, rawParam, rawParamCount))
            .WITH(_1 == reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderEx(static_cast<ID3D12Device*>(&device), cubinData, cubinSize, blockX, blockY, blockZ, smemSize, shaderName, &handle) == NVAPI_OK);
        REQUIRE(NvAPI_D3D12_LaunchCubinShader(static_cast<ID3D12GraphicsCommandList*>(&commandList), handle, blockX, blockY, blockZ, params, paramSize) == NVAPI_OK);
    }

    SECTION("Launch CuBIN without ID3D12GraphicsCommandListExt1 returns OK") {
        ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt2), _))
            .RETURN(E_NOINTERFACE);
        ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt1), _))
            .RETURN(E_NOINTERFACE);

        auto handle = reinterpret_cast<NVDX_ObjectHandle>(0x912122);
        auto blockX = 1U;
        auto blockY = 2U;
        auto blockZ = 3U;
        const void* params = nullptr;
        auto paramSize = 4U;
        REQUIRE_CALL(commandList, LaunchCubinShader(_, blockX, blockY, blockZ, params, paramSize))
            .WITH(_1 == reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
            .RETURN(S_OK)
            .TIMES(1);
        FORBID_CALL(commandList, LaunchCubinShaderEx(_, _, _, _, _, _, _, _, _));

        REQUIRE(NvAPI_D3D12_LaunchCubinShader(static_cast<ID3D12GraphicsCommandList*>(&commandList), reinterpret_cast<NVDX_ObjectHandle>(handle), blockX, blockY, blockZ, params, paramSize) == NVAPI_OK);
    }

    SECTION("CuBIN64 functions succeed") {
        auto t = std::make_unique<DefaultTestEnvironment>();
        auto otherDevice = t->D3D12Device();
        auto otherDeviceRefCount = 0;
        auto e = t->ConfigureExpectations();

        ALLOW_CALL(*otherDevice, AddRef())
            .LR_SIDE_EFFECT(otherDeviceRefCount++)
            .RETURN(otherDeviceRefCount);
        ALLOW_CALL(*otherDevice, Release())
            .LR_SIDE_EFFECT(otherDeviceRefCount--)
            .RETURN(otherDeviceRefCount);
        ALLOW_CALL(*otherDevice, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
            .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt2*>(otherDevice))
            .LR_SIDE_EFFECT(otherDeviceRefCount++)
            .RETURN(S_OK);
        ALLOW_CALL(*otherDevice, SupportsCubin64bit())
            .RETURN(true);

        REQUIRE(NvAPI_Initialize() == NVAPI_OK);

        SECTION("CreateCubinComputeShaderExV2 without any ID3D12DeviceExt2 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
                .RETURN(E_NOINTERFACE);

            REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderExV2(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("CreateCubinComputeShaderExV2 without any CuBIN64 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, SupportsCubin64bit())
                .RETURN(false);

            REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderExV2(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("CreateCubinComputeShaderExV2 with null argument returns invalid-pointer") {
            REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderExV2(nullptr) == NVAPI_INVALID_POINTER);
        }

        SECTION("CreateCubinComputeShaderExV2 returns OK") {
            REQUIRE_CALL(device, CreateCubinComputeShaderExV2(_))
                .WITH(_1->pShaderName == std::string("shader"))
                .SIDE_EFFECT(_1->hShader = reinterpret_cast<D3D12_CUBIN_DATA_HANDLE*>(0x912122))
                .RETURN(S_OK)
                .TIMES(1);

            NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS params{};
            params.structSizeIn = sizeof(params);
            params.pDevice = &device;
            params.pShaderName = "shader";
            REQUIRE(NvAPI_D3D12_CreateCubinComputeShaderExV2(&params) == NVAPI_OK);
            REQUIRE(params.hShader == reinterpret_cast<NVDX_ObjectHandle>(0x912122));
        }

        SECTION("GetCudaMergedTextureSamplerObject without any ID3D12DeviceExt2 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
                .RETURN(E_NOINTERFACE);

            REQUIRE(NvAPI_D3D12_GetCudaMergedTextureSamplerObject(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("GetCudaMergedTextureSamplerObject without any CuBIN64 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, SupportsCubin64bit())
                .RETURN(false);

            REQUIRE(NvAPI_D3D12_GetCudaMergedTextureSamplerObject(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("GetCudaMergedTextureSamplerObject with null argument returns invalid-pointer") {
            REQUIRE(NvAPI_D3D12_GetCudaMergedTextureSamplerObject(nullptr) == NVAPI_INVALID_POINTER);
        }

        SECTION("GetCudaMergedTextureSamplerObject returns Ok") {
            REQUIRE_CALL(device, GetCudaMergedTextureSamplerObject(_))
                .SIDE_EFFECT(_1->textureHandle = 0x1234)
                .RETURN(S_OK)
                .TIMES(1);

            NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS params{};
            params.structSizeIn = sizeof(params);
            params.pDevice = &device;
            params.texDesc = {.ptr = 0x9876};
            REQUIRE(NvAPI_D3D12_GetCudaMergedTextureSamplerObject(&params) == NVAPI_OK);
            REQUIRE(params.textureHandle == 0x1234);
        }

        SECTION("GetCudaIndependentDescriptorObject without any ID3D12DeviceExt2 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
                .RETURN(E_NOINTERFACE);

            REQUIRE(NvAPI_D3D12_GetCudaIndependentDescriptorObject(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("GetCudaIndependentDescriptorObject without any CuBIN64 support returns no-implementation") {
            ALLOW_CALL(*otherDevice, SupportsCubin64bit())
                .RETURN(false);

            REQUIRE(NvAPI_D3D12_GetCudaIndependentDescriptorObject(nullptr) == NVAPI_NO_IMPLEMENTATION);
        }

        SECTION("GetCudaIndependentDescriptorObject with null argument returns invalid-pointer") {
            REQUIRE(NvAPI_D3D12_GetCudaIndependentDescriptorObject(nullptr) == NVAPI_INVALID_POINTER);
        }

        SECTION("GetCudaIndependentDescriptorObject returns Ok") {
            REQUIRE_CALL(device, GetCudaIndependentDescriptorObject(_))
                .SIDE_EFFECT(_1->handle = 0x1234)
                .RETURN(S_OK)
                .TIMES(1);

            NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS params{};
            params.structSizeIn = sizeof(params);
            params.pDevice = &device;
            params.type = NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_SURFACE;
            params.desc = {.ptr = 0x9876};
            REQUIRE(NvAPI_D3D12_GetCudaIndependentDescriptorObject(&params) == NVAPI_OK);
            REQUIRE(params.handle == 0x1234);
        }

        CHECK(otherDeviceRefCount == 0);
    }

    SECTION("GetRaytracingCaps succeeds") {
        auto t = std::make_unique<DefaultTestEnvironment>();
        auto e = t->ConfigureExpectations();

        SECTION("GetRaytracingCaps returns OK") {
            LUID luid{};

#if defined(_MSC_VER)
            ALLOW_CALL(device, GetAdapterLuid())
                .LR_RETURN(luid);
#else
            ALLOW_CALL(device, GetAdapterLuid(_))
                .LR_SIDE_EFFECT(*_1 = luid)
                .LR_RETURN(_1);
#endif

            SECTION("GetRaytracingCaps with reorder support returns OK") {
                ALLOW_CALL(*t->Vk(), GetDeviceExtensions(_, _))
                    .RETURN(std::set<std::string>{VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME, VK_NV_RAY_TRACING_INVOCATION_REORDER_EXTENSION_NAME});
                ALLOW_CALL(*t->Vk(), GetPhysicalDeviceProperties2(_, _, _))
                    .SIDE_EFFECT(
                        VkMock::ConfigureGetPhysicalDeviceProperties2(_3,
                            [&luid](auto vkProps) {
                                memcpy(&vkProps.idProps->deviceLUID, &luid, sizeof(luid));
                                vkProps.idProps->deviceLUIDValid = VK_TRUE;
                                vkProps.driverProps->driverID = VK_DRIVER_ID_NVIDIA_PROPRIETARY;
                                vkProps.rayTracingInvocationReorderProps->rayTracingInvocationReorderReorderingHint = VK_RAY_TRACING_INVOCATION_REORDER_MODE_REORDER_NV;
                            }));

                SECTION("GetRaytracingCaps with reorder support and with NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD support returns OK and claims that thread reordering is supported") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD)))
                        .RETURN(true);

                    REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                    auto caps = NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_NONE;
                    REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_THREAD_REORDERING, &caps, sizeof(caps)) == NVAPI_OK);
                    REQUIRE(caps == NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_STANDARD);
                }

                SECTION("GetRaytracingCaps with reorder support but without NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD support returns OK and claims that thread reordering is not supported") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD)))
                        .RETURN(false);

                    REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                    auto caps = NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_STANDARD;
                    REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_THREAD_REORDERING, &caps, sizeof(caps)) == NVAPI_OK);
                    REQUIRE(caps == NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_NONE);
                }
            }

            SECTION("GetRaytracingCaps without reorder support but with NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD support returns OK and claims that thread reordering is not supported") {
                ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_HIT_OBJECT_REORDER_THREAD)))
                    .RETURN(true);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                auto caps = NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_STANDARD;
                REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_THREAD_REORDERING, &caps, sizeof(caps)) == NVAPI_OK);
                REQUIRE(caps == NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_NONE);
            }

            SECTION("GetRaytracingCaps without VKD3D-Proton support returns OK and claims that thread reordering is not supported") {
                ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
                    .RETURN(E_NOTIMPL);
                ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
                    .RETURN(E_NOTIMPL);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                auto caps = NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_STANDARD;
                REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_THREAD_REORDERING, &caps, sizeof(caps)) == NVAPI_OK);
                REQUIRE(caps == NVAPI_D3D12_RAYTRACING_THREAD_REORDERING_CAP_NONE);
            }
        }

        SECTION("GetRaytracingCaps returns OK and claims that Opacity Micromap is supported") {
            ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
                .RETURN(true);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS caps = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_NONE;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_OPACITY_MICROMAP, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_STANDARD);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Opacity Micromap is not supported without the OMM extension") {
            ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
                .RETURN(false);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS caps = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_STANDARD;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_OPACITY_MICROMAP, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Opacity Micromap is not supported below ID3D12DeviceExt5") {
            ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
                .RETURN(true);
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
                .RETURN(E_NOINTERFACE);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS caps = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_STANDARD;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_OPACITY_MICROMAP, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Opacity Micromap is not supported without the NVAPI device extension") {
            ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt), _))
                .RETURN(E_NOINTERFACE);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAPS caps = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_STANDARD;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_OPACITY_MICROMAP, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Displacement Micromap is not supported") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_DISPLACEMENT_MICROMAP_CAPS caps{};
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_DISPLACEMENT_MICROMAP, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_DISPLACEMENT_MICROMAP_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Cluster Operations is not supported") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAPS caps{};
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_CLUSTER_OPERATIONS, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_CLUSTER_OPERATIONS_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Partitioned TLAS is not supported") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAPS caps{};
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_PARTITIONED_TLAS, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_PARTITIONED_TLAS_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Spheres is not supported") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_SPHERES_CAPS caps{};
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_SPHERES, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_SPHERES_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Spheres is supported with the Spheres extension") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
                .RETURN(true);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_SPHERES_CAPS caps = NVAPI_D3D12_RAYTRACING_SPHERES_CAP_NONE;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_SPHERES, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_SPHERES_CAP_STANDARD);
        }

        SECTION("GetRaytracingCaps returns OK and claims that Linear Swept Spheres is not supported") {
            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAPS caps{};
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_LINEAR_SWEPT_SPHERES, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAP_NONE);
        }

        SECTION("GetRaytracingCaps returns OK and claims that LSS is supported with the LSS extension") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
                .RETURN(true);

            REQUIRE(NvAPI_Initialize() == NVAPI_OK);

            NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAPS caps = NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAP_NONE;
            REQUIRE(NvAPI_D3D12_GetRaytracingCaps(static_cast<ID3D12Device*>(&device), NVAPI_D3D12_RAYTRACING_CAPS_TYPE_LINEAR_SWEPT_SPHERES, &caps, sizeof(caps)) == NVAPI_OK);
            REQUIRE(caps == NVAPI_D3D12_RAYTRACING_LINEAR_SWEPT_SPHERES_CAP_STANDARD);
        }
    }

    SECTION("D3DLowLatencyDevice methods succeed") {
        auto t = std::make_unique<DefaultTestEnvironment>();
        auto e = t->ConfigureExpectations();

        ALLOW_CALL(commandQueue, GetDevice(__uuidof(ID3DLowLatencyDevice), _))
            .LR_SIDE_EFFECT(*_2 = static_cast<ID3DLowLatencyDevice*>(&lowLatencyDevice))
            .LR_SIDE_EFFECT(lowLatencyDeviceRefCount++)
            .RETURN(S_OK);
        ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D12DeviceChild), _))
            .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceChild*>(&commandQueue))
            .LR_SIDE_EFFECT(commandQueueRefCount++)
            .RETURN(S_OK);
        ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3DLowLatencyDevice), _))
            .RETURN(E_NOINTERFACE);
        ALLOW_CALL(device, QueryInterface(__uuidof(ID3DLowLatencyDevice), _))
            .LR_SIDE_EFFECT(*_2 = static_cast<ID3DLowLatencyDevice*>(&lowLatencyDevice))
            .LR_SIDE_EFFECT(lowLatencyDeviceRefCount++)
            .RETURN(S_OK);
        ALLOW_CALL(lowLatencyDevice, AddRef())
            .LR_SIDE_EFFECT(lowLatencyDeviceRefCount++)
            .RETURN(lowLatencyDeviceRefCount);
        ALLOW_CALL(lowLatencyDevice, Release())
            .LR_SIDE_EFFECT(lowLatencyDeviceRefCount--)
            .RETURN(lowLatencyDeviceRefCount);
        ALLOW_CALL(lowLatencyDevice, SupportsLowLatency())
            .RETURN(true);

        SECTION("NotifyOutOfBandCommandQueue succeeds") {
            SECTION("NotifyOutOfBandCommandQueue returns OK") {
                REQUIRE_CALL(commandQueue, NotifyOutOfBandCommandQueue(static_cast<D3D12_OUT_OF_BAND_CQ_TYPE>(OUT_OF_BAND_RENDER)))
                    .RETURN(S_OK);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);
                REQUIRE(NvAPI_D3D12_NotifyOutOfBandCommandQueue(&commandQueue, OUT_OF_BAND_RENDER) == NVAPI_OK);
            }

            SECTION("NotifyOutOfBandCommandQueue with null command queue returns invalid-pointer") {
                REQUIRE(NvAPI_Initialize() == NVAPI_OK);
                REQUIRE(NvAPI_D3D12_NotifyOutOfBandCommandQueue(nullptr, OUT_OF_BAND_RENDER) == NVAPI_INVALID_POINTER);
            }
        }

        SECTION("SetAsyncFrameMarker succeeds") {
            SECTION("SetAsyncFrameMarker returns OK") {
                REQUIRE_CALL(lowLatencyDevice, SetLatencyMarker(1ULL, VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_START_NV))
                    .RETURN(S_OK);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER1;
                params.frameID = 123ULL;
                params.markerType = OUT_OF_BAND_RENDERSUBMIT_START;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) == NVAPI_OK);
            }

            SECTION("SetAsyncFrameMarker drops PC_LATENCY_PING and returns OK") {
                FORBID_CALL(lowLatencyDevice, SetLatencyMarker(_, _));

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER1;
                params.frameID = 123ULL;
                params.markerType = PC_LATENCY_PING;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) == NVAPI_OK);
            }

            SECTION("SetAsyncFrameMarker with second command queue from the same device uses the same D3DLowLatencyDevice") {
                D3D12Vkd3dCommandQueueMock otherCommandQueue;
                ALLOW_CALL(otherCommandQueue, QueryInterface(__uuidof(ID3D12CommandQueue), _))
                    .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12CommandQueue*>(&otherCommandQueue))
                    .RETURN(S_OK);
                ALLOW_CALL(otherCommandQueue, QueryInterface(__uuidof(ID3D12DeviceChild), _))
                    .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceChild*>(&otherCommandQueue))
                    .RETURN(S_OK);
                ALLOW_CALL(otherCommandQueue, QueryInterface(__uuidof(ID3D11DeviceChild), _))
                    .RETURN(E_NOINTERFACE);
                ALLOW_CALL(otherCommandQueue, AddRef())
                    .RETURN(1);
                ALLOW_CALL(otherCommandQueue, Release())
                    .RETURN(1);
                ALLOW_CALL(otherCommandQueue, GetDevice(__uuidof(ID3DLowLatencyDevice), _))
                    .LR_SIDE_EFFECT(*_2 = static_cast<ID3DLowLatencyDevice*>(&lowLatencyDevice))
                    .LR_SIDE_EFFECT(lowLatencyDeviceRefCount++)
                    .RETURN(S_OK);
                ALLOW_CALL(otherCommandQueue, QueryInterface(__uuidof(ID3DLowLatencyDevice), _))
                    .RETURN(E_NOINTERFACE);

                REQUIRE_CALL(lowLatencyDevice, SetLatencyMarker(_, VK_LATENCY_MARKER_OUT_OF_BAND_RENDERSUBMIT_START_NV))
                    .RETURN(S_OK)
                    .TIMES(4);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER1;
                params.frameID = 123ULL;
                params.markerType = OUT_OF_BAND_RENDERSUBMIT_START;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) == NVAPI_OK);
                params.frameID = 124ULL;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&otherCommandQueue, &params) == NVAPI_OK);
                params.frameID = 125ULL;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) == NVAPI_OK);
                params.frameID = 126ULL;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&otherCommandQueue, &params) == NVAPI_OK);
            }

            SECTION("SetAsyncFrameMarker with unknown struct version returns incompatible-struct-version") {
                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER1 + 1;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
            }

            SECTION("SetAsyncFrameMarker with current struct version returns not incompatible-struct-version") {
                ALLOW_CALL(lowLatencyDevice, SetLatencyMarker(_, _))
                    .RETURN(S_OK);

                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(&commandQueue, &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
            }

            SECTION("SetAsyncFrameMarker with null command queue returns invalid-pointer") {
                REQUIRE(NvAPI_Initialize() == NVAPI_OK);

                NV_ASYNC_FRAME_MARKER_PARAMS params{};
                params.version = NV_ASYNC_FRAME_MARKER_PARAMS_VER;
                REQUIRE(NvAPI_D3D12_SetAsyncFrameMarker(nullptr, &params) == NVAPI_INVALID_POINTER);
            }
        }
    }

    CHECK(deviceRefCount == 0);
    CHECK(commandListRefCount == 0);
    CHECK(commandQueueRefCount == 0);
    CHECK(lowLatencyDeviceRefCount == 0);
}

TEST_CASE("D3D12 raytracing methods succeed", "[.d3d12]") {
    D3D12Vkd3dDeviceMock device;
    D3D12Vkd3dCommandQueueMock commandQueue;
    D3D12Vkd3dGraphicsCommandListMock commandList;
    auto deviceRefCount = 0;
    auto commandListRefCount = 0;
    auto commandQueueRefCount = 0;

    ALLOW_CALL(device, QueryInterface(__uuidof(IUnknown), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<IUnknown*>(static_cast<ID3D12Device*>(&device)))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt2), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt2*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt4), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt4*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt5), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12DeviceExt5*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(device, QueryInterface(__uuidof(ID3D12DeviceExt6), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(device, AddRef())
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(deviceRefCount);
    ALLOW_CALL(device, Release())
        .LR_SIDE_EFFECT(deviceRefCount--)
        .RETURN(deviceRefCount);

    ALLOW_CALL(device, QueryInterface(__uuidof(ID3DLowLatencyDevice), _))
        .RETURN(E_NOINTERFACE);

    ALLOW_CALL(device, GetExtensionSupport(_))
        .RETURN(true);
    ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
        .RETURN(false);
    ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_NV_CLUSTER_ACCELERATION_STRUCTURE))
        .RETURN(false);
    ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_NV_PARTITIONED_ACCELERATION_STRUCTURE))
        .RETURN(false);
    ALLOW_CALL(device, SupportsCubin64bit())
        .RETURN(true);
    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
        .RETURN(false);
    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
        .RETURN(false);
    ALLOW_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_NONE))
        .RETURN(true);

    ALLOW_CALL(commandList, QueryInterface(__uuidof(IUnknown), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<IUnknown*>(static_cast<ID3D12GraphicsCommandList1*>(&commandList)))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandList), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandList*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandList1), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandList1*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt1), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt2), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12GraphicsCommandListExt2*>(&commandList))
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandList, QueryInterface(__uuidof(ID3D12GraphicsCommandListExt3), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(commandList, AddRef())
        .LR_SIDE_EFFECT(commandListRefCount++)
        .RETURN(commandListRefCount);
    ALLOW_CALL(commandList, Release())
        .LR_SIDE_EFFECT(commandListRefCount--)
        .RETURN(commandListRefCount);
    ALLOW_CALL(commandList, GetDevice(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);

    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D12CommandQueue), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12CommandQueue*>(&commandQueue))
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D12CommandQueueExt), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12CommandQueueExt*>(&commandQueue))
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(S_OK);
    ALLOW_CALL(commandQueue, QueryInterface(__uuidof(ID3D11DeviceChild), _))
        .RETURN(E_NOINTERFACE);
    ALLOW_CALL(commandQueue, AddRef())
        .LR_SIDE_EFFECT(commandQueueRefCount++)
        .RETURN(commandQueueRefCount);
    ALLOW_CALL(commandQueue, Release())
        .LR_SIDE_EFFECT(commandQueueRefCount--)
        .RETURN(commandQueueRefCount);
    ALLOW_CALL(commandQueue, GetDevice(__uuidof(ID3D12Device), _))
        .LR_SIDE_EFFECT(*_2 = static_cast<ID3D12Device*>(&device))
        .LR_SIDE_EFFECT(deviceRefCount++)
        .RETURN(S_OK);

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx succeeds") {
        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx returns OK") {
            NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
            NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
            params.pDesc = &desc;
            params.pInfo = &info;

            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS d3d12Desc{};
            std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometryDescs{};
            REQUIRE_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, &info))
                .LR_SIDE_EFFECT({
                    d3d12Desc = *_1;

                    // we know that our implementation passes pointer to data in stack-allocated vector in pGeometryDescs
                    // so we need to copy it before the function returns and the vector is destroyed
                    if (_1->Type == D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL && _1->DescsLayout == D3D12_ELEMENTS_LAYOUT_ARRAY)
                        geometryDescs.assign(_1->pGeometryDescs, _1->pGeometryDescs + _1->NumDescs);
                });

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with TLAS") {
                desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
                desc.instanceDescs = D3D12_GPU_VIRTUAL_ADDRESS{};

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.InstanceDescs == desc.instanceDescs);
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for pointer array") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[1].triangles.IndexBuffer = 4;
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx[0], &geometryDescEx[1]};

                desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
                desc.numDescs = 2;
                desc.ppGeometryDescs = geometryDescExArray;

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);

                REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for array") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
                desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
                desc.numDescs = 2;
                desc.pGeometryDescs = geometryDescEx;
                desc.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX);

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for triangles geometry") {
                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescEx[0].triangles.IndexBuffer = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescEx[1].triangles.IndexBuffer = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
                }

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with AABBs geometry") {
                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescEx[0].aabbs.AABBCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescEx[1].aabbs.AABBCount = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescEx[0].aabbs.AABBCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescEx[1].aabbs.AABBCount);
                }

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for Spheres geometry") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
                        .RETURN(true);

                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX;
                    geometryDescEx[0].spheres.vertexCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX;
                    geometryDescEx[1].spheres.vertexCount = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_SPHERES_NVAPI);
                    // Misuse first pointer type in union to cast
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_SPHERES_DESC*>(geometryDescs[0].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[0].spheres.vertexCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_SPHERES_NVAPI);
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_SPHERES_DESC*>(geometryDescs[1].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[1].spheres.vertexCount);
                }

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for LSS geometry") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
                        .RETURN(true);

                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX;
                    geometryDescEx[0].lss.vertexCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX;
                    geometryDescEx[1].lss.vertexCount = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_LSS_NVAPI);
                    // See above
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_LSS_DESC*>(geometryDescs[0].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[0].lss.vertexCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_LSS_NVAPI);
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_LSS_DESC*>(geometryDescs[1].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[1].lss.vertexCount);
                }
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for array of R520 structures") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520 geometryDescExR520[2];
                desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
                desc.numDescs = 2;
                desc.pGeometryDescs = reinterpret_cast<NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX*>(geometryDescExR520);
                desc.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520);

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for triangles geometry") {
                    geometryDescExR520[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescExR520[0].triangles.IndexBuffer = 3;
                    geometryDescExR520[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescExR520[1].triangles.IndexBuffer = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescExR520[0].triangles.IndexBuffer);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescExR520[1].triangles.IndexBuffer);
                }

                SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with AABBs geometry") {
                    geometryDescExR520[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescExR520[0].aabbs.AABBCount = 3;
                    geometryDescExR520[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescExR520[1].aabbs.AABBCount = 4;

                    REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                    REQUIRE(d3d12Desc.DescsLayout == desc.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescExR520[0].aabbs.AABBCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescExR520[1].aabbs.AABBCount);
                }
            }
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with unknown struct version returns incompatible-struct-version") {
            NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with current struct version returns not incompatible-struct-version") {
            // This test should fail when a header update provides a newer not yet implemented struct version
            NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx succeeds when Opacity Micromaps are supported") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
        params.pDesc = &desc;
        params.pInfo = &info;

        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS d3d12Desc{};
        std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometryDescs{};
        std::vector<D3D12_GPU_VIRTUAL_ADDRESS> ommArrays{};
        REQUIRE_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, &info))
            .LR_SIDE_EFFECT({
                d3d12Desc = *_1;

                if (_1->Type == D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL && _1->DescsLayout == D3D12_ELEMENTS_LAYOUT_ARRAY) {
                    geometryDescs.assign(_1->pGeometryDescs, _1->pGeometryDescs + _1->NumDescs);
                    ommArrays.clear();
                    for (UINT i = 0; i < _1->NumDescs; i++)
                        if (_1->pGeometryDescs[i].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES)
                            ommArrays.push_back(_1->pGeometryDescs[i].OmmTriangles.pOmmLinkage->OpacityMicromapArray);
                }
            });

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with TLAS and allow OMM update flag") {
            desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
            desc.instanceDescs = D3D12_GPU_VIRTUAL_ADDRESS{};
            desc.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE(d3d12Desc.InstanceDescs == desc.instanceDescs);
            REQUIRE((d3d12Desc.Flags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) != 0);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for pointer array and allow disable OMMs flag") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
            geometryDescEx.triangles.IndexBuffer = 3;
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx};

            desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
            desc.numDescs = 1;
            desc.ppGeometryDescs = geometryDescExArray;
            desc.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
            REQUIRE((d3d12Desc.Flags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS) != 0);
            REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
            REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx.triangles.IndexBuffer);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for array") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
            desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
            desc.numDescs = 2;
            desc.pGeometryDescs = geometryDescEx;
            desc.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX);

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[1].triangles.IndexBuffer = 4;

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for OMM triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[0].ommTriangles.triangles.IndexBuffer = 3;
                geometryDescEx[0].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x1000};
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[1].ommTriangles.triangles.IndexBuffer = 4;
                geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x2000};

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[0].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[0].ommTriangles.triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[1].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[1].ommTriangles.triangles.IndexBuffer);
                REQUIRE(ommArrays.size() == 2);
                REQUIRE(ommArrays[0] == geometryDescEx[0].ommTriangles.ommAttachment.opacityMicromapArray);
                REQUIRE(ommArrays[1] == geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray);
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with AABBs geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                geometryDescEx[0].aabbs.AABBCount = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                geometryDescEx[1].aabbs.AABBCount = 4;

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescEx[0].aabbs.AABBCount);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescEx[1].aabbs.AABBCount);
            }

            SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for mixed triangles and OMM triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[1].ommTriangles.triangles.IndexBuffer = 4;
                geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x3000};

                REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.NumDescs == desc.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[1].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[1].ommTriangles.triangles.IndexBuffer);
                REQUIRE(ommArrays.size() == 1);
                REQUIRE(ommArrays[0] == geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray);
            }
        }
    }

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx ignores OMM build flags when Opacity Micromaps are not supported") {
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
        params.pDesc = &desc;
        params.pInfo = &info;
        desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;

        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS capturedFlags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_NONE;
        REQUIRE_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, &info))
            .LR_SIDE_EFFECT(capturedFlags = _1->Flags);

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with allow OMM update flag") {
            desc.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) == 0);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with allow disable OMMs flag") {
            desc.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS) == 0);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with allow OMM opacity states update flag") {
            desc.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_OPACITY_STATES_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) == 0);
        }
    }

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx fails for geometry type when extensions are not supported") {
        auto args = GENERATE(
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX,
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX,
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX);

        FORBID_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, _));

        NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
        geometryDescEx.type = args;
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
        params.pDesc = &desc;
        params.pInfo = &info;
        desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
        desc.numDescs = 1;
        desc.geometryDescStrideInBytes = sizeof(geometryDescEx);

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for array") {
            desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
            desc.pGeometryDescs = &geometryDescEx;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with BLAS for pointer array") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx};
            desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
            desc.ppGeometryDescs = geometryDescExArray;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
        }
    }

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx rejects a geometry desc stride that is too small") {
        FORBID_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, _));

        NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
        params.pDesc = &desc;
        params.pInfo = &info;
        desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
        desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
        desc.numDescs = 1;
        desc.pGeometryDescs = &geometryDescEx;
        desc.geometryDescStrideInBytes = 1;

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for triangles geometry") {
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INVALID_ARGUMENT);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for AABBs geometry") {
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INVALID_ARGUMENT);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for OMM triangles geometry") {
            ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
                .RETURN(true);
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INVALID_ARGUMENT);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for Spheres triangles geometry") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
                .RETURN(true);
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INVALID_ARGUMENT);
        }

        SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx for LSS triangles geometry") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
                .RETURN(true);
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX;

            REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INVALID_ARGUMENT);
        }
    }

    SECTION("GetRaytracingAccelerationStructurePrebuildInfoEx with an empty BLAS returns OK") {
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_EX desc{};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO_EX_PARAMS_VER1;
        params.pDesc = &desc;
        params.pInfo = &info;
        desc.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
        desc.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
        desc.numDescs = 0;

        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS d3d12Desc{};
        REQUIRE_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, &info))
            .LR_SIDE_EFFECT(d3d12Desc = *_1);

        REQUIRE(NvAPI_D3D12_GetRaytracingAccelerationStructurePrebuildInfoEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
        REQUIRE(d3d12Desc.NumDescs == 0);
    }

    SECTION("BuildRaytracingAccelerationStructureEx succeeds") {
        SECTION("BuildRaytracingAccelerationStructureEx returns OK") {
            NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_EX desc{};
            NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1;
            params.pDesc = &desc;

            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC d3d12Desc{};
            std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometryDescs{};
            REQUIRE_CALL(commandList, BuildRaytracingAccelerationStructure(_, params.numPostbuildInfoDescs, params.pPostbuildInfoDescs))
                .LR_SIDE_EFFECT({
                    d3d12Desc = *_1;

                    // we know that our implementation passes pointer to data in stack-allocated vector in pGeometryDescs
                    // so we need to copy it before the function returns and the vector is destroyed
                    if (_1->Inputs.Type == D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL && _1->Inputs.DescsLayout == D3D12_ELEMENTS_LAYOUT_ARRAY)
                        geometryDescs.assign(_1->Inputs.pGeometryDescs, _1->Inputs.pGeometryDescs + _1->Inputs.NumDescs);
                });

            SECTION("BuildRaytracingAccelerationStructureEx with TLAS") {
                desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
                desc.inputs.instanceDescs = D3D12_GPU_VIRTUAL_ADDRESS{};

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                REQUIRE(d3d12Desc.Inputs.InstanceDescs == desc.inputs.instanceDescs);
                REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);
            }

            SECTION("BuildRaytracingAccelerationStructureEx with BLAS for pointer array") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[1].triangles.IndexBuffer = 4;
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx[0], &geometryDescEx[1]};

                desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
                desc.inputs.numDescs = 2;
                desc.inputs.ppGeometryDescs = geometryDescExArray;

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);

                REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
            }

            SECTION("BuildRaytracingAccelerationStructureEx with BLAS for array") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
                desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
                desc.inputs.numDescs = 2;
                desc.inputs.pGeometryDescs = geometryDescEx;
                desc.inputs.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX);

                SECTION("BuildRaytracingAccelerationStructureEx for triangles geometry") {
                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescEx[0].triangles.IndexBuffer = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescEx[1].triangles.IndexBuffer = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(d3d12Desc.Inputs.DescsLayout == desc.inputs.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
                    REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                    REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);
                }

                SECTION("BuildRaytracingAccelerationStructureEx for AABBs geometry") {
                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescEx[0].aabbs.AABBCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescEx[1].aabbs.AABBCount = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(d3d12Desc.Inputs.DescsLayout == desc.inputs.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescEx[0].aabbs.AABBCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescEx[1].aabbs.AABBCount);
                    REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                    REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);
                }

                SECTION("BuildRaytracingAccelerationStructureEx for Spheres geometry") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
                        .RETURN(true);

                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX;
                    geometryDescEx[0].spheres.vertexCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX;
                    geometryDescEx[1].spheres.vertexCount = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(geometryDescs[0].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_SPHERES_NVAPI);
                    // Misuse first pointer type in union to cast
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_SPHERES_DESC*>(geometryDescs[0].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[0].spheres.vertexCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_SPHERES_NVAPI);
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_SPHERES_DESC*>(geometryDescs[1].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[1].spheres.vertexCount);
                }

                SECTION("BuildRaytracingAccelerationStructureEx for LSS geometry") {
                    ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
                        .RETURN(true);

                    geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX;
                    geometryDescEx[0].lss.vertexCount = 3;
                    geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX;
                    geometryDescEx[1].lss.vertexCount = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(geometryDescs[0].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_LSS_NVAPI);
                    // See above
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_LSS_DESC*>(geometryDescs[0].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[0].lss.vertexCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_VK_EXT_RAYTRACING_GEOMETRY_TYPE_LSS_NVAPI);
                    REQUIRE(reinterpret_cast<const NVAPI_D3D12_RAYTRACING_GEOMETRY_LSS_DESC*>(geometryDescs[1].OmmTriangles.pTriangles)->vertexCount == geometryDescEx[1].lss.vertexCount);
                }
            }

            SECTION("BuildRaytracingAccelerationStructureEx with BLAS for array of R520 structures") {
                NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520 geometryDescExR520[2];
                desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
                desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
                desc.inputs.numDescs = 2;
                desc.inputs.pGeometryDescs = reinterpret_cast<NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX*>(geometryDescExR520);
                desc.inputs.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX_R520);

                SECTION("BuildRaytracingAccelerationStructureEx for triangles geometry") {
                    geometryDescExR520[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescExR520[0].triangles.IndexBuffer = 3;
                    geometryDescExR520[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                    geometryDescExR520[1].triangles.IndexBuffer = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(d3d12Desc.Inputs.DescsLayout == desc.inputs.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescExR520[0].triangles.IndexBuffer);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                    REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescExR520[1].triangles.IndexBuffer);
                    REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                    REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);
                }

                SECTION("BuildRaytracingAccelerationStructureEx for AABBs geometry") {
                    geometryDescExR520[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescExR520[0].aabbs.AABBCount = 3;
                    geometryDescExR520[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                    geometryDescExR520[1].aabbs.AABBCount = 4;

                    REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                    REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
                    REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                    REQUIRE(d3d12Desc.Inputs.DescsLayout == desc.inputs.descsLayout);
                    REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescExR520[0].aabbs.AABBCount);
                    REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                    REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescExR520[1].aabbs.AABBCount);
                    REQUIRE(d3d12Desc.SourceAccelerationStructureData == desc.sourceAccelerationStructureData);
                    REQUIRE(d3d12Desc.ScratchAccelerationStructureData == desc.scratchAccelerationStructureData);
                }
            }
        }

        SECTION("BuildRaytracingAccelerationStructureEx with unknown struct version returns incompatible-struct-version") {
            NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with current struct version returns not incompatible-struct-version") {
            // This test should fail when a header update provides a newer not yet implemented struct version
            NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("BuildRaytracingAccelerationStructureEx succeeds when Opacity Micromaps are supported") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_EX desc{};
        NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
        params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1;
        params.pDesc = &desc;

        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC d3d12Desc{};
        std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometryDescs{};
        std::vector<D3D12_GPU_VIRTUAL_ADDRESS> ommArrays{};
        REQUIRE_CALL(commandList, BuildRaytracingAccelerationStructure(_, params.numPostbuildInfoDescs, params.pPostbuildInfoDescs))
            .LR_SIDE_EFFECT({
                d3d12Desc = *_1;

                if (_1->Inputs.Type == D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL && _1->Inputs.DescsLayout == D3D12_ELEMENTS_LAYOUT_ARRAY) {
                    geometryDescs.assign(_1->Inputs.pGeometryDescs, _1->Inputs.pGeometryDescs + _1->Inputs.NumDescs);
                    ommArrays.clear();
                    for (UINT i = 0; i < _1->Inputs.NumDescs; i++)
                        if (_1->Inputs.pGeometryDescs[i].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES)
                            ommArrays.push_back(_1->Inputs.pGeometryDescs[i].OmmTriangles.pOmmLinkage->OpacityMicromapArray);
                }
            });

        SECTION("BuildRaytracingAccelerationStructureEx with TLAS and allow OMM update flag") {
            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
            desc.inputs.instanceDescs = D3D12_GPU_VIRTUAL_ADDRESS{};
            desc.inputs.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE(d3d12Desc.DestAccelerationStructureData == desc.destAccelerationStructureData);
            REQUIRE(d3d12Desc.Inputs.InstanceDescs == desc.inputs.instanceDescs);
            REQUIRE((d3d12Desc.Inputs.Flags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) != 0);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with BLAS for pointer array and allow disable OMMs flag") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
            geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
            geometryDescEx.triangles.IndexBuffer = 3;
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx};

            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
            desc.inputs.numDescs = 1;
            desc.inputs.ppGeometryDescs = geometryDescExArray;
            desc.inputs.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS_EX;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
            REQUIRE((d3d12Desc.Inputs.Flags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS) != 0);
            REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
            REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx.triangles.IndexBuffer);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with BLAS for array") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx[2];
            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
            desc.inputs.numDescs = 2;
            desc.inputs.pGeometryDescs = geometryDescEx;
            desc.inputs.geometryDescStrideInBytes = sizeof(NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX);

            SECTION("BuildRaytracingAccelerationStructureEx for triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[1].triangles.IndexBuffer = 4;

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[1].Triangles.IndexBuffer == geometryDescEx[1].triangles.IndexBuffer);
            }

            SECTION("BuildRaytracingAccelerationStructureEx for OMM triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[0].ommTriangles.triangles.IndexBuffer = 3;
                geometryDescEx[0].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x1000};
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[1].ommTriangles.triangles.IndexBuffer = 4;
                geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x2000};

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[0].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[0].ommTriangles.triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[1].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[1].ommTriangles.triangles.IndexBuffer);
                REQUIRE(ommArrays.size() == 2);
                REQUIRE(ommArrays[0] == geometryDescEx[0].ommTriangles.ommAttachment.opacityMicromapArray);
                REQUIRE(ommArrays[1] == geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray);
            }

            SECTION("BuildRaytracingAccelerationStructureEx for AABBs geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                geometryDescEx[0].aabbs.AABBCount = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS_EX;
                geometryDescEx[1].aabbs.AABBCount = 4;

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                REQUIRE(geometryDescs[0].AABBs.AABBCount == geometryDescEx[0].aabbs.AABBCount);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS);
                REQUIRE(geometryDescs[1].AABBs.AABBCount == geometryDescEx[1].aabbs.AABBCount);
            }

            SECTION("BuildRaytracingAccelerationStructureEx for mixed triangles and OMM triangles geometry") {
                geometryDescEx[0].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
                geometryDescEx[0].triangles.IndexBuffer = 3;
                geometryDescEx[1].type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX;
                geometryDescEx[1].ommTriangles.triangles.IndexBuffer = 4;
                geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{0x3000};

                REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
                REQUIRE(d3d12Desc.Inputs.NumDescs == desc.inputs.numDescs);
                REQUIRE(geometryDescs[0].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES);
                REQUIRE(geometryDescs[0].Triangles.IndexBuffer == geometryDescEx[0].triangles.IndexBuffer);
                REQUIRE(geometryDescs[1].Type == D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES);
                REQUIRE(geometryDescs[1].OmmTriangles.pTriangles->IndexBuffer == geometryDescEx[1].ommTriangles.triangles.IndexBuffer);
                REQUIRE(ommArrays.size() == 1);
                REQUIRE(ommArrays[0] == geometryDescEx[1].ommTriangles.ommAttachment.opacityMicromapArray);
            }
        }
    }

    SECTION("BuildRaytracingAccelerationStructureEx ignores OMM build flags when Opacity Micromaps are not supported") {
        NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
        geometryDescEx.type = NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES_EX;
        geometryDescEx.triangles.IndexBuffer = 3;
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_EX desc{};
        NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
        params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1;
        params.pDesc = &desc;

        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS capturedFlags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_NONE;
        REQUIRE_CALL(commandList, BuildRaytracingAccelerationStructure(_, _, _))
            .LR_SIDE_EFFECT(capturedFlags = _1->Inputs.Flags);

        SECTION("BuildRaytracingAccelerationStructureEx with TLAS and allow OMM update flag") {
            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
            desc.inputs.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) == 0);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with TLAS and allow disable OMMs flag") {
            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
            desc.inputs.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS_EX;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS) == 0);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with BLAS and allow OMM update flag") {
            desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
            desc.inputs.numDescs = 1;
            desc.inputs.pGeometryDescs = &geometryDescEx;
            desc.inputs.geometryDescStrideInBytes = sizeof(geometryDescEx);
            desc.inputs.flags = NVAPI_D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE_EX;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE((capturedFlags & D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_UPDATE) == 0);
        }
    }

    SECTION("BuildRaytracingAccelerationStructureEx fails for geometry type when extensions are not supported") {
        auto args = GENERATE(
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_OMM_TRIANGLES_EX,
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_SPHERES_EX,
            NVAPI_D3D12_RAYTRACING_GEOMETRY_TYPE_LSS_EX);

        FORBID_CALL(commandList, BuildRaytracingAccelerationStructure(_, _, _));

        NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX geometryDescEx{};
        geometryDescEx.type = args;
        NVAPI_D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_EX desc{};
        NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS params{};
        params.version = NVAPI_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_EX_PARAMS_VER1;
        params.pDesc = &desc;
        desc.inputs.type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
        desc.inputs.numDescs = 1;
        desc.inputs.geometryDescStrideInBytes = sizeof(geometryDescEx);

        SECTION("BuildRaytracingAccelerationStructureEx with BLAS for array") {
            desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
            desc.inputs.pGeometryDescs = &geometryDescEx;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NOT_SUPPORTED);
        }

        SECTION("BuildRaytracingAccelerationStructureEx with BLAS for pointer array") {
            NVAPI_D3D12_RAYTRACING_GEOMETRY_DESC_EX* geometryDescExArray[] = {&geometryDescEx};
            desc.inputs.descsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS;
            desc.inputs.ppGeometryDescs = geometryDescExArray;

            REQUIRE(NvAPI_D3D12_BuildRaytracingAccelerationStructureEx(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NOT_SUPPORTED);
        }
    }

    SECTION("D3D12 OMM methods without the OMM extension return not-supported") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(false);

        FORBID_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, _));
        FORBID_CALL(device, SetCreatePipelineStateFlagsNVAPI(_));
        FORBID_CALL(commandList, BuildRaytracingAccelerationStructure(_, _, _));
        FORBID_CALL(commandList, VerifyOpacityMicromapArrayNVAPI(_));
        FORBID_CALL(commandList, EmitRaytracingAccelerationStructurePostbuildInfo(_, _, _));

        {
            NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_INPUTS inputs{};
            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO info{};
            NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1;
            params.pDesc = &inputs;
            params.pInfo = &info;
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
        }
        {
            NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
            params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1;
            params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT;
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
        }
        {
            NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC ommArrayDesc{};
            NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            params.pDesc = &ommArrayDesc;
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NOT_SUPPORTED);
        }
        {
            NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NOT_SUPPORTED);
        }
        {
            NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_DESC postbuildDesc{};
            postbuildDesc.infoType = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE;
            NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
            params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1;
            params.pDesc = &postbuildDesc;
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_NOT_SUPPORTED);
        }

        REQUIRE(deviceRefCount == 0);
        REQUIRE(commandListRefCount == 0);
    }

    SECTION("GetRaytracingOpacityMicromapArrayPrebuildInfo returns OK") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_INPUTS inputs{};
        NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO info{};
        NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
        params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1;
        params.pDesc = &inputs;
        params.pInfo = &info;

        REQUIRE_CALL(device, GetRaytracingAccelerationStructurePrebuildInfo(_, _))
            .LR_SIDE_EFFECT({
                _2->ResultDataMaxSizeInBytes = 123;
                _2->ScratchDataSizeInBytes = 456;
            })
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
        REQUIRE(info.resultDataMaxSizeInBytes == 123);
        REQUIRE(info.scratchDataSizeInBytes == 456);
        REQUIRE(deviceRefCount == 0);
        REQUIRE(commandListRefCount == 0);
    }

    SECTION("SetCreatePipelineStateOptions succeeds") {
        NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
        params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1;

        SECTION("SetCreatePipelineStateOptions with OMM flag succeeds") {
            ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
                .RETURN(true);

            params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT;

            SECTION("SetCreatePipelineStateOptions returns OK when the override is accepted") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT))
                    .RETURN(true)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(deviceRefCount == 0);
            }

            SECTION("SetCreatePipelineStateOptions returns not-supported when the override is rejected") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_OMM_SUPPORT))
                    .RETURN(false)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
                REQUIRE(deviceRefCount == 0);
            }
        }

        SECTION("SetCreatePipelineStateOptions with Spheres flag succeeds") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_SPHERE_OBJECT_POSITION_AND_RADIUS)))
                .RETURN(true);

            params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT;

            SECTION("SetCreatePipelineStateOptions returns OK when the override is accepted") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT))
                    .RETURN(true)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(deviceRefCount == 0);
            }

            SECTION("SetCreatePipelineStateOptions returns not-supported when the override is rejected") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_SPHERE_SUPPORT))
                    .RETURN(false)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
                REQUIRE(deviceRefCount == 0);
            }
        }

        SECTION("SetCreatePipelineStateOptions with LSS flag succeeds") {
            ALLOW_CALL(device, IsNvShaderExtnOpCodeSupported(static_cast<UINT32>(NV_EXTN_OP_RT_LSS_OBJECT_POSITIONS_AND_RADII)))
                .RETURN(true);

            params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT;

            SECTION("SetCreatePipelineStateOptions returns OK when the override is accepted") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT))
                    .RETURN(true)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
                REQUIRE(deviceRefCount == 0);
            }

            SECTION("SetCreatePipelineStateOptions returns not-supported when the override is rejected") {
                REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_ENABLE_LSS_SUPPORT))
                    .RETURN(false)
                    .TIMES(1);

                REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_NOT_SUPPORTED);
                REQUIRE(deviceRefCount == 0);
            }
        }
    }

    SECTION("CheckDriverMatchingIdentifierEx returns OK") {
        D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER identifier{};
        NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS params{};
        params.version = NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER1;
        params.pIdentifierToCheck = &identifier;

        REQUIRE_CALL(device, CheckDriverMatchingIdentifier(D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE, &identifier))
            .RETURN(D3D12_DRIVER_MATCHING_IDENTIFIER_UNRECOGNIZED);

        SECTION("CheckDriverMatchingIdentifierEx forwards an OMM Array as BLAS") {
            params.serializedDataType = NVAPI_D3D12_SERIALIZED_DATA_RAYTRACING_OPACITY_MICROMAP_ARRAY_EX;

            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE(params.checkStatus == D3D12_DRIVER_MATCHING_IDENTIFIER_UNRECOGNIZED);
            REQUIRE(deviceRefCount == 0);
        }

        SECTION("CheckDriverMatchingIdentifierEx forwards an acceleration structure") {
            params.serializedDataType = NVAPI_D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE_EX;

            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
            REQUIRE(params.checkStatus == D3D12_DRIVER_MATCHING_IDENTIFIER_UNRECOGNIZED);
            REQUIRE(deviceRefCount == 0);
        }
    }

    SECTION("BuildRaytracingOpacityMicromapArray returns OK") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_DESC ommArrayDesc{};
        NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
        params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
        params.pDesc = &ommArrayDesc;

        REQUIRE_CALL(commandList, BuildRaytracingAccelerationStructure(_, 0U, _))
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
        REQUIRE(deviceRefCount == 0);
        REQUIRE(commandListRefCount == 0);
    }

    SECTION("RelocateRaytracingOpacityMicromapArray succeeds") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
        params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
        params.opacityMicromapArray = D3D12_GPU_VIRTUAL_ADDRESS{};

        SECTION("RelocateRaytracingOpacityMicromapArray returns OK when verification succeeds") {
            REQUIRE_CALL(commandList, VerifyOpacityMicromapArrayNVAPI(params.opacityMicromapArray))
                .RETURN(true)
                .TIMES(1);

            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
            REQUIRE(deviceRefCount == 0);
            REQUIRE(commandListRefCount == 0);
        }

        SECTION("RelocateRaytracingOpacityMicromapArray returns error when verification fails") {
            REQUIRE_CALL(commandList, VerifyOpacityMicromapArrayNVAPI(params.opacityMicromapArray))
                .RETURN(false)
                .TIMES(1);

            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_ERROR);
            REQUIRE(deviceRefCount == 0);
            REQUIRE(commandListRefCount == 0);
        }
    }

    SECTION("EmitRaytracingOpacityMicromapArrayPostbuildInfo returns OK") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_DESC postbuildDesc{};
        postbuildDesc.infoType = NVAPI_D3D12_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_CURRENT_SIZE;
        NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
        params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1;
        params.pDesc = &postbuildDesc;

        REQUIRE_CALL(commandList, EmitRaytracingAccelerationStructurePostbuildInfo(_, 0U, _))
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_OK);
        REQUIRE(deviceRefCount == 0);
        REQUIRE(commandListRefCount == 0);
    }

    SECTION("OMM entry points with unknown struct version return incompatible-struct-version") {
        {
            NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
            params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS params{};
            params.version = NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
            params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1 + 1;
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) == NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("OMM entry points with current struct version do not return incompatible-struct-version") {
        {
            NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
            params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER;
            ALLOW_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_NONE))
                .RETURN(false);
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS params{};
            params.version = NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
        {
            NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
            params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER;
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), &params) != NVAPI_INCOMPATIBLE_STRUCT_VERSION);
        }
    }

    SECTION("OMM entry points with null arguments return invalid-argument") {
        {
            NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS params{};
            params.version = NVAPI_GET_RAYTRACING_OPACITY_MICROMAP_ARRAY_PREBUILD_INFO_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_GetRaytracingOpacityMicromapArrayPrebuildInfo(static_cast<ID3D12Device5*>(&device), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
        {
            NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
            params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
        {
            NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS params{};
            params.version = NVAPI_CHECK_DRIVER_MATCHING_IDENTIFIER_EX_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_CheckDriverMatchingIdentifierEx(static_cast<ID3D12Device5*>(&device), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
        {
            NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_BUILD_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_BuildRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
        {
            NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS params{};
            params.version = NVAPI_RELOCATE_RAYTRACING_OPACITY_MICROMAP_ARRAY_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_RelocateRaytracingOpacityMicromapArray(static_cast<ID3D12GraphicsCommandList4*>(&commandList), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
        {
            NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS params{};
            params.version = NVAPI_EMIT_RAYTRACING_OPACITY_MICROMAP_ARRAY_POSTBUILD_INFO_PARAMS_VER1;
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(nullptr, &params) == NVAPI_INVALID_ARGUMENT);
            REQUIRE(NvAPI_D3D12_EmitRaytracingOpacityMicromapArrayPostbuildInfo(static_cast<ID3D12GraphicsCommandList4*>(&commandList), nullptr) == NVAPI_INVALID_ARGUMENT);
        }
    }

    SECTION("SetCreatePipelineStateOptions without the OMM support flag returns OK") {
        ALLOW_CALL(device, GetExtensionSupport(D3D12_VK_OPACITY_MICROMAP))
            .RETURN(true);

        NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS params{};
        params.version = NVAPI_D3D12_SET_CREATE_PIPELINE_STATE_OPTIONS_PARAMS_VER1;
        params.flags = NVAPI_D3D12_PIPELINE_CREATION_STATE_FLAGS_NONE;

        REQUIRE_CALL(device, SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAGS_NONE))
            .RETURN(true)
            .TIMES(1);

        REQUIRE(NvAPI_D3D12_SetCreatePipelineStateOptions(static_cast<ID3D12Device5*>(&device), &params) == NVAPI_OK);
        REQUIRE(deviceRefCount == 0);
    }
}
