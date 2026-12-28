typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_1401ba4e0(void *b, void *a, void *c);
int sub_14019cd20(void *p);
void sub_140195d30(void *p, int a);
void *sub_140197fe0(void *p);
void sub_1401e8dd0(void *p);
extern char g_1415cf800, g_1415cfa10;
struct M { char p[0x38]; void *a; char b[1]; };
void sub_14037f6d0(void *u, M *m)
{
    char buf[0x210];
    sub_1401ba4e0(buf, m->a, m->b);
    if (sub_14019cd20(buf)) sub_140195d30(buf, 1);
    if (sub_14019cd20(&g_1415cf800)) sub_1401e8dd0(sub_140197fe0(&g_1415cf800));
    if (sub_14019cd20(&g_1415cfa10)) sub_1401e8dd0(sub_140197fe0(&g_1415cfa10));
}
