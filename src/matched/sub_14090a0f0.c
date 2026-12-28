void sub_140909fe0(void *);
void cleanup(void *);

extern "C" void sub_14090a0f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140909fe0(p);
}
