#include "m5_virtual_vfs.hpp"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <sys/stat.h>

extern "C" {
const uint8_t* get_rom_ptr(void);
size_t get_rom_size(void);
}

namespace {

FILE* xip_fopen_hook(const char* path, const char* mode) {
    (void)path;
    if (mode && (std::strchr(mode, 'w') || std::strchr(mode, 'a') || std::strchr(mode, '+'))) {
        errno = EROFS;
        return nullptr;
    }
    const uint8_t* ptr = get_rom_ptr();
    const size_t sz = get_rom_size();
    if (!ptr || sz == 0) {
        errno = ENOENT;
        return nullptr;
    }
    return fmemopen(const_cast<uint8_t*>(ptr), sz, "rb");
}

int xip_stat_hook(const char* path, struct stat* st) {
    (void)path;
    const uint8_t* ptr = get_rom_ptr();
    const size_t sz = get_rom_size();
    if (!ptr || sz == 0 || !st) {
        errno = ENOENT;
        return -1;
    }
    std::memset(st, 0, sizeof(*st));
    st->st_mode = S_IFREG | 0444;
    st->st_size = static_cast<off_t>(sz);
    return 0;
}

__attribute__((constructor))
void register_xip_vfs_hooks() {
    m5_harness::vfs::register_fopen_hook("/xip/", xip_fopen_hook);
    m5_harness::vfs::register_stat_hook("/xip/", xip_stat_hook);
}

}  // namespace
