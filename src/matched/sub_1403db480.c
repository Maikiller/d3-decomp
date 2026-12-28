struct G { char p[0x1cdc]; int flag; };
extern struct G *g_obj;
extern __int64 *get(void);
void sub_1403db480(void) {
    __int64 *p = (__int64 *)g_obj;
    if (*p != *get()) g_obj->flag = 1;
}
