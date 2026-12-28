struct R { void* p; R(){} };
struct M { R find(void* k); };
void sub_140171830(int a, const char* b, int c, int d);
__declspec(noreturn) void sub_140176250(int a);
extern const char str_140fc6ead[];
extern "C" void sub_1407ee1e0(char* o, void* k)
{
    if (!((M*)(o + 0x10))->find(k).p) return;
    sub_140171830(0, str_140fc6ead, 0x6da, 1);
    sub_140176250(1);
}
