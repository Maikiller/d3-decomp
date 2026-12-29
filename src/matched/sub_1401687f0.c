struct CSystemException { int ErrorCode; };
int sub_140169230(void *, void *, void *, void *, void *, void *);
int sub_1401687f0(void *p, void *a, void *b, void *c, void *d, void *e) {
    try {
        return sub_140169230(p, a, b, c, d, e);
    } catch (const CSystemException &x) {
        return x.ErrorCode;
    } catch (...) {
        return 0x80004005;
    }
}
