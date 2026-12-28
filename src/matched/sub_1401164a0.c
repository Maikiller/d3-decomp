typedef void (*Callback)(void *, unsigned __int64, unsigned __int64, unsigned __int64);
void f(unsigned __int64 *a, unsigned __int64 offset, unsigned __int64 n) {
    unsigned __int64 end = offset + n;
    unsigned __int64 used = a[0];
    if (end > used) {
        void **obj = (void **)a[4];
        ((Callback *)*obj)[2](obj, used, a[1] + used, n + (offset - used));
        a[0] = end;
    }
}
