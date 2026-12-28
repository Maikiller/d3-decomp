extern "C" void sub_14096da80(); extern "C" void sub_140721e90(void*, void*); extern "C" void sub_140af6690(void*, void*);
extern "C" void *sub_14096d660(), *sub_14096d690(), *sub_14096d6c0(), *sub_14096d630();
extern "C" char g_141808ae0[]; extern "C" void *g_141808aa0, *g_141808ab0, *g_141808ac0, *g_141808ad0;
extern "C" void sub_14096de00() {
    sub_140721e90(g_141808ae0, (void*)&sub_14096da80);
    void* r = sub_14096d660(); sub_140af6690(g_141808aa0, r);
    r = sub_14096d690(); sub_140af6690(g_141808ab0, r);
    r = sub_14096d6c0(); sub_140af6690(g_141808ac0, r);
    r = sub_14096d630(); sub_140af6690(g_141808ad0, r);
}
