extern void sub_140175490(void*, int);
extern void sub_14057d810(void*, void*);
extern void sub_14057d8c0(void*, void*);
extern char unk_1416d0b90, unk_1416d1820, unk_1416cfed0;
void sub_1405d7530(void* u, char* p)
{
    sub_140175490(p, 0x1a0);
    *(int*)(p + 0xc) = 0;
    *(int*)(p + 0x10) = 0x3c;
    *(int*)(p + 0x14) = 0x1e;
    *(float*)(p + 0x18) = 20.0f;
    *(float*)(p + 0x1c) = 40.0f;
    sub_14057d8c0(p + 0x20, &unk_1416d0b90);
    sub_14057d8c0(p + 0x50, &unk_1416d0b90);
    sub_14057d810(p + 0x80, &unk_1416d1820);
    sub_14057d810(p + 0xb0, &unk_1416cfed0);
    sub_14057d810(p + 0xe0, &unk_1416d1820);
    sub_14057d810(p + 0x110, &unk_1416cfed0);
    sub_14057d810(p + 0x140, &unk_1416d1820);
    sub_14057d810(p + 0x170, &unk_1416cfed0);
}
