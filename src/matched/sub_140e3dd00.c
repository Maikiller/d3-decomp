extern "C" const char g_141203b68[], g_141203b80[];
void sub_14010fb00(void *, const char *, unsigned __int64);
int sub_140e3dd00(unsigned flags, void *out, unsigned count) {
    sub_14010fb00(out, !(flags & 0x2) ? g_141203b80 : g_141203b68, count);
    return 1;
}
