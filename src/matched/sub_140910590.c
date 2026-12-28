void sub_14090fef0(void *);
void cleanup(void *);

extern "C" void sub_140910590(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090fef0(p);
}
