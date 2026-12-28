void sub_1401e6820(void*, void*, void*); float sub_1401d6190(void*, int); void *sub_1401d5f30(void*, int); int sub_1406deb80(int, void*); void *sub_1401bab30(void*);
void sub_1401e8b00(char *o, void *b, void *s) {
    sub_1401e6820(o, b, s);
    *(unsigned int*)(o + 0x4a8) = (unsigned int)(sub_1401d6190(s, 0xb8) * 1000.0f);
    *(int*)(o + 0x4ac) = sub_1406deb80(0x28, sub_1401d5f30(s, 0xb9));
    *(void**)(o + 0x4b0) = sub_1401bab30(sub_1401d5f30(s, 0xba));
}
