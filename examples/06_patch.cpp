#include "minsa/api/Minsa.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#if defined(__GNUC__) || defined(__clang__)
#define EXAMPLE_NOINLINE __attribute__((noinline))
#else
#define EXAMPLE_NOINLINE
#endif

extern "C" EXAMPLE_NOINLINE int patchTarget(int value) {
    int volatile result = value + 11;
    return result;
}

int main() {
    int        setting            = 10;
    int        originalSetting    = 0;
    int const  replacementSetting = 42;
    auto const settingAddress     = reinterpret_cast<minsa::memory::Address>(&setting);

    if (!minsa::memory::writeValue(settingAddress, replacementSetting, &originalSetting)) {
        std::cerr << "Data patch failed\n";
        return 1;
    }
    std::cout << "Patched data: " << setting << '\n';

    // Writes are tracked, so unpatch() restores the bytes without a manual backup.
    if (!minsa::memory::revertPatch(settingAddress) || setting != originalSetting) {
        std::cerr << "Data restore failed\n";
        return 1;
    }
    std::cout << "Restored data: " << setting << '\n';

    // Demonstrate code NOP patching only while no other thread executes the target.
    auto const code = reinterpret_cast<minsa::memory::Address>(&patchTarget);
    if (!minsa::memory::nop(code, 4)) {
        std::cerr << "NOP patch failed (alignment or memory protection)\n";
        return 1;
    }

    if (!minsa::memory::revertPatch(code)) {
        std::cerr << "Code restore failed; do not execute the patched function\n";
        return 1;
    }

    std::cout << "Code bytes restored; patchTarget(5) = " << patchTarget(5) << '\n';
    return patchTarget(5) == 16 ? 0 : 1;
}
