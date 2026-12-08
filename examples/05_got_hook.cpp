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
    // Resolve the executable's lazy PLT entry before replacing relocation slots.
    std::puts("GOT example: loader has resolved puts");

    if (!minsa::memory::hookGOT(
            "minsa_example_got",
            "puts",
            reinterpret_cast<minsa::memory::Address>(&putsReplacement),
            &originalPuts
        )) {
        std::cerr << "GOT hook failed. Check the executable name and imported symbol.\n";
        return 1;
    }

    std::puts("This call passes through a GOT relocation replacement");
    std::cout << "Replacement calls: " << replacementCalls << '\n';

    if (!minsa::memory::unhookGOT("minsa_example_got", "puts")) {
        std::cerr << "GOT unhook failed\n";
        return 1;
    }

    std::puts("GOT restored");
    return 0;
}
