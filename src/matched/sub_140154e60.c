struct Stream { char *buffer; unsigned offset; };
extern "C" void *memcpy(void *, const void *, unsigned __int64);
int f(Stream *a, void *b, unsigned n) {
    memcpy(a->buffer + a->offset, b, n);
    a->offset += n;
    return 0;
}
