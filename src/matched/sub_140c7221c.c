typedef void (*Callback)(void);

extern Callback g_14125b810[], end_14125b810[];
void sub_140c7221c(void)
{
    Callback *last = end_14125b810;
    for (Callback *p = g_14125b810; p < last; ++p)
        if (*p)
            (*p)();
}
