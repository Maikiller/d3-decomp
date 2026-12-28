typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_1401ba4e0(void *b, void *a, void *c);
void sub_14050a6f0(void *o, int id);
int sub_14019cd20(void *p);
char *sub_140197fc0(void *p);
void sub_140195d30(void *p, int a);
void sub_14050b7c0(void *o);
struct Info { char p[0x238]; void *a; char b[1]; };
void sub_14050c800(void *o, int id)
{
    char buf[0x210];
    Info *i = (*(Info *(***)(void *))o)[0x148 / 8](o);
    sub_1401ba4e0(buf, i->a, i->b);
    sub_14050a6f0(o, id);
    if (sub_14019cd20(buf) && !*(void **)(sub_140197fc0(buf) + 0x478)) {
        sub_140195d30(buf, 1);
        sub_14050b7c0(o);
    }
}
