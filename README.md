# Minsa

Minsa is a native SDK for games modification on Android (and Linux - aarch64 and x86_64). It
gives a mod inline / PLT / GOT hooks, memory patches, signature scanning, symbol and vtable
resolution, a typed event bus, a logger and a few utilities, behind a layout and API style borrowed
from [LeviLamina](https://github.com/LiteLDev/LeviLamina).

| Platform | Architectures |
|----------|---------------|
| Android  | arm64-v8a, armeabi-v7a (ARM state), x86_64, x86 |
| Linux    | x86_64, aarch64 |

## A first hook

```cpp
#include "minsa/api/Minsa.h"

using namespace minsa::memory;

// Hooks libc's open(); installed when this library loads, removed when it unloads.
MINSA_AUTO_STATIC_HOOK(OpenHook, HookPriority::Normal, symbol("open").in("libc.so"), int, const char* path, int flags) {
    return origin(path, flags); // calls the original (or the next hook in the chain)
}
```

More in [`examples/`](examples/README.md).

## What is in the box

| Header (`minsa/api/…`) | Namespace | Purpose |
|---|---|---|
| `memory/Hook.h` | `minsa::memory` | `hook`, `unhook`, `hookPLT`, `hookGOT`, hook macros, `HookRegistrar` |
| `memory/Patch.h` | `minsa::memory` | `writeBytes`, `writeValue`, `nop`, `revertPatch` |
| `memory/Signature.h` | `minsa::memory` | `resolveSignature(s)`, fallbacks, `signature()` / `signatures()` identifiers |
| `memory/Symbol.h` | `minsa::memory` | `resolveSymbol`, `moduleBase`, `modulePath`, default module, `symbol()` |
| `memory/VTable.h` | `minsa::memory` | `findVtable` (also through RTTI), `resolveVtableFunction`, `vtableSlot()` |
| `memory/Memory.h` | `minsa::memory` | `Address`, `Scan`, `dAccess`, `virtualCall`, `isVirtualMember`, `CLASS_FIELD` |
| `event/EventBus.h` | `minsa::event` | typed, prioritised, cancellable events shared by every mod |
| `io/Logger.h` | `minsa::io` | named loggers, levels, logcat / stderr / file sinks, `std::format` |
| `data/Version.h` | `minsa::data` | semantic versions: parse, print, compare |
| `thread/…` | `minsa::thread` | `ThreadPoolExecutor`, `InterruptableSleep`, `setThreadName` |
| `utils/…` | `minsa::utils` | string helpers, FNV hashing, base64 |

### Hook macros

The macros follow LeviLamina's naming (`LL_*` aliases are provided, `MINSA_*` is the native spelling):

| Macro | Hooks | Installed |
|---|---|---|
| `MINSA_STATIC_HOOK` / `MINSA_AUTO_STATIC_HOOK` | a free function | by hand / automatically |
| `MINSA_TYPE_STATIC_HOOK` / `MINSA_AUTO_TYPE_STATIC_HOOK` | a static member of a class | by hand / automatically |
| `MINSA_INSTANCE_HOOK` / `MINSA_AUTO_INSTANCE_HOOK` | a member function, class unknown | by hand / automatically |
| `MINSA_TYPE_INSTANCE_HOOK` / `MINSA_AUTO_TYPE_INSTANCE_HOOK` | a member function of a known class | by hand / automatically |

All of them are used as `MACRO(Name, priority, identifier, ReturnType, Args...) { body }`. The
identifier is a function pointer, `signature(...)`, `signatures(a, b)` (first match wins),
`symbol(...)`, `vtableSlot(...)` or an address; `.in("lib.so")` selects the module, otherwise
`defaultModule()` (the game library) is used. Inside the body `origin(...)` continues the chain.
Virtual member pointers (`&Class::virtualFn`) are rejected with a log message; use `vtableSlot()`.

## Limitations

- Minsa does not suspend other threads while it patches code. Install hooks and patches while the
  target is idle, or from a thread that owns the target.
- The inline-hook relocator is deliberately conservative: it refuses targets whose first instructions
  are PC-relative (`adr`, `bl`, `call`, RIP-relative operands, …) instead of corrupting them.
- Thumb-mode ARM targets are not supported, only ARM state.

## CREDITS
- [LiteLDev/LeviMC](https://github.com/LiteLDev), because this library takes, uses and implements headers, etc. from LeviLamina.