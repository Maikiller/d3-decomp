void *sub_140178f50(void *, void **, int);
void sub_14017a620(void *, int);
bool sub_14017b120(char *o, void *p, int n)
{
    void *q = p;
    if (sub_140178f50(o + 0xa8, &q, 5) != p && n) sub_14017a620(o, n);
    return true;
}
