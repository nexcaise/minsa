#include "minsa/api/Minsa.h"

#include <iostream>

#if defined(__GNUC__) || defined(__clang__)
#define EXAMPLE_NOINLINE __attribute__((noinline))
#else
#define EXAMPLE_NOINLINE
#endif

using ExampleFunction                          = int (*)(int);
static minsa::memory::Address originalFunction = 0;

extern "C" EXAMPLE_NOINLINE int targetFunction(int value) {
    int volatile result = value + 20;
    return result;
}

extern "C" EXAMPLE_NOINLINE int replacementFunction(int value) {
    return reinterpret_cast<ExampleFunction>(originalFunction)(value) + 100;
}

int main() {
    std::cout << "Before hook: " << targetFunction(1) << '\n';

    auto const target = reinterpret_cast<minsa::memory::Address>(&targetFunction);
    auto const detour = reinterpret_cast<minsa::memory::Address>(&replacementFunction);

    if (minsa::memory::hook(target, detour, &originalFunction) != 0 || !originalFunction) {
        std::cerr << "Could not install the inline hook\n";
        return 1;
    }

    std::cout << "After hook: " << targetFunction(1) << '\n';

    if (!minsa::memory::unhook(target, detour)) {
        std::cerr << "Could not remove the inline hook\n";
        return 1;
    }

    std::cout << "After unhook: " << targetFunction(1) << '\n';
    return 0;
}
