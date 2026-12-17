/* Open the exact DSO and validate its descriptor without opening any device. */
#include <assert.h>
#include <dlfcn.h>
#include <string.h>
#include "rptadv_hwmon_adapter.h"

int main(int argc, char **argv)
{
    assert(argc == 2);
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    assert(library);
    const rptadv_hwmon_descriptor_v1 *(*descriptor)(void) =
        (const rptadv_hwmon_descriptor_v1 *(*)(void))dlsym(
            library, "rptadv_hwmon_adapter_descriptor_v1");
    assert(descriptor);
    const rptadv_hwmon_descriptor_v1 *api = descriptor();
    assert(api && api->struct_size == sizeof(*api) && api->abi_version == 1);
    static const uint8_t capability[16] = "rptadv.hwmon";
    assert(memcmp(api->capability, capability, sizeof(capability)) == 0);
    assert(api->open && api->read && api->write && api->destroy && api->capabilities && api->set_safe);
    void *context = NULL;
    assert(api->open(NULL, &context) == -1 && !context);
    assert(api->read(NULL, NULL) == -1);
    assert(api->write(NULL, NULL) == -1);
    assert(api->capabilities(NULL, NULL) == -1);
    assert(api->set_safe(NULL, 0.0) == -1);
    api->destroy(NULL);
    assert(dlclose(library) == 0);
}
