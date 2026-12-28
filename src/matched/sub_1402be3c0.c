struct sub_14020b7b0 { char d[0x20]; ~sub_14020b7b0(); };
struct K { sub_14020b7b0 n; __forceinline ~K() {} };
struct S { K n; __forceinline ~S() {} };
S sub_14049e7c0();
extern "C" void sub_140520690(const char *, int, const S &, int);
extern "C" void sub_1402be3c0(int id)
{
    if (id)
        sub_140520690("Error_BlockedPlayer_Remove", id, sub_14049e7c0(), 0);
}
