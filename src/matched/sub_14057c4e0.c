void sub_14057bb70(void *);
void cleanup(void *);

extern "C" void sub_14057c4e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14057bb70(p);
}
