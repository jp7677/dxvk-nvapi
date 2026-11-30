#include "nvapi_private.h"
#include "NvApiDriverSettings.c"
#include "util/util_drs.h"
#include "util/util_env.h"
#include "util/util_statuscode.h"
#include "util/util_string.h"

static auto drs = 1U;
static auto nvapiDrsSession = reinterpret_cast<NvDRSSessionHandle>(&drs);
static auto nvapiDrsProfile = reinterpret_cast<NvDRSProfileHandle>(&drs);

using namespace dxvk;

NVAPI_FUNCTION NvAPI_DRS_CreateSession(NvDRSSessionHandle* phSession) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Pointer{phSession});

    if (!phSession)
        return InvalidArgument(n);

    *phSession = nvapiDrsSession;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_LoadSettings(NvDRSSessionHandle hSession) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Handle{hSession});

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_SaveSettings(NvDRSSessionHandle hSession) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Handle{hSession});

    return NotSupported(n);
}

NVAPI_FUNCTION NvAPI_DRS_SetSetting(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NVDRS_SETTING* pSetting) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Handle{hProfile}, log::fmt::Pointer{pSetting});

    return NotSupported(n);
}

NVAPI_FUNCTION NvAPI_DRS_FindProfileByName(NvDRSSessionHandle hSession, NvAPI_UnicodeString profileName, NvDRSProfileHandle* phProfile) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Pointer{profileName}, log::fmt::Pointer{phProfile});

    if (!phProfile)
        return InvalidArgument(n);

    *phProfile = nvapiDrsProfile;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_FindApplicationByName(NvDRSSessionHandle hSession, NvAPI_UnicodeString appName, NvDRSProfileHandle* phProfile, NVDRS_APPLICATION* pApplication) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Pointer{appName}, log::fmt::Pointer{phProfile}, log::fmt::Pointer{pApplication});

    if (!phProfile || !pApplication)
        return InvalidArgument(n);

    switch (pApplication->version) {
        case NVDRS_APPLICATION_VER_V4:
            std::memset(pApplication->commandLine, 0, sizeof(pApplication->commandLine));
            [[fallthrough]];
        case NVDRS_APPLICATION_VER_V3:
            pApplication->isCommandLine = 0;
            pApplication->isMetro = 0;
            [[fallthrough]];
        case NVDRS_APPLICATION_VER_V2:
            std::memset(pApplication->fileInFolder, 0, sizeof(pApplication->fileInFolder));
            [[fallthrough]];
        case NVDRS_APPLICATION_VER_V1:
            std::memset(pApplication->launcher, 0, sizeof(pApplication->launcher));
            std::memset(pApplication->userFriendlyName, 0, sizeof(pApplication->userFriendlyName));
            std::memset(pApplication->appName, 0, sizeof(pApplication->appName));
            str::copynvus(pApplication->userFriendlyName, appName);
            str::copynvus(pApplication->appName, appName);
            pApplication->isPredefined = 0;
            break;
        default:
            return IncompatibleStructVersion(n, pApplication->version);
    }

    *phProfile = nvapiDrsProfile;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_GetBaseProfile(NvDRSSessionHandle hSession, NvDRSProfileHandle* phProfile) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hSession}, log::fmt::Pointer{phProfile});

    if (!phProfile)
        return InvalidArgument(n);

    *phProfile = nvapiDrsProfile;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_GetCurrentGlobalProfile(NvDRSSessionHandle hSession, NvDRSProfileHandle* phProfile) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}", log::fmt::Handle{hSession}, log::fmt::Pointer{phProfile});

    if (!phProfile)
        return InvalidArgument(n);

    *phProfile = nvapiDrsProfile;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_CreateProfile(NvDRSSessionHandle hSession, NVDRS_PROFILE* pProfileInfo, NvDRSProfileHandle* phProfile) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Pointer{pProfileInfo}, log::fmt::Pointer{phProfile});

    return NotSupported(n);
}

NVAPI_FUNCTION NvAPI_DRS_DeleteProfile(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Handle{hSession});

    return NotSupported(n);
}

inline static _SettingDWORDNameString* GetDwordSetting(NvU32 settingId) {
    auto it = std::find_if(
        std::begin(mapSettingDWORD),
        std::end(mapSettingDWORD),
        [&settingId](const auto& item) { return item.settingId == settingId; });

    return it != std::end(mapSettingDWORD) ? it : nullptr;
}

