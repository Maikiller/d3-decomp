typedef void (*Callback)(void);

extern Callback g_14125b820[], end_14125b820[];
void sub_140c72258(void)
{
    Callback *last = end_14125b820;
    for (Callback *p = g_14125b820; p < last; ++p)
        if (*p)
            (*p)();
}
