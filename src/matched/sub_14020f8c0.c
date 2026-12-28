void sub_14017db80(void *);
void cleanup(void *);

extern "C" void sub_14020f8c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14017db80(p);
}
