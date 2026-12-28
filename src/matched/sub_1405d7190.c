typedef unsigned __int64 u64;
extern void sub_140175490(void*, int);
extern void sub_140396240(void*);
extern void sub_14057d810(void*, void*);
extern char unk_1416d11f0, unk_1416cff00;
void sub_1405d7190(void* u, char* p)
{
    sub_140175490(p, 0x158);
    sub_140396240(p + 0xf0);
    *(int*)(p + 0x10) = 1;
    *(u64*)(p + 0x18) = 0x3c;
    *(u64*)(p + 0x20) = 0x1e;
    sub_14057d810(p + 0x28, &unk_1416d11f0);
    sub_14057d810(p + 0x58, &unk_1416d11f0);
    sub_14057d810(p + 0x88, &unk_1416cff00);
    sub_14057d810(p + 0xb8, &unk_1416cff00);
    *(int*)(p + 0xe8) = 0;
}
