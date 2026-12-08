# Examples

Small programs, each exercising one part of the API.

| File | Shows |
|---|---|
| `basic.cpp` | the smallest hook |
| `00_info.cpp` | version and architecture |
| `01_inline_hook.cpp` | `minsa::memory::hook` / `unhook` |
| `02_multi_hook.cpp` | several detours on one target, priorities |
| `04_plt_hook.cpp`, `05_got_hook.cpp` | PLT and GOT hooks |
| `06_patch.cpp` | `writeValue`, `revertPatch` |
| `07_signature.cpp` | signature scans |
| `08_library.cpp` | module and symbol lookup |
| `09_vtable.cpp` | vtables, including RTTI lookup of hidden classes |
| `10_hook_registry.cpp` | removing hooks by address |
| `11_hook_macro.cpp` | `LL_*` / `MINSA_*` hook macros |
| `12_event_bus.cpp` | typed events with priorities and cancellation |
| `13_logger.cpp` | loggers and sinks |
| `14_thread_pool.cpp` | `ThreadPoolExecutor` with delayed callbacks |
