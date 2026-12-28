extern int sub_14017c9a0(void*, int, int, int, int);
extern int sub_140170f40(int, int, int);
extern void sub_140170df0(int, int, int, const char*, int, int, void*);
extern const char unk_141078d58[];
void sub_1406deff0(char* a, int b, int c, int d)
{
    if (!sub_14017c9a0(a, b, c + 0x10, d, 0x86)) {
        if (sub_140170f40(5, 3, 0))
            sub_140170df0(5, 3, 0, unk_141078d58, d, c, a + 0x10);
    }
}
