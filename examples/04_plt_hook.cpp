#include "minsa/api/Minsa.h"

#include <cstdio>
#include <iostream>

using Puts                                     = int (*)(char const*);
static minsa::memory::Address originalPuts     = 0;
static int                    replacementCalls = 0;

extern "C" int putsReplacement(char const* text) {
    ++replacementCalls;
    return reinterpret_cast<Puts>(originalPuts)(text);
}

int main() {
    // Resolve the executable's lazy PLT entry before replacing it.
    std::puts("PLT example: loader has resolved puts");

    if (!minsa::memory::hookPLT(
            "minsa_example_plt",
            "puts",
            reinterpret_cast<minsa::memory::Address>(&putsReplacement),
            &originalPuts
        )) {
        std::cerr << "PLT hook failed. Check the executable name and imported symbol.\n";
        return 1;
    }

    std::puts("This call passes through the PLT replacement");
    std::cout << "Replacement calls: " << replacementCalls << '\n';

    if (!minsa::memory::unhookPLT("minsa_example_plt", "puts")) {
        std::cerr << "PLT unhook failed\n";
        return 1;
    }

    std::puts("PLT restored");
    return 0;
}
