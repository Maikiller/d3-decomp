struct R { int a; unsigned char f; };
struct R *sub_1406e6b60(int);
int sub_1406eece0(void);
void *sub_14019f4e0(void);
int sub_14019f470(void*);
void sub_14024e280(int, int, int, int);
void sub_1405bcf60(int a, int b)
{
    if (!(sub_1406e6b60(a)->f & 0x40) && !sub_1406eece0() && !sub_14019f470(sub_14019f4e0())) {
        if ((unsigned)(a - 1) <= 399)
            sub_14024e280(a, a == 400, 0, b);
    }
}
