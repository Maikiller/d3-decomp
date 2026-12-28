struct B { ~B(); };   /* ~B = sub_1406fc290 */
struct D : B { __forceinline ~D() {} void *sub_1401b64d0(unsigned int flags); };
extern void sub_140175470(void *p, unsigned __int64 size);

void *D::sub_1401b64d0(unsigned int flags)
{
    this->~D();
    if (flags & 1)
        sub_140175470(this, 0xb8);
    return this;
}
