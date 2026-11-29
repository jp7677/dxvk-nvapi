#include "util_log.h"
#include "util_env.h"
#include "util_string.h"

using PFN_wineDbgOutput = int(__cdecl*)(const char*);

namespace dxvk::log {
    static constexpr auto traceName = "trace";
    static constexpr auto infoName = "info";
    static constexpr auto logLevelEnvName = "DXVK_NVAPI_LOG_LEVEL";
    static constexpr auto logPathEnvName = "DXVK_NVAPI_LOG_PATH";
    static constexpr auto logFileName = DXVK_NVAPI_TARGET_NAME ".log";

    static const auto logLevelEnv = env::getEnvVariable(logLevelEnvName);
    static const auto logLevel = logLevelEnv == traceName ? TRACE : (logLevelEnv == infoName ? INFO : NONE);
    static const auto loggingEnabled = logLevel != NONE;
    static const auto traceEnabled = logLevel == TRACE;

    static PFN_wineDbgOutput wineDbgOutput = nullptr;
    static std::mutex fileStreamMutex;

    // Wine's ntdll rejects writes of size greater than this
    constexpr size_t wineBufferSize = 1020;

    static void printWine(Message message) {
        using namespace std::string_view_literals;

        char buffer[wineBufferSize];
        auto result = std::format_to_n(buffer, sizeof(buffer), "{}\n\0"sv, message);
        if (result.size > std::ssize(buffer)) {
            buffer[sizeof(buffer) - 2] = '\n';
            buffer[sizeof(buffer) - 1] = '\0';
        }
        wineDbgOutput(buffer);
    }

    static void print(Message message, std::ofstream* file = nullptr) {
        if (wineDbgOutput) {
            printWine(message);
            if (!file)
                return;
        }

        auto line = std::format("{}\n", message);
        if (!wineDbgOutput)
            std::cerr << line;

        if (file) {
            std::scoped_lock lock(fileStreamMutex);
            *file << line << std::flush;
        }
    }

    static std::ofstream initialize() {
#if defined(_WIN32)
        if (auto ntdllModule = ::GetModuleHandleA("ntdll.dll"))
            wineDbgOutput = reinterpret_cast<PFN_wineDbgOutput>(reinterpret_cast<void*>(GetProcAddress(ntdllModule, "__wine_dbg_output")));
#endif

        if (traceEnabled)
            print({"{} is set to 'trace', writing all log statements, this has severe impact on performance", std::make_format_args(logLevelEnvName)});

        auto logPath = env::getEnvVariable(logPathEnvName);
        if (logPath.empty())
            return {};

        if (logPath.back() != '/')
            logPath += '/';

        auto fullPath = logPath + logFileName;
        std::ofstream filestream(fullPath, std::ios::app);
        filestream << "---------- " << env::getCurrentDateTime() << " ----------" << std::endl;
        print({"{} is set to '{}', appending log statements to {}", std::make_format_args(logPathEnvName, logPath, fullPath)});
        return filestream;
    }

    bool enabled() {
        return loggingEnabled;
    }

    bool tracing() {
        return traceEnabled;
    }

    void write(Level level, Message message) {
        if (!loggingEnabled || (level == TRACE && !traceEnabled))
            return;

        static std::ofstream filestream = initialize();
        static auto* const file = filestream.is_open() ? &filestream : nullptr;

        LARGE_INTEGER ticks, tickPerSecond;
        QueryPerformanceCounter(&ticks);
        QueryPerformanceFrequency(&tickPerSecond);
        auto seconds = ticks.QuadPart / tickPerSecond.QuadPart;
        auto milliseconds = ((ticks.QuadPart % tickPerSecond.QuadPart) * 1000) / tickPerSecond.QuadPart;

        auto pid = ::GetCurrentProcessId();
        auto tid = ::GetCurrentThreadId();
        auto levelName = level == INFO ? infoName : traceName;
        print({"{}.{:03}:{:04x}:{:04x}:{}:" DXVK_NVAPI_TARGET_NAME ":{}", std::make_format_args(seconds, milliseconds, pid, tid, levelName, message)}, file);
    }
}
