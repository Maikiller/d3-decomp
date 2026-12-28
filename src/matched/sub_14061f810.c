struct K { __int64 a, b; int c; __forceinline K() : a(0), b(0), c(0) {} };
typedef int (*f1)(void*, K*, int);
int sub_1404a1170(void* p);
int sub_14061f810(char* o)
{
    K k;
    int r = 0;
    if ((*(f1**)o)[0xf0/8](o, &k, 0)) {
        if (sub_1404a1170(*(void**)(o + 8))) {
            K* p = (K*)(*(char**)(*(char**)(o + 8) + 0x150) + 0x68);
            if (k.a == p->a && k.b == p->b && k.c == p->c)
                r = 1;
        }
    } else {
        r = !sub_1404a1170(*(void**)(o + 8));
    }
    return r;
}
