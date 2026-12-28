// sub_140b741d0 (31 bytes) flags: /O2 /TP /GS- /EHsc
void* a(void*); void b(void*);
void sub_140b741d0(void** s) noexcept { void* p = a(*s); if (p) b(p); }
