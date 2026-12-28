int sub_140dc9cf0(unsigned int x)
{
    int n = 0;
    while (x) {
        n++;
        x >>= 1;
    }
    return n;
}
