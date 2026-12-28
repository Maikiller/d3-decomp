extern "C" char* g_1414150b0; extern "C" char g_1411961c0[]; extern "C" void sub_140c7a7e0(void*, void*, const char*, int);
extern "C" int sub_140caaf00(char** o) {
    char* s = *o;
    if (*(void**)(s + 0x2e0)) {
        sub_140c7a7e0(*(void**)(g_1414150b0 + 0xd8), *(void**)(s + 0x2e0), g_1411961c0, 0xe2);
        *(void**)(s + 0x2d8) = 0; *(void**)(s + 0x2e0) = 0;
        return 0;
    }
    return 0;
}
