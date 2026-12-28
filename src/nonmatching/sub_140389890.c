struct E { int a, b; };
void find(void*, E*, int*, int, int);
void f(void* self, E* arr, int x)
{
    int i = 0;
    find(self, arr, &i, 0, x);
    E e;
    e.a = 0xff;
    e.b = 0x11;
    arr[i] = e;
}
