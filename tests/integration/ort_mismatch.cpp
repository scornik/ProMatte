#include "backends/onnxruntime_backend.h"
#include <cstdlib>
#include <cstdio>
#include <stdexcept>

// Executable-local symbol replaces the runtime entry point. No real ORT API
// function may be called in either failure mode, including before main().
static const OrtApi *ORT_API_CALL unsupported(uint32_t) noexcept { return nullptr; }
static const char *ORT_API_CALL version() noexcept { return "test-incompatible-runtime"; }
extern "C" const OrtApiBase *ORT_API_CALL OrtGetApiBase() noexcept
{
    static const OrtApiBase base{unsupported, version};
    return std::getenv("PROMATTE_TEST_NULL_API_BASE") ? nullptr : &base;
}

int main()
{
    if (!promatte::OnnxRuntimeBackend::availableProviders().empty())
        return 1;
    try {
        promatte::OnnxRuntimeBackend::env();
        return 2;
    } catch (const std::runtime_error &) {}
    try {
        promatte::OnnxRuntimeBackend backend(promatte::BackendKind::CPU);
        return 3;
    } catch (const std::runtime_error &) {}
    std::puts("Incompatible runtime rejected without a crash");
    return 0;
}
