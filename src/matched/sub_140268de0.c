int a(void*); void **b(void*);
void sub_140268de0(char *p) {
    if (a(p + 0xc90)) {
        void **o = b(p + 0xc90);
        (*(void(**)(void*, int, int, int))(*(char**)o + 0x148))(o, 0, 0, 0);
    }
}
