#pragma once

#include "nvapi_adapter_registry.h"
#include "../nvapi_private.h"
#include "../interfaces/vkd3d-proton_interfaces.h"

namespace dxvk {
    class NvapiD3d12Device final {

      public:
        static void Reset();
        [[nodiscard]] static bool Cubin64bitSupportAvailable(NvapiResourceFactory* factory, NvapiAdapterRegistry* registry);
        [[nodiscard]] static std::optional<NvapiD3d12Device> GetOrCreate(ID3D12Device* device);
        [[nodiscard]] static uint32_t FindCubinSmem(NVDX_ObjectHandle);

        explicit NvapiD3d12Device(ID3D12DeviceExt* vkd3dDevice);

        // Prevent default construction semantics.
        NvapiD3d12Device() = delete;

        struct NvShaderExtnSlotSpace {
            LONGLONG timestamp;
            UINT32 uavSlot;
            UINT32 uavSpace;
        };

        [[nodiscard]] HRESULT CreateCubinComputeShaderWithName(const void* cubinData, NvU32 cubinSize, NvU32 blockX, NvU32 blockY, NvU32 blockZ, const char* shaderName, NVDX_ObjectHandle* pShader);
        [[nodiscard]] HRESULT CreateCubinComputeShaderEx(const void* cubinData, NvU32 cubinSize, NvU32 blockX, NvU32 blockY, NvU32 blockZ, NvU32 smemSize, const char* shaderName, NVDX_ObjectHandle* pShader);
        [[nodiscard]] HRESULT DestroyCubinComputeShader(NVDX_ObjectHandle shader);

        [[nodiscard]] HRESULT GetCudaTextureObject(D3D12_CPU_DESCRIPTOR_HANDLE srvHandle, D3D12_CPU_DESCRIPTOR_HANDLE samplerHandle, NvU32* cudaTextureHandle) const;
        [[nodiscard]] HRESULT GetCudaSurfaceObject(D3D12_CPU_DESCRIPTOR_HANDLE uavHandle, NvU32* cudaSurfaceHandle) const;
        [[nodiscard]] HRESULT CaptureUAVInfo(NVAPI_UAV_INFO* uavInfo) const;
        [[nodiscard]] bool IsFatbinPTXSupported() const;

        [[nodiscard]] HRESULT CreateCubinComputeShaderExV2(D3D12_CREATE_CUBIN_SHADER_PARAMS* params);
        [[nodiscard]] HRESULT GetCudaMergedTextureSamplerObject(D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS* params) const;
        [[nodiscard]] HRESULT GetCudaIndependentDescriptorObject(D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS* params) const;

        [[nodiscard]] bool IsNvShaderExtnOpCodeSupported(UINT32 opCode) const;
        [[nodiscard]] HRESULT SetNvShaderExtnSlotSpace(UINT32 uavSlot, UINT32 uavSpace, bool localThread);
        [[nodiscard]] NvShaderExtnSlotSpace GetThreadLocalNvShaderExtnSlotSpace() const;

        [[nodiscard]] static bool IsOpacityMicromapSupported(ID3D12Device* device);
        [[nodiscard]] bool IsOpacityMicromapSupported() const;
        [[nodiscard]] bool IsSpheresSupported() const;
        [[nodiscard]] bool IsLinearSweptSpheresSupported() const;
        [[nodiscard]] bool SetCreatePipelineStateFlagsNVAPI(D3D12_VK_EXT_PIPELINE_CREATION_STATE_FLAG pipeline_state_flags);

        [[nodiscard]] bool IsClusterAccelerationStructureSupported() const;
        [[nodiscard]] bool IsPartitionedAccelerationStructureSupported() const;
        [[nodiscard]] NvAPI_Status GetRaytracingMultiIndirectClusterOperationRequirementsInfo(const NVAPI_GET_RAYTRACING_MULTI_INDIRECT_CLUSTER_OPERATION_REQUIREMENTS_INFO_PARAMS* params) const;
        [[nodiscard]] NvAPI_Status GetRaytracingPartitionedTlasIndirectPrebuildInfo(const NVAPI_GET_BUILD_RAYTRACING_PARTITIONED_TLAS_INDIRECT_PREBUILD_INFO_PARAMS* params) const;

      private:
        static std::atomic<LONGLONG> m_resetTimestamp;
        static std::mutex m_mutex;

        static std::unordered_map<NVDX_ObjectHandle, NvU32> m_cubinSmemMap;
        static std::mutex m_cubinSmemMutex;

        static std::optional<bool> m_cubin64bitSupportAvailable;

        LONGLONG m_creationTimestamp{};
        ID3D12DeviceExt6* m_vkd3dDevice{};
        bool m_supportsCubin64bit = false;
        bool m_supportsNvShaderExtn = false;
        bool m_supportsNvxBinaryImport = false;
        bool m_supportsNvxImageViewHandle = false;
        bool m_supportsGlobalPipelineStateFlags = false;
        bool m_supportsOpacityMicromap = false;
        bool m_supportsSpheres = false;
        bool m_supportsLinearSweptSpheres = false;
        bool m_supportsClusterAccelerationStructure = false;
        bool m_supportsPartitionedAccelerationStructure = false;
    };
}
