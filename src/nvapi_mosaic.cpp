#include "nvapi_private.h"
#include "util/util_statuscode.h"

using namespace dxvk;

NVAPI_FUNCTION NvAPI_Mosaic_GetDisplayViewportsByResolution(NvU32 displayId, NvU32 srcWidth, NvU32 srcHeight, NV_RECT viewports[NV_MOSAIC_MAX_DISPLAYS], NvU8* bezelCorrected) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}, {}", displayId, srcWidth, srcHeight, log::fmt::Pointer{viewports}, log::fmt::Pointer{bezelCorrected});

    return MosaicNotActive(n);
}
