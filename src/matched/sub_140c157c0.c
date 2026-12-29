extern void *(*g_140fc17c8)(void);
extern int (*g_140fc16b0)(void *, __int64 *, __int64 *);

__int64 sub_140c157c0(void) {
    __int64 value, high;
    return g_140fc16b0(g_140fc17c8(), &value, &high) ? value : -1;
}
