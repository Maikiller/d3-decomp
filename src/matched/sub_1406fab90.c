extern "C" void sub_140171830(int, const char *, int, int);
extern "C" __declspec(noreturn) void sub_140176250(int);

struct O { char pad[0x30]; unsigned f30; };
extern "C" void sub_1406fab90(void *a, int *v, O *o, char *base, unsigned off)
{
    if (!(o->f30 & 0x10000)) { *(int *)(base + off) = *v; return; }
    sub_140171830(0, "x", 0x5db, 1);
    sub_140176250(1);
}
