extern void (*g_140fc1a10)(__int64);
void sub_140c14c40(__int64 *p)
{
    if (*p != -1) {
        g_140fc1a10(*p);
        *p = -1;
    }
}
