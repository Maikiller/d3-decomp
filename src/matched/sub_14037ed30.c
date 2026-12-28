struct B { ~B(); };   /* ~B = sub_14037e8b0 */
struct D : B { __forceinline ~D() {} void *sub_14037ed30(unsigned int flags); };
extern void sub_140175470(void *p, unsigned __int64 size);

void *D::sub_14037ed30(unsigned int flags)
{
    this->~D();
    if (flags & 1)
        sub_140175470(this, 0x278);
    return this;
}
