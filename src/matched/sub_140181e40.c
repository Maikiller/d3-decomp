extern "C" void sub_140171830(int, const char *, int, int);
extern "C" __declspec(noreturn) void sub_140176250(int);

struct O { char pad[0x40]; void (*fn)(void *, void *); };
extern "C" void sub_140181e40(O *o, void *b, void *c)
{
    if (o->fn) { o->fn(b, c); return; }
    sub_140171830(0, "x", 0x32a, 1);
    sub_140176250(1);
}
