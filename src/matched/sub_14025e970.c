extern unsigned char sub_14071b520(char *, void *, unsigned __int64, unsigned __int64 *);

unsigned char sub_14025e970(char *self, char *src, unsigned key)
{
    unsigned __int64 found = 0;
    if (*(int *)self)
        return 0;
    return sub_14071b520(self + 8, src, key, &found) && (unsigned)found == key;
}
