extern "C" char* g_1414150b0; extern "C" char g_1411964d0[]; extern "C" void sub_140c7a7e0(void*, void*, const char*, int);
extern "C" int sub_140caed40(char** o) {
    char* s = *o;
    if (*(void**)(s + 0x228)) {
        sub_140c7a7e0(*(void**)(g_1414150b0 + 0xd8), *(void**)(s + 0x228), g_1411964d0, 0xca);
        *(void**)(s + 0x230) = 0; *(void**)(s + 0x228) = 0;
        return 0;
    }
    return 0;
}
