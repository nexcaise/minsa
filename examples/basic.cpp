#include "minsa/api/Minsa.h"

#include <iostream>

#if defined(__GNUC__) || defined(__clang__)
#define EXAMPLE_NOINLINE __attribute__((noinline))
#else
#define EXAMPLE_NOINLINE
#endif

using Target                                   = int (*)(int);
static minsa::memory::Address originalFunction = 0;

extern "C" EXAMPLE_NOINLINE int exampleTarget(int value) {
    int volatile result = value * 2 + 7;
    return result;
}

extern "C" EXAMPLE_NOINLINE int exampleDetour(int value) {
    return reinterpret_cast<Target>(originalFunction)(value) + 100;
}

int main() {
    std::cout << "Before: " << exampleTarget(7) << '\n';

    auto const target = reinterpret_cast<minsa::memory::Address>(&exampleTarget);
    auto const detour = reinterpret_cast<minsa::memory::Address>(&exampleDetour);

    if (minsa::memory::hook(target, detour, &originalFunction) != 0 || !originalFunction) {
        std::cerr << "Inline hook failed (unsupported prologue or install error)\n";
        return 1;
    }

    std::cout << "Hooked: " << exampleTarget(7) << '\n';
    std::cout << "Original trampoline: " << reinterpret_cast<Target>(originalFunction)(7) << '\n';

    if (!minsa::memory::unhook(target, detour)) {
        std::cerr << "Unhook failed\n";
        return 1;
    }

    std::cout << "Restored: " << exampleTarget(7) << '\n';
    return 0;
}
