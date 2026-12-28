// sub_140c1ea00 (37 bytes) EXACT flags: /O2 /TP /GS- /EHa
struct T { void *p; ~T(); };
T f(void*const&s){ T t = { s }; return t; }
