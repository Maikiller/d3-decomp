void sub_140526470(void *);
void cleanup(void *);

extern "C" void sub_140526550(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140526470(p);
}
