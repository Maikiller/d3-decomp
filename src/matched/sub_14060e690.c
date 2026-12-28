struct O {
    virtual void v0(); virtual int v1();
};
typedef int (*f1)(void*);
typedef int (*f2)(void*, int);
typedef int (*f3)(void*, void*);
int sub_14060e690(void** o, void* b)
{
    if ((*(f1**)o)[1](o) && !(*(f1**)o)[0x110/8](o) && !(*(f2**)o)[0x98/8](o, 0)
        && !(*(int*)((char*)o + 0x970) > 0 && **(int**)((char*)o + 0x968)))
        return !(*(f3**)o)[0x68/8](o, b);
    return 0;
}
