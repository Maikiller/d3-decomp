void sub_140c0ace0(void *);
void cleanup(void *);

extern "C" void sub_140c0ad20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140c0ace0(p);
}
