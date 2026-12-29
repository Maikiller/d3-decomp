typedef unsigned __int64 u64;
extern "C" {
extern char g_141166380[], g_141166400[];
void sub_140af8770(void *, unsigned);
void sub_140af84a0(void *, const void *, int);
void sub_140af8650(void *, const void *, int);
}
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct Value { const char *data; u64 size; };
extern "C" void sub_140af9140(int number, const Value &value, char *out)
{
    sub_140af8770(out, number * 8 | 2);
    (value.size <= 0x7fffffff) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141166380, 0x191).sub_140ad1360(g_141166400));
    sub_140af8770(out, (unsigned)value.size);
    int n = (int)value.size;
    const char *d = value.data;
    if (out[0x19])
        sub_140af84a0(out, d, n);
    else
        sub_140af8650(out, d, n);
}
