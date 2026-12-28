extern int g_fef0;
extern char g_str[];
struct Str { char b[0x18]; Str(const char*); ~Str(); void *get(); };
void sub_1403e9c80();
void sub_140113190();
void sub_1403457a0(void*, void(*)(), void(*)(), int, int, int);
void sub_1403e9cf0(int x)
{
    g_fef0 = x;
    Str s(g_str);
    sub_1403457a0(s.get(), sub_1403e9c80, sub_140113190, 1, 0, 1);
}
