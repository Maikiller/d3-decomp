extern __int64 sub_140c42a10(void *, void *, __int64, __int64, int *);
extern void sub_140c431c0(void *, const char *, ...);
extern const char *sub_140c2d460(int);
int sub_140c65f50(char *conn, char *sx, void *data, int failcode, const char *what)
{
    int err;
    __int64 n = sub_140c42a10(*(void **)(conn + 0x8), data, *(__int64 *)(sx + 0x10), *(__int64 *)(sx + 0x8), &err);
    if (n <= 0) {
        if (err == 0x51)
            return 0;
        if (!err) {
            sub_140c431c0(data, "connection to proxy closed");
            return 0x3;
        }
        sub_140c431c0(data, "SOCKS4: Failed receiving %s: %s", what, sub_140c2d460(err));
        return failcode;
    }
    *(__int64 *)(sx + 0x8) -= n;
    *(__int64 *)(sx + 0x10) += n;
    return 0;
}
