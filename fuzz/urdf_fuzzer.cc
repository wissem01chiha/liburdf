#include <cstdint>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <process.h>
#include <loguru/loguru.hpp>
#include "urdf.h"
#ifdef _WIN32
#include <windows.h>
#include <cstdlib>
#include <crtdbg.h>
#endif

#ifdef _WIN32
static LONG CALLBACK BreakToAbort(EXCEPTION_POINTERS* ep) {
  if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
    std::abort();   // SIGABRT -> libFuzzer saves the input
  }
  return EXCEPTION_CONTINUE_SEARCH;
}
#endif 

namespace fs = std::filesystem;

constexpr size_t MAX_INPUT_SIZE = 1024 * 1024;

static const fs::path file_path = fs::temp_directory_path() / ("urdf_fuzz_" + std::to_string(_getpid()) + ".urdf");

static void cleanup_file() noexcept {
    std::error_code ec;
    fs::remove(file_path, ec);
}

struct FileCleanup {
    ~FileCleanup() {
        cleanup_file();
    }
};

extern "C" int LLVMFuzzerTestOneInput(
    const uint8_t* data,
    size_t size
) {
    if (size > MAX_INPUT_SIZE) {
        return 0;
    }
    #ifdef _WIN32
        AddVectoredExceptionHandler(1, BreakToAbort);
        _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);  // no WER popup
    #endif 
    loguru::g_stderr_verbosity = loguru::Verbosity_OFF;  // no stderr output at all
    loguru::g_colorlogtostderr = false;
    loguru::g_internal_verbosity = loguru::Verbosity_OFF;
    loguru::set_fatal_handler(nullptr);

    //FileCleanup cleanup;
{
        std::ofstream file(
            file_path,
            std::ios::binary | std::ios::trunc
        );

        if (!file) {
            return 0;
        }

        file.write(
            reinterpret_cast<const char*>(data),
            static_cast<std::streamsize>(size)
        );

        file.close();

        if (!file) {
            return 0;
        }
    }

    URDFParser parser;
    int ec = parser.parse(file_path.string().c_str());

    (void)ec;

    return 0;
}