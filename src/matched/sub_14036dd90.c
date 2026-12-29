typedef unsigned __int64 u64;
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern "C" int sub_1401c4ca0(void);
extern "C" unsigned long g_141707b10;
extern "C" void *sub_1401c47b0(void *, int);
extern "C" int sub_14073a740(void *);
extern "C" int sub_14076e730(void *, int);
extern "C" u64 sub_1401c4cc0(void);
extern "C" void sub_1404a33f0(int, void *, int, u64);
extern "C" char g_141672f90;
extern "C" void sub_14036d8b0(void *);
extern "C" void sub_140346480(void *, int, int);
extern "C" void sub_14036dd90(void *unused)
{
    u64 msg;
    int id = sub_1401c4ca0();
    if (id != -1) {
        char *t = **(char ***)TlsGetValue(g_141707b10);
        void **list = *(void ***)(t + 0x198);
        if (list) {
            void *obj = sub_1401c47b0(*list, id);
            if (obj && sub_14073a740(obj)) {
                if (sub_14076e730(obj, 0xfffff2a4)) {
                    msg = 0x88;
                    sub_140346480(&msg, 0, 0);
                    return;
                }
                sub_1404a33f0(0x139, &msg, 8, sub_1401c4cc0());
                sub_14036d8b0(&g_141672f90);
                return;
            }
        }
    }
    msg = 0x52;
    sub_140346480(&msg, 0, 0);
}
