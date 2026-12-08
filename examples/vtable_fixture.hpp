#pragma once

extern "C" {
void* minsaExampleActorInstance();
int   minsaExampleActorCall(void* instance, int value);
void  minsaExampleVtableAnchor();
}
