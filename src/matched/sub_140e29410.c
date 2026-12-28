void sub_140e29320(void *);
void cleanup(void *);

extern "C" void sub_140e29410(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e29320(p);
}
