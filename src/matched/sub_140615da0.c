char sub_1406e9e10(void* p);
char sub_1406e81b0(void* a, void* b);
void sub_140531a00(void* a, void* b, void* c, char d);
typedef int (*f2)(void*, void*);
int sub_140615da0(void** o, void* b, void* c)
{
    if (sub_1406e9e10(b)) return 0;
    if (sub_1406e81b0(b, (char*)o + 0x7dc))
        return (*(f2**)o)[0x108/8](o, c);
    sub_140531a00(*(void**)((char*)o + 0x30), b, c, 1);
}
