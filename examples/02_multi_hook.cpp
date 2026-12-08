#include "minsa/api/Minsa.h"

#include <iostream>

#if defined(__GNUC__) || defined(__clang__)
#define EXAMPLE_NOINLINE __attribute__((noinline))
#else
#define EXAMPLE_NOINLINE
#endif

using Target                            = int (*)(int);
static minsa::memory::Address originalA = 0;
static minsa::memory::Address originalB = 0;

extern "C" EXAMPLE_NOINLINE int chainTarget(int value) {
    int volatile result = value * 2 + 7;
    return result;
}

extern "C" EXAMPLE_NOINLINE int detourA(int value) { return reinterpret_cast<Target>(originalA)(value) + 100; }

extern "C" EXAMPLE_NOINLINE int detourB(int value) { return reinterpret_cast<Target>(originalB)(value) + 10; }

int main() {
    std::cout << "Original: " << chainTarget(7) << '\n';

    auto const target = reinterpret_cast<minsa::memory::Address>(&chainTarget);
    auto const a      = reinterpret_cast<minsa::memory::Address>(&detourA);
    auto const b      = reinterpret_cast<minsa::memory::Address>(&detourB);

    if (minsa::memory::hook(target, a, &originalA, minsa::memory::HookPriority::Normal) != 0) {
        std::cerr << "First hook failed\n";
        return 1;
    }

    if (minsa::memory::hook(target, b, &originalB, minsa::memory::HookPriority::Highest) != 0) {
        minsa::memory::unhook(target, a);
        std::cerr << "Second hook failed\n";
        return 1;
    }

    std::cout << "With two hooks: " << chainTarget(7) << '\n';

    minsa::memory::unhook(target, b);
    std::cout << "After removing B: " << chainTarget(7) << '\n';

    minsa::memory::unhookAll(target);
    std::cout << "After removing chain: " << chainTarget(7) << '\n';
    return 0;
}
