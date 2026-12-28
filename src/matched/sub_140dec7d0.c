void sub_140edca30(void *);
void cleanup(void *);

extern "C" void sub_140dec7d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140edca30(p);
}
