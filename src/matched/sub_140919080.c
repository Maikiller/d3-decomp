void sub_140918d90(void *);
void cleanup(void *);

extern "C" void sub_140919080(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140918d90(p);
}
