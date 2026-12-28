typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_140776830(char *p, int *a, int *b)
{
    char *q;
    *a = -1;
    *b = -1;
    q = *(char**)(p+0x290);
    if (q && *(int*)(q+0xc0) > 0) {
        *a = *(int*)(q+4);
        *b = *(int*)(q+0xc);
    }
}
