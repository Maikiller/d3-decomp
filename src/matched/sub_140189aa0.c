int sub_140189aa0(const char *s)
{
    int h = 0;
    char c;
    while ((c = *s) != 0) {
        s++;
        h = h * 33 + (char)((unsigned char)(c - 'A') <= 25 ? c + 32 : c);
    }
    return h;
}
