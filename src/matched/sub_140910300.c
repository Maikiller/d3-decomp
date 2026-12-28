void sub_14090fc00(void *);
void cleanup(void *);

extern "C" void sub_140910300(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090fc00(p);
}
