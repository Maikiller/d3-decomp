extern "C" void sub_140b8cf00(void*, unsigned);
extern "C" void sub_140b8cd70(char* o, unsigned n) {
    if (n >= *(unsigned*)(o + 0x10) && n > *(unsigned*)(o + 0x14)) { sub_140b8cf00(o, n); *(unsigned*)(o + 0x10) = n; return; }
    *(unsigned*)(o + 0x10) = n;
}
