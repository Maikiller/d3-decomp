typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
u8 sub_140140cf0(char *self, int *req)
{
    char *t = (char *)Q(self,8);
    char *o = (char *)Q(req,8);
    u8 r;
    if (t) {
        r = (*(u8 (**)(char *, int *))(t + *req))(t, req);
        if (r) {
            char *d = (char *)Q(o,0x58);
            if (d)
                Q(d,0x68) = Q(req,0x50);
        }
        return r;
    }
    return 0;
}
