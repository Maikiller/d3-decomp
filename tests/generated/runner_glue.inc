// GERADO por tools/gen.py. NAO EDITAR. Incluído por tools/orig_runner.cpp.

// crc32: original em 0x140c24b70
static void roda_crc32(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = std::uint32_t (__attribute__((ms_abi)) *)(std::uint32_t, const void*, std::size_t);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x140c24b70ull));
    for (long i = 0; i < N; ++i) {
        const std::uint32_t a_crc = static_cast<std::uint32_t>(rng.g());
        const std::size_t a_tam = rng.tamanho();
        unsigned char a_dados[kMaxBytes]; rng.bytes(a_dados, a_tam);
        Res res;
        const std::uint32_t nret = d3priv::crc32_update(a_crc, a_dados, a_tam);
        const std::uint32_t oret = orig(a_crc, a_dados, a_tam);
        res.dif |= oret != nret;
        st.soma(res);
    }
}

// hash_nome: original em 0x14017da10
static void roda_hash_nome(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = std::uint32_t (__attribute__((ms_abi)) *)(const char*);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x14017da10ull));
    for (long i = 0; i < N; ++i) {
        char a_s[kMaxNome]; rng.nome(a_s);
        Res res;
        const std::uint32_t nret = d3priv::hash_nome(a_s);
        const std::uint32_t oret = orig(a_s);
        res.dif |= oret != nret;
        st.soma(res);
    }
}

// hash_nome_minusculo: original em 0x140189aa0
static void roda_hash_nome_minusculo(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = std::uint32_t (__attribute__((ms_abi)) *)(const char*);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x140189aa0ull));
    for (long i = 0; i < N; ++i) {
        char a_s[kMaxNome]; rng.nome(a_s);
        Res res;
        const std::uint32_t nret = d3priv::hash_nome_minusculo(a_s);
        const std::uint32_t oret = orig(a_s);
        res.dif |= oret != nret;
        st.soma(res);
    }
}

// quat_dot_sinal: original em 0x14018c1b0
static void roda_quat_dot_sinal(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = float (__attribute__((ms_abi)) *)(const float*, const float*, float*);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x14018c1b0ull));
    for (long i = 0; i < N; ++i) {
        alignas(16) float a_a[4]; rng.quat(a_a);
        alignas(16) float a_b[4]; rng.quat(a_b);
        alignas(16) float a_out_o[4], a_out_n[4];
        std::memset(a_out_o, 0xCD, sizeof a_out_o);
        std::memcpy(a_out_n, a_out_o, sizeof a_out_o);
        Res res;
        const float nret = d3priv::quat_dot_sinal(a_a, a_b, a_out_n);
        const float oret = orig(a_a, a_b, a_out_o);
        res.floats(&oret, &nret, 1);
        res.floats(a_out_o, a_out_n, 4);
        st.soma(res);
    }
}

// quat_nlerp: original em 0x14018c0d0
static void roda_quat_nlerp(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = void (__attribute__((ms_abi)) *)(const float*, const float*, float, float*);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x14018c0d0ull));
    for (long i = 0; i < N; ++i) {
        const float a_t = rng.escalar01();
        alignas(16) float a_a[4]; rng.quat(a_a);
        alignas(16) float a_b[4]; rng.quat(a_b);
        alignas(16) float a_out_o[4], a_out_n[4];
        std::memset(a_out_o, 0xCD, sizeof a_out_o);
        std::memcpy(a_out_n, a_out_o, sizeof a_out_o);
        Res res;
        d3priv::quat_nlerp(a_a, a_b, a_t, a_out_n);
        orig(a_a, a_b, a_t, a_out_o);
        res.floats(a_out_o, a_out_n, 4);
        st.soma(res);
    }
}

// matriz_para_quaternion: original em 0x14018ab00
static void roda_matriz_para_quaternion(const Arena& ar, Stats& st, long N, Rng& rng) {
    using Fn = void (__attribute__((ms_abi)) *)(float*, const float*);
    const auto orig = reinterpret_cast<Fn>(ar.at(0x14018ab00ull));
    for (long i = 0; i < N; ++i) {
        alignas(16) float a_out_o[4], a_out_n[4];
        std::memset(a_out_o, 0xCD, sizeof a_out_o);
        std::memcpy(a_out_n, a_out_o, sizeof a_out_o);
        alignas(16) float a_m[9]; rng.rotmat(a_m);
        Res res;
        d3priv::matriz_para_quaternion(a_out_n, a_m);
        orig(a_out_o, a_m);
        res.floats(a_out_o, a_out_n, 4);
        st.soma(res);
    }
}

static const Caso CASOS[] = {
    {"crc32", "bytes", &roda_crc32, false},
    {"hash_nome", "nome", &roda_hash_nome, false},
    {"hash_nome_minusculo", "nome", &roda_hash_nome_minusculo, false},
    {"quat_dot_sinal", "quat", &roda_quat_dot_sinal, true},
    {"quat_nlerp", "quat", &roda_quat_nlerp, true},
    {"matriz_para_quaternion", "rotmat", &roda_matriz_para_quaternion, true},
};
