void sub_14090a110(void *);
void cleanup(void *);

extern "C" void sub_14090a060(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090a110(p);
}
