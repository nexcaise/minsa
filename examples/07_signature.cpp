#include "minsa/api/Minsa.h"

#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#if defined(__GNUC__) || defined(__clang__)
#define MINSA_USED __attribute__((used))
#else
#define MINSA_USED
#endif

// This unique byte sequence lives in writable data, which is always a separate RW segment (the layout of
// read-only data depends on the linker).
extern "C" MINSA_USED std::uint8_t minsaSignatureNeedle[8] = {0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18};

int main() {
    constexpr char const* module  = "minsa_example_signature";
    constexpr char const* pattern = "A1 B2 ?? D4 E5 F6 07 18";

    auto const address = minsa::memory::resolveSignature(module, pattern, minsa::memory::Scan::Writable);

    if (!address) {
        std::cerr << "Signature not found in the writable segments\n";
        return 1;
    }

    std::cout << "resolveSignature(): 0x" << std::hex << address << std::dec << '\n';

    // Repeated lookups use the internal cache and revalidate the matched bytes.
    auto const cached = minsa::memory::resolveSignature(module, pattern, minsa::memory::Scan::Writable);
    std::cout << "Cache result matches: " << std::boolalpha << (cached == address) << '\n';

    // Several patterns in one call (the module is looked up once); 0 marks a miss.
    std::vector<std::string_view> const patterns{"A1 B2 ?? D4 E5 F6 07 18", "00 00 00 00 DE AD BE EF 11"};
    auto const results = minsa::memory::resolveSignatures(module, patterns, minsa::memory::Scan::Writable);
    for (auto const& [signature, result] : results)
        std::cout << signature << " -> 0x" << std::hex << result << std::dec << '\n';

    // Try the patterns in order and use the first one that matches.
    auto const fallback = minsa::memory::resolveSignatureWithFallbacks(
        module,
        {"00 00 00 00 DE AD BE EF 11", pattern},
        minsa::memory::Scan::Writable
    );
    std::cout << "Fallback result matches: " << std::boolalpha << (fallback == address) << '\n';
    return fallback == address && results.at(std::string(patterns[0])) == address
                && results.at(std::string(patterns[1])) == 0
             ? 0
             : 1;
}
