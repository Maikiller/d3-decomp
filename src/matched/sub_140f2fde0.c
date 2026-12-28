extern "C" void sub_140f2fa50(); extern "C" void sub_140721e90(void*, void*); extern "C" void sub_140af6690(void*, void*);
extern "C" void *sub_140f2f7e0(), *sub_140f2f810(), *sub_140f2f780(), *sub_140f2f7b0();
extern "C" char g_141872a00[]; extern "C" void *g_1418729c0, *g_1418729d0, *g_1418729e0, *g_1418729f0;
extern "C" void sub_140f2fde0() {
    sub_140721e90(g_141872a00, (void*)&sub_140f2fa50);
    void* r = sub_140f2f7e0(); sub_140af6690(g_1418729c0, r);
    r = sub_140f2f810(); sub_140af6690(g_1418729d0, r);
    r = sub_140f2f780(); sub_140af6690(g_1418729e0, r);
    r = sub_140f2f7b0(); sub_140af6690(g_1418729f0, r);
}
