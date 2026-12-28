extern void* sub_1406deb60(void*, int);
extern unsigned char* sub_1406e4740(void*, int);
extern void sub_14017c200(void*);
extern void sub_140170dd0(void*);
extern void sub_1406dd9d0(void*);
extern void sub_1406e4b00(void*, int);
extern void sub_1406e4210(void*, int);
int sub_1406dda00(void* a, int b)
{
    void* h = sub_1406deb60(a, b);
    unsigned char* e;
    if (!h)
        return (int)(__int64)h;
    e = sub_1406e4740(h, 0);
    if (e) {
        if (*(int*)(e + 0x130) == 0) {
            sub_14017c200(e + 0x18);
            sub_140170dd0(e + 0x28);
        }
        sub_1406dd9d0(h);
    }
    if (!b) {
        sub_1406e4b00(h, 1);
        return 1;
    }
    sub_1406e4210(h, 0);
    return 1;
}
