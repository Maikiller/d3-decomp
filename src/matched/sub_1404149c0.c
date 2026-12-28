extern int sub_140414590(void);
extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
extern void *sub_1401c47b0(void *, int);
extern void sub_140414b20(void *);

void sub_1404149c0(void)
{
    int id = sub_140414590();
    if (id != -1) {
        void **context = *(void ***)(**g_140fc18f0(g_141707b10) + 0x198);
        if (context) {
            void *entry = sub_1401c47b0(*context, id);
            if (entry)
                sub_140414b20(entry);
        }
    }
}
