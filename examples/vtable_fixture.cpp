#include "vtable_fixture.hpp"
#include <typeinfo>

class MinsaActor {
public:
    virtual int transform(int value) { return value * 2 + 1; }
};

class __attribute__((visibility("hidden"))) HiddenActor {
public:
    virtual int transform(int value) { return value * 3 + 2; }
};

static MinsaActor  actor;
static HiddenActor hiddenActor;

#if defined(__GNUC__) || defined(__clang__)
__attribute__((used))
#endif
static const std::type_info* const hiddenTypeInfo = &typeid(HiddenActor);

extern "C" void* minsaExampleActorInstance() { return &actor; }

extern "C" int minsaExampleActorCall(void* instance, int value) {
    return static_cast<MinsaActor*>(instance)->transform(value);
}

extern "C" void minsaExampleVtableAnchor() {
    (void)actor.transform(1);
    (void)hiddenActor.transform(1);
    (void)hiddenTypeInfo;
}
