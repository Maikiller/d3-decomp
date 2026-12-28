typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct El { char a[0x80]; char b[0x20]; };
int sub_140507270(char *o, void *p);
char sub_140506dd0(char *o, int id);
char *sub_140504c30(void *p);
int sub_140504a70(char *a, int id);
char sub_1406e9e30(void *p);
void *sub_1405082f0(char *o, void *p);
void *sub_1401ba3b0(void);
static __forceinline __declspec(code_seg(".text$zz")) u64 off(char *m, int i) { u64 r = (i64)i * 0xa0 + 0x80; r += *(u64 *)(m + 0x48); return r; }
void *sub_140507a10(char *o, void *p)
{
    int id = sub_140507270(o, p);
    if (id != -1 && sub_140506dd0(o, id)) {
        char *m = sub_140504c30(o + 0xa70);
        if (!sub_1406e9e30((void *)off(m, sub_140504a70(m, id))) || sub_1405082f0(o, p))
            return o + 0x30;
    }
    return sub_1401ba3b0();
}
