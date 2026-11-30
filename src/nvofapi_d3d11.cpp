#include "nvofapi_private.h"
#include "util/util_log.h"
#include "util/util_statuscode.h"

using namespace dxvk;

NVOFAPI_FUNCTION NvOFAPICreateInstanceD3D11(uint32_t apiVer, NV_OF_D3D11_API_FUNCTION_LIST* functionList) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", apiVer, log::fmt::Pointer{functionList});

    return OFNotAvailable(n);
}
