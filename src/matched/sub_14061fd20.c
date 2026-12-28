typedef int (*fn_t)(void*);
struct A { int n; int pad; int* d; };
int sub_14061fd20(void** o)
{
    if (!(*(fn_t**)o)[0x90/8](o)) {
        if (*(int*)((char*)o + 0x970) <= 0 || !**(int**)((char*)o + 0x968))
            return 0;
    }
    return 1;
}
