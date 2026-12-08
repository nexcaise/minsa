#include "minsa/api/Minsa.h"

#include <iostream>

int main() {
#if defined(__ANDROID__)
    constexpr char const* libcName = "libc.so";
#else
    constexpr char const* libcName = "libc.so.6";
#endif

    auto const base = minsa::memory::moduleBase(libcName);
    if (!base) {
        std::cerr << "Could not find " << libcName << '\n';
        return 1;
    }

    std::cout << "Path: " << minsa::memory::modulePath(libcName) << '\n';
    std::cout << "Base: 0x" << std::hex << base << std::dec << '\n';

    auto const putsAddress = minsa::memory::resolveSymbol(libcName, "puts");
    std::cout << "puts: 0x" << std::hex << putsAddress << std::dec << '\n';

    return putsAddress ? 0 : 1;
}
