void sub_14020b7b0(void *);
void cleanup(void *);

extern "C" void sub_14020ba20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14020b7b0(p);
}
