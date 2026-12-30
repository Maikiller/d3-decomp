#define Q(p,n) (*(__int64 *)((char *)(p) + (n)))
extern void sub_140c431c0(char *,const char *,...);
int sub_140c52f40(char * p, __int64 size) {
    if (Q(p,0x6e0) && size > Q(p,0x6e0)) {
        sub_140c431c0(p,"Exceeded the maximum allowed file size (%I64d)",Q(p,0x6e0));
        return 0x3f;
    }
    Q(p,0xa88) = size;
    return 0;
}
