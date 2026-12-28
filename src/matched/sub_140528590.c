void sub_140528350(void *);
void cleanup(void *);

extern "C" void sub_140528590(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140528350(p);
}