inline static std::string GetSettingName(NvU32 settingId) {
    auto itD = GetDwordSetting(settingId);
    if (itD)
        return str::fromws(itD->settingNameString);

    auto itW = std::find_if(
        std::begin(mapSettingWSTRING),
        std::end(mapSettingWSTRING),
        [&settingId](const auto& item) { return item.settingId == settingId; });
    if (itW != std::end(mapSettingWSTRING))
        return str::fromws(itW->settingNameString);

    return {"Unknown"};
}

NVAPI_FUNCTION NvAPI_DRS_GetSetting(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NvU32 settingId, NVDRS_SETTING* pSetting) {
    static constexpr auto n = FUNC;
    static const auto nvapiDrsSettingsEnvName = "DXVK_NVAPI_DRS_SETTINGS";
    static const auto nvapiDrsSettingsEnvPrefix = "DXVK_NVAPI_DRS_";
    static const auto nvapiDrsSettingsString = dxvk::env::getEnvVariable(nvapiDrsSettingsEnvName);
    static const auto nvapiDrsDwords = dxvk::drs::enrichwithenv(dxvk::drs::parsedrsdwordsettings(nvapiDrsSettingsString), nvapiDrsSettingsEnvPrefix);

    if (log::tracing())
        log::trace(n, "{}, {}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Handle{hProfile}, settingId, log::fmt::Pointer{pSetting});

    static std::once_flag once;
    std::call_once(once, []() {
        if (!log::enabled() || nvapiDrsDwords.empty())
            return;

        log::info("Applying the following DRS settings when requested by the application ({} total):", nvapiDrsDwords.size());
        for (auto& [key, value] : nvapiDrsDwords)
            log::info("    0x{:x}/{} = 0x{:x}", key, GetSettingName(key), value);
    });

    if (!pSetting)
        return InvalidArgument(n);

    if (pSetting->version != NVDRS_SETTING_VER1)
        return IncompatibleStructVersion(n, pSetting->version);

    if (auto it = nvapiDrsDwords.find(settingId); it != nvapiDrsDwords.end()) {
        auto value = it->second;
        pSetting->settingId = settingId;
        pSetting->settingType = NVDRS_DWORD_TYPE;
        pSetting->settingLocation = NVDRS_CURRENT_PROFILE_LOCATION;
        pSetting->isCurrentPredefined = 0;
        pSetting->isPredefinedValid = 1;
        pSetting->u32CurrentValue = value;

        auto itD = GetDwordSetting(settingId);
        if (itD) {
            std::memcpy(pSetting->settingName, itD->settingNameString, sizeof(pSetting->settingName));
            pSetting->u32PredefinedValue = itD->defaultValue;
        } else {
            std::memset(pSetting->settingName, 0, sizeof(pSetting->settingName));
            pSetting->u32PredefinedValue = 0;
        }

        if (!log::enabled())
            return Ok();

        auto name = itD ? str::fromws(itD->settingNameString) : "Unknown";
        return Ok(n, "0x{:x}/{} = 0x{:x}", settingId, name, value);
    }

    if (!log::enabled())
        return NVAPI_SETTING_NOT_FOUND;

    return SettingNotFound(n, "0x{:x}/{}", settingId, GetSettingName(settingId));
}

NVAPI_FUNCTION NvAPI_DRS_GetProfileInfo(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NVDRS_PROFILE* pProfileInfo) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Handle{hProfile}, log::fmt::Pointer{pProfileInfo});

    if (!pProfileInfo)
        return InvalidArgument(n);

    if (pProfileInfo->version != NVDRS_PROFILE_VER1)
        return IncompatibleStructVersion(n, pProfileInfo->version);

    std::memset(pProfileInfo->profileName, 0, sizeof(pProfileInfo->profileName));
    pProfileInfo->gpuSupport = {};
    pProfileInfo->isPredefined = 0;
    pProfileInfo->numOfApps = 0;
    pProfileInfo->numOfSettings = 0;

    return Ok(n);
}

NVAPI_FUNCTION NvAPI_DRS_CreateApplication(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NVDRS_APPLICATION* pApplication) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}, {}, {}", log::fmt::Handle{hSession}, log::fmt::Handle{hProfile}, log::fmt::Pointer{pApplication});

    return NotSupported(n);
}

NVAPI_FUNCTION NvAPI_DRS_DestroySession(NvDRSSessionHandle hSession) {
    static constexpr auto n = FUNC;

    if (log::tracing())
        log::trace(n, "{}", log::fmt::Handle{hSession});

    return Ok(n);
}
