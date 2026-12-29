struct sub_14017efb0 { sub_14017efb0(int,int); ~sub_14017efb0(); };
extern "C" int g_14146dea8;
struct Registry : sub_14017efb0 {

    Registry() : sub_14017efb0(0x10,0) { g_14146dea8 = 1; }
};
extern "C" sub_14017efb0 g_14146de30;
extern "C" void sub_140fb9290();
extern "C" int sub_140c71174(void (*)());
inline void *operator new(size_t, void *p) { return p; }
extern "C" void sub_14002cba0(void)
{
    new (&g_14146de30) Registry;
    sub_140c71174(sub_140fb9290);
}
