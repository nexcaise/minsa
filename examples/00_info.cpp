#include "minsa/api/Minsa.h"

#include <iostream>

int main() {
    std::cout << "Minsa " << minsa::version().toString() << '\n';

    switch (minsa::architecture()) {
    case minsa::Architecture::ARM32:
        std::cout << "Architecture: ARM32\n";
        break;
    case minsa::Architecture::AArch64:
        std::cout << "Architecture: AArch64\n";
        break;
    case minsa::Architecture::X86:
        std::cout << "Architecture: x86\n";
        break;
    case minsa::Architecture::X86_64:
        std::cout << "Architecture: x86_64\n";
        break;
    default:
        std::cout << "Architecture: unknown\n";
        break;
    }
}
