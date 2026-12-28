struct V { void* f[4]; int (*m)(void*); };
char* sub_14036fb10(void);
void* sub_1404a01a0(void* p);
char sub_1406e81e0(void* a, void* b);
int sub_140531400(char* o)
{
    char* b = *(char**)(sub_14036fb10() + 0x20);
    void* c = *(void**)(b + 0x10);
    if ((*(V**)c)->m(c)) goto t;
    if (sub_1406e81e0(sub_1404a01a0(b), o + 0x180)) goto t;
    return 0;
t:
    return 1;
}
