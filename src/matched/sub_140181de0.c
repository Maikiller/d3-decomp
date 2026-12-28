extern "C" void sub_140171830(int, const char *, int, int);
extern "C" __declspec(noreturn) void sub_140176250(int);
extern "C" char g_140fc6ead[];
struct S { char d[8]; S(const S &); ~S(); };
struct C { char pad[0x38]; S (*fn)(void *); S get(void *a); };
S C::get(void *a)
{
    if (fn)
        return fn(a);
    sub_140171830(0, g_140fc6ead, 0x31e, 1);
    sub_140176250(1);
}
