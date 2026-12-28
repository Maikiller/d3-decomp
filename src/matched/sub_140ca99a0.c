extern "C" char* g_1414150b0; extern "C" char g_141195c80[]; extern "C" void sub_140c7a7e0(void*, void*, const char*, int);
extern "C" int sub_140ca99a0(char** o) {
    char* s = *o;
    if (*(void**)(s + 0x238)) {
        sub_140c7a7e0(*(void**)(g_1414150b0 + 0xd8), *(void**)(s + 0x238), g_141195c80, 0x159);
        *(void**)(s + 0x230) = 0; *(void**)(s + 0x238) = 0;
        return 0;
    }
    return 0;
}
