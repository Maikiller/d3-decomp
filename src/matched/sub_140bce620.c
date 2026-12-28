extern "C" void sub_140b86830(void*, unsigned);
extern "C" void sub_140bce620(char* o, unsigned n) {
    if (n >= *(unsigned*)(o + 0x10) && n > *(unsigned*)(o + 0x14)) { sub_140b86830(o, n); *(unsigned*)(o + 0x10) = n; return; }
    *(unsigned*)(o + 0x10) = n;
}
