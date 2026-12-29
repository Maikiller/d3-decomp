extern "C" bool sub_140118170(void *, unsigned char *, unsigned *, int);
extern "C" bool sub_140140f10(void **file, unsigned tag, unsigned char **pos, unsigned *h)
{
    while (sub_140118170(*file, *pos, h, 0x8)) {
        if (h[0] == tag)
            return true;
        if (h[0] == 0x48435450) {
            *pos += 0x10;
        } else {
            if (!h[1])
                break;
            *pos += h[1];
        }
    }
    return false;
}
