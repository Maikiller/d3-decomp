extern int (*g_140fc1878)(__int64);
void sub_140c16c50(char *p)
{
    __int64 *h = (__int64 *)(p + 0x250);
    if (*h != -1) {
        g_140fc1878(*h);
        *h = -1;
    }
}
