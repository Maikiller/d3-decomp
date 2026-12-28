extern "C" void sub_140171830(int, const char *, int, int);
extern "C" __declspec(noreturn) void sub_140176250(int);

struct O { char pad[0x18]; __int64 f18; char pad2[0x34]; int f54; };
extern "C" void *sub_14072f000(int);
extern "C" void sub_1407327b0(void *a, O *o, void **out)
{
    if (!o->f18) { *out = sub_14072f000(o->f54); return; }
    sub_140171830(0, "x", 0xa64, 1);
    sub_140176250(1);
}
