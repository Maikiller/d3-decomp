extern char g_140fccf70[];
extern void sub_140175470(void *,unsigned __int64);
int sub_14016dde0(char *p) {
    int count = --*(volatile int *)(p + 0x8);
    if (count) return count;
    *(long long *)(p + 0x10) = 0;
    *(void * *)(p) = g_140fccf70;
    sub_140175470(p,0x30);
    return 0;
}
