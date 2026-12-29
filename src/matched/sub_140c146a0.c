typedef __int64 Handle;
void sub_140c14c40(Handle *);
Handle *sub_140c146a0(Handle *dst, Handle *src) {
    sub_140c14c40(dst);
    Handle value = *src;
    *src = -1;
    *dst = value;
    return dst;
}
