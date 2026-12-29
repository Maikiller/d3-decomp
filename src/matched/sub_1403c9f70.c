extern int sub_1403c7c40(int);
extern void* g_14167d948;
extern void sub_1403c73f0(int,int);

void sub_1403c9f70(int n)
{
    if (sub_1403c7c40(n)) { *(int *)((char *)g_14167d948 + 0x84) = n;
    sub_1403c73f0(n,0);
    };
}
