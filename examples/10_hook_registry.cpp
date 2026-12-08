#include "minsa/api/Minsa.h"

#include <iostream>

#if defined(__GNUC__) || defined(__clang__)
#define EXAMPLE_NOINLINE __attribute__((noinline))
#else
#define EXAMPLE_NOINLINE
#endif

using Target = int (*)(int);

static minsa::memory::Address originalA = 0;
static minsa::memory::Address originalB = 0;

extern "C" EXAMPLE_NOINLINE int registryTargetA(int value) {
    int volatile result = value + 10;
    return result;
}

extern "C" EXAMPLE_NOINLINE int registryTargetB(int value) {
    int volatile result = value + 20;
    return result;
}

extern "C" EXAMPLE_NOINLINE int registryDetourA(int value) { return reinterpret_cast<Target>(originalA)(value) + 100; }

extern "C" EXAMPLE_NOINLINE int registryDetourB(int value) { return reinterpret_cast<Target>(originalB)(value) + 200; }

int main() {
    auto const targetA = reinterpret_cast<minsa::memory::Address>(&registryTargetA);
    auto const targetB = reinterpret_cast<minsa::memory::Address>(&registryTargetB);

    if (minsa::memory::hook(targetA, reinterpret_cast<minsa::memory::Address>(&registryDetourA), &originalA) != 0) {
        std::cerr << "First hook installation failed\n";
        return 1;
    }

    if (minsa::memory::hook(targetB, reinterpret_cast<minsa::memory::Address>(&registryDetourB), &originalB) != 0) {
        minsa::memory::unhookAll(targetA);
        std::cerr << "Second hook installation failed\n";
        return 1;
    }

    std::cout << "Target A hooked: " << registryTargetA(1) << '\n';
    std::cout << "Target B hooked: " << registryTargetB(1) << '\n';

    if (!minsa::memory::removeHook(targetA)) {
        minsa::memory::unhookAll(targetA);
        minsa::memory::unhookAll(targetB);
        std::cerr << "Removing the first hook by patch address failed\n";
        return 1;
    }

    std::cout << "Original A cleared: " << std::boolalpha << (originalA == 0) << '\n';

    minsa::memory::unhookAll(targetB);
    std::cout << "Original B cleared: " << (originalB == 0) << '\n';
    std::cout << "Restored targets: " << registryTargetA(1) << ", " << registryTargetB(1) << '\n';

    return originalA == 0 && originalB == 0 ? 0 : 1;
}
