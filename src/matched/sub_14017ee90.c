unsigned sub_14017ee90(const unsigned char *s)
{
    unsigned h = 0;
    if (s) {
        while (*s) {
            h = (h << 8) | *s;
            s++;
        }
    }
    return h;
}
