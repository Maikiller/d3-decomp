extern "C" void sub_140b9e9b0(void*, unsigned);
extern "C" void sub_140bf3830(char* o, unsigned n) {
    if (n >= *(unsigned*)(o + 0x10) && n > *(unsigned*)(o + 0x14)) { sub_140b9e9b0(o, n); *(unsigned*)(o + 0x10) = n; return; }
    *(unsigned*)(o + 0x10) = n;
}
