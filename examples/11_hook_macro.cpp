// Declarative hooks: the macros generate the hook, the detour and the install / remove code.
#include <iostream>

#include "minsa/api/Minsa.h"

#define EXAMPLE_NOINLINE __attribute__((noinline))

extern "C" EXAMPLE_NOINLINE int macroTarget(int value) {
    int volatile result = value * 2 + 7;
    return result;
}

class Counter {
public:
    EXAMPLE_NOINLINE int add(int delta) {
        int volatile base = mValue;
        mValue            = base + delta;
        return mValue;
    }
    int mValue = 0;
};

// A free function identified by its address. Install and remove it by hand.
LL_STATIC_HOOK(DoubleHook, HookPriority::Normal, &macroTarget, int, int value) { return origin(value) * 2; }

// The same target, identified by its exported symbol, installed for as long as this library is loaded.
// A lower priority number runs earlier in the chain.
LL_AUTO_STATIC_HOOK(
    AddTenHook,
    HookPriority::High,
    minsa::memory::symbol("macroTarget").in("minsa_example_hook_macro"),
    int,
    int value
) {
    return origin(value) + 10;
}

// A member function of a known class: `this` is the hooked object and its members are visible.
LL_TYPE_INSTANCE_HOOK(AddHook, HookPriority::Normal, Counter, &Counter::add, int, int delta) {
    return origin(delta * 100);
}

int main() {
    std::cout << "macroTarget(1) with the automatic hook: " << macroTarget(1) << '\n'; // (1*2+7)+10 = 19

    if (DoubleHook::hook() != 0) return 1;
    std::cout << "with both hooks:                        " << macroTarget(1) << '\n'; // ((9)*2)+10 = 28
    DoubleHook::unhook();

    Counter counter;
    if (AddHook::hook() != 0) return 1;
    std::cout << "Counter::add(2) hooked:                 " << counter.add(2) << '\n'; // 200
    AddHook::unhook();
    std::cout << "Counter::add(2) restored:               " << counter.add(2) << '\n'; // 202

    return 0;
}
