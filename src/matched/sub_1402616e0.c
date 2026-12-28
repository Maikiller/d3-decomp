extern unsigned g_1416f5288;
extern int sub_140261690(void *);

int sub_1402616e0(void *p) {
    if (g_1416f5288 & 4)
        return !sub_140261690(p);
    return sub_140261690(p);
}
