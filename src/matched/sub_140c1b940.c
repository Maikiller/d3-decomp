typedef struct {
    char *data;
    unsigned __int64 size, offset;
    void *ctx;
} Buffer;
unsigned __int64 sub_140c1ba60(char *, unsigned __int64, void *, void *);
unsigned __int64 sub_140c1b940(Buffer *buf, void *arg) {
    unsigned __int64 left = buf->size > buf->offset ? buf->size - buf->offset : 0;
    unsigned __int64 count = sub_140c1ba60(buf->data + buf->offset, left, arg, buf->ctx);
    buf->offset += count;
    return count;
}
