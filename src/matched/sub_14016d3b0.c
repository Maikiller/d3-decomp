extern unsigned sub_tab[];
void sub_14016d3b0(void)
{
    int k;
    for (k = 8; k >= 0; k--) {
        unsigned hi = 1u << (9 - k);
        unsigned i = 1u << (8 - k);
        for (; i < hi; i++)
            sub_tab[i] = (((hi - i) << 6) >> (8 - k)) + (k << 6);
    }
}
