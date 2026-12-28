extern "C" void sub_1409ad390(); extern "C" void sub_140721e90(void*, void*); extern "C" void sub_140af6690(void*, void*);
extern "C" void *sub_1409ad0f0(), *sub_1409ad120(), *sub_1409ad0c0(), *sub_1409ad090();
extern "C" char g_1418095c8[]; extern "C" void *g_141809588, *g_141809598, *g_1418095a8, *g_1418095b8;
extern "C" void sub_1409ad710() {
    sub_140721e90(g_1418095c8, (void*)&sub_1409ad390);
    void* r = sub_1409ad0f0(); sub_140af6690(g_141809588, r);
    r = sub_1409ad120(); sub_140af6690(g_141809598, r);
    r = sub_1409ad0c0(); sub_140af6690(g_1418095a8, r);
    r = sub_1409ad090(); sub_140af6690(g_1418095b8, r);
}
