#include <obs-module.h>
#include <cstring>
#include <cstdio>

int main(int argc, char **argv)
{
    if (argc != 3 || (obs_get_version() >> 24) != 33)
        return 1;
    if (!obs_startup("en-US", "smoke-config", nullptr))
        return 2;
    obs_module_t *module = nullptr;
    int result = 3;
    if (obs_open_module(&module, argv[1], argv[2]) == MODULE_SUCCESS && obs_init_module(module)) {
        const char *id = nullptr;
        for (size_t i = 0; obs_enum_filter_types(i, &id); ++i) {
            if (std::strcmp(id, "promatte_filter") == 0)
                result = 0;
        }
    }
    obs_shutdown();
    std::printf("OBS 33 module registration: %s\n", result == 0 ? "PASS" : "FAIL");
    return result;
}
