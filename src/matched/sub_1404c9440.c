extern void *sub_140175880(void *, void *, unsigned __int64, int);
typedef unsigned short Index;

int sub_1404c9440(void *p)
{
    unsigned size = (*(unsigned *)((char *)p + 0x100));
    if (size >= 0xfffe) return 0;
    unsigned count = size * 2 < 0xfffe ? size * 2 : 0xfffe;
    (*(void * *)((char *)p + 0x120)) = sub_140175880((*(void * *)((char *)p + 0x120)), (*(void * *)((char *)p + 0x128)), (unsigned __int64)count * 0x80, 0x80);
    for (Index k = (Index)(*(unsigned *)((char *)p + 0x100)); k < count; ++k) {
        char *entry = (char *)(*(void * *)((char *)p + 0x120)) + (__int64)k * 0x80;
        *(int *)entry = -1;
        *(Index *)(entry + 4) = k + 1;
    }
    *(Index *)((char *)(*(void * *)((char *)p + 0x120)) + (__int64)(count - 1) * 0x80 + 4) = 0xffff;
    *(Index *)((char *)p + 0x112) = (Index)(*(unsigned *)((char *)p + 0x100));
    (*(unsigned *)((char *)p + 0x114)) = count - (*(unsigned *)((char *)p + 0x100));
    (*(unsigned *)((char *)p + 0x100)) = count;
    return 1;
}
