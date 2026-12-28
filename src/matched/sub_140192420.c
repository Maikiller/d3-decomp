unsigned sub_140192420(const unsigned *k)
{
    unsigned v = *k;
    unsigned h = 0x811c9dc5;
    h = (h ^ (unsigned char)v) * 0x1000193;
    h = (h ^ (unsigned char)(v >> 8)) * 0x1000193;
    h = (h ^ (unsigned char)(v >> 16)) * 0x1000193;
    h = (h ^ (v >> 24)) * 0x1000193;
    return h;
}
