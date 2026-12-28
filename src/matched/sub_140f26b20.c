extern "C" void sub_140f26790(); extern "C" void sub_140721e90(void*, void*); extern "C" void sub_140af6690(void*, void*);
extern "C" void *sub_140f26520(), *sub_140f26550(), *sub_140f264c0(), *sub_140f264f0();
extern "C" char g_141872848[]; extern "C" void *g_141872808, *g_141872818, *g_141872828, *g_141872838;
extern "C" void sub_140f26b20() {
    sub_140721e90(g_141872848, (void*)&sub_140f26790);
    void* r = sub_140f26520(); sub_140af6690(g_141872808, r);
    r = sub_140f26550(); sub_140af6690(g_141872818, r);
    r = sub_140f264c0(); sub_140af6690(g_141872828, r);
    r = sub_140f264f0(); sub_140af6690(g_141872838, r);
}
