// GERADO por tools/gen.py. NAO EDITAR.
// Incluído dentro de namespace d3priv::win (ver functions.cpp / teste).

    using t_igual_Fn = void (*)(float*, const float*);
    t_igual_Fn g_t_igual_orig = nullptr;
    Entry* g_t_igual_entry = nullptr;

    extern "C" void t_igual_detour(float* out, const float* a) {
        MarcaAtiva ativa("t_igual");
        Entry* e = g_t_igual_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_igual_orig) { g_t_igual_orig(out, a); return; }
        if (e && e->modo == Mode::comparar && g_t_igual_orig) {
            bool comparavel = true;
            if (!out || !a) comparavel = false;
            if (comparavel && sobrepoe(out, 16, a, 16) && !(out == a && 16 == 16)) comparavel = false;
            if (!comparavel) {
                e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);
                g_t_igual_orig(out, a); return;
            }
            float a_s[4]; std::memcpy(a_s, a, 16);
            float out_n[4]; std::memcpy(out_n, out, 16);
            float* out_our = out_n;
            if (out == a) out_our = a_s;
            d3priv::t_igual(out_our, a_s);
            g_t_igual_orig(out, a);
            bool dif = false;
            if (std::memcmp(out, out_our, 16) != 0) dif = true;
            if (dif) registra_dif(e, "t_igual");
            return;
        }
        d3priv::t_igual(out, a);
    }

    using t_difere_Fn = void (*)(float*, const float*);
    t_difere_Fn g_t_difere_orig = nullptr;
    Entry* g_t_difere_entry = nullptr;

    extern "C" void t_difere_detour(float* out, const float* a) {
        MarcaAtiva ativa("t_difere");
        Entry* e = g_t_difere_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_difere_orig) { g_t_difere_orig(out, a); return; }
        if (e && e->modo == Mode::comparar && g_t_difere_orig) {
            bool comparavel = true;
            if (!out || !a) comparavel = false;
            if (comparavel && sobrepoe(out, 16, a, 16) && !(out == a && 16 == 16)) comparavel = false;
            if (!comparavel) {
                e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);
                g_t_difere_orig(out, a); return;
            }
            float a_s[4]; std::memcpy(a_s, a, 16);
            float out_n[4]; std::memcpy(out_n, out, 16);
            float* out_our = out_n;
            if (out == a) out_our = a_s;
            d3priv::t_difere(out_our, a_s);
            g_t_difere_orig(out, a);
            bool dif = false;
            if (std::memcmp(out, out_our, 16) != 0) dif = true;
            if (dif) registra_dif(e, "t_difere");
            return;
        }
        d3priv::t_difere(out, a);
    }

    using t_grande_Fn = void (*)(float*, const float*);
    t_grande_Fn g_t_grande_orig = nullptr;
    Entry* g_t_grande_entry = nullptr;

    extern "C" void t_grande_detour(float* out, const float* a) {
        MarcaAtiva ativa("t_grande");
        Entry* e = g_t_grande_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_grande_orig) { g_t_grande_orig(out, a); return; }
        if (e && e->modo == Mode::comparar && g_t_grande_orig) {
            e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);  // saida > 4 KiB
            g_t_grande_orig(out, a); return;
        }
        d3priv::t_grande(out, a);
    }

    using t_parcial_Fn = void (*)(float*, const float*);
    t_parcial_Fn g_t_parcial_orig = nullptr;
    Entry* g_t_parcial_entry = nullptr;

    extern "C" void t_parcial_detour(float* out, const float* a) {
        MarcaAtiva ativa("t_parcial");
        Entry* e = g_t_parcial_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_parcial_orig) { g_t_parcial_orig(out, a); return; }
        if (e && e->modo == Mode::comparar && g_t_parcial_orig) {
            bool comparavel = true;
            if (!out || !a) comparavel = false;
            if (comparavel && sobrepoe(out, 16, a, 16) && !(out == a && 16 == 16)) comparavel = false;
            if (!comparavel) {
                e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);
                g_t_parcial_orig(out, a); return;
            }
            float a_s[4]; std::memcpy(a_s, a, 16);
            float out_n[4]; std::memcpy(out_n, out, 16);
            float* out_our = out_n;
            if (out == a) out_our = a_s;
            d3priv::t_parcial(out_our, a_s);
            g_t_parcial_orig(out, a);
            bool dif = false;
            if (std::memcmp(out, out_our, 16) != 0) dif = true;
            if (dif) registra_dif(e, "t_parcial");
            return;
        }
        d3priv::t_parcial(out, a);
    }

    using t_overlap_Fn = void (*)(float*, const float*);
    t_overlap_Fn g_t_overlap_orig = nullptr;
    Entry* g_t_overlap_entry = nullptr;

    extern "C" void t_overlap_detour(float* out, const float* a) {
        MarcaAtiva ativa("t_overlap");
        Entry* e = g_t_overlap_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_overlap_orig) { g_t_overlap_orig(out, a); return; }
        if (e && e->modo == Mode::comparar && g_t_overlap_orig) {
            bool comparavel = true;
            if (!out || !a) comparavel = false;
            if (comparavel && sobrepoe(out, 16, a, 16) && !(out == a && 16 == 16)) comparavel = false;
            if (!comparavel) {
                e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);
                g_t_overlap_orig(out, a); return;
            }
            float a_s[4]; std::memcpy(a_s, a, 16);
            float out_n[4]; std::memcpy(out_n, out, 16);
            float* out_our = out_n;
            if (out == a) out_our = a_s;
            d3priv::t_overlap(out_our, a_s);
            g_t_overlap_orig(out, a);
            bool dif = false;
            if (std::memcmp(out, out_our, 16) != 0) dif = true;
            if (dif) registra_dif(e, "t_overlap");
            return;
        }
        d3priv::t_overlap(out, a);
    }

    using t_nulo_Fn = void (*)(const float*, float*);
    t_nulo_Fn g_t_nulo_orig = nullptr;
    Entry* g_t_nulo_entry = nullptr;

    extern "C" void t_nulo_detour(const float* a, float* out) {
        MarcaAtiva ativa("t_nulo");
        Entry* e = g_t_nulo_entry;
        if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);
        if (e && e->modo == Mode::original && g_t_nulo_orig) { g_t_nulo_orig(a, out); return; }
        if (e && e->modo == Mode::comparar && g_t_nulo_orig) {
            bool comparavel = true;
            if (!a || !out) comparavel = false;
            if (comparavel && sobrepoe(a, 16, out, 16) && !(a == out && 16 == 16)) comparavel = false;
            if (!comparavel) {
                e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);
                g_t_nulo_orig(a, out); return;
            }
            float a_s[4]; std::memcpy(a_s, a, 16);
            float out_n[4]; std::memcpy(out_n, out, 16);
            float* out_our = out_n;
            if (out == a) out_our = a_s;
            d3priv::t_nulo(a_s, out_our);
            g_t_nulo_orig(a, out);
            bool dif = false;
            if (std::memcmp(out, out_our, 16) != 0) dif = true;
            if (dif) registra_dif(e, "t_nulo");
            return;
        }
        d3priv::t_nulo(a, out);
    }
