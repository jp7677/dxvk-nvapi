#include "nvofapi_private.h"
#include "util/util_log.h"
#include "util/util_statuscode.h"

using namespace dxvk;

NVOFAPI_FUNCTION NvOFAPICreateInstanceCuda(uint32_t apiVer, void* functionList) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", apiVer, log::fmt::Pointer{functionList});

    return OFNotAvailable(n);
}
