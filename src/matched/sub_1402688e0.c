int sub_14019cd20(void*); void *sub_140197d90(void*); int sub_1401e6590(void*, void*); int sub_1401ea3f0(void*, void*);
int sub_1402688e0(char *o, void *s) {
    if (*(char**)(o + 0xa78)) {
        int r = sub_14019cd20(s);
        if (!r) return r;
        { void *p = sub_140197d90(s); if (sub_1401e6590(p, *(char**)(o + 0xa78) + 0x30)) return 1; }
    }
    return sub_1401ea3f0(o, s);
}
