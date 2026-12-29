extern bool sub_140af7e90(void *, int *);
bool sub_140af7e60(void *p, int *out)
{
    int n;
    if (!sub_140af7e90(p, &n)) return false;
    *out = n;
    return true;
}
