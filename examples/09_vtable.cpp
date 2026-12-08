#include "minsa/api/Minsa.h"

#include "vtable_fixture.hpp"

#include <iostream>

int main() {
    minsaExampleVtableAnchor();

    constexpr char const* module             = "libminsa_example_vtable.so";
    constexpr char const* publicVtableSymbol = "_ZTV10MinsaActor";
    constexpr char const* hiddenVtableSymbol = "_ZTV11HiddenActor";

    auto** table = minsa::memory::findVtable(module, publicVtableSymbol);
    if (!table) {
        std::cerr << "Public vtable symbol was not found\n";
        return 1;
    }

    auto const resolved = minsa::memory::resolveVtableFunction(module, publicVtableSymbol, 0);
    std::cout << "Resolved slot 0: 0x" << std::hex << resolved << std::dec << '\n';
    if (resolved != reinterpret_cast<minsa::memory::Address>(table[0])) {
        std::cerr << "resolveFunction() does not match the vtable slot\n";
        return 1;
    }

    // HiddenActor's vtable is not exported in .dynsym; findVtable() exercises the RTTI fallback.
    auto** hiddenTable = minsa::memory::findVtable(module, hiddenVtableSymbol);
    std::cout << "Hidden vtable RTTI fallback: " << (hiddenTable ? "found" : "not found") << '\n';
    return hiddenTable ? 0 : 1;
}
