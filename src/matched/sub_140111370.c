void *sub_140175460(unsigned long long);
__declspec(dllimport) __declspec(noreturn) void imp_140fc2410(void);
__declspec(noreturn) void sub_140113e30(void);
void *sub_140111370(unsigned long long n)
{
    unsigned long long t = n + 0x27;
    if (t > n) {
        void *p = sub_140175460(t);
        if (p) {
            unsigned long long a = ((unsigned long long)p + 0x27) & ~31ULL;
            ((void **)a)[-1] = p;
            return (void *)a;
        }
        imp_140fc2410();
    }
    sub_140113e30();
}
