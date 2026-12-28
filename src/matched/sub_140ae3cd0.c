void sub_14090dae0(void *);
void cleanup(void *);

extern "C" void sub_140ae3cd0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090dae0(p);
}
