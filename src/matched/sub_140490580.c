typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct It { virtual void del(int f); };
struct Mgr { char p[0x20]; It **arr; u64 count;  };
static Mgr *g_1416c5f48;
__declspec(code_seg(".text$zz")) void set_g(Mgr *m) { g_1416c5f48 = m; }
extern char g_14158ff30;
int sub_14019cd20(void *p);
void *sub_140197f00(void *p);
void sub_14050a5d0(void *p);
void sub_140490580(void)
{
    if (g_1416c5f48) {
        u32 i;
        for (i = 0; i < g_1416c5f48->count; i++) {
            It *o = g_1416c5f48->arr[i];
            if (o) o->del(5);
            g_1416c5f48->arr[i] = 0;
        }
        g_1416c5f48->count = 0;
    }
    if (sub_14019cd20(&g_14158ff30))
        sub_14050a5d0(sub_140197f00(&g_14158ff30));
}
