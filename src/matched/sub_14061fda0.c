typedef int (*fn_t)(void*);
int sub_14061fda0(void** o)
{
    if ((*(fn_t**)o)[0x118/8](o)) goto t;
    if (*(int*)((char*)o + 0x804)) goto t;
    return 0;
t:
    return 1;
}
