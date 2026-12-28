// Funções de matemática de animação do Diablo III 2.8.0 x64, decompiladas.
//
// Proveniência (confirmado no REA, exe SHA 753d5f79...; prova final = modo
// comparar no jogo, pois o diferencial no Linux só testa o g++):
//   quat_dot_sinal        0x14018c1b0  (36? -> 180 B, 2 ramos)
//   quat_nlerp            0x14018c0d0  (215 B)
//   matriz_para_quaternion 0x14018ab00 (424 B, método de Shepperd, 4 ramos)
//
// Regras de fidelidade (do levantamento):
//   - acumula/opera em float; NÃO contrai em FMA (compilar com /fp:precise e
//     -ffp-contract=off) e ordem das somas idêntica à original.
//   - troca de sinal por bit (XOR 0x80000000), para o conteúdo do NaN bater.
//   - compara COMISS/JNC: NaN segue o caminho "não é maior-ou-igual"; -0.0 == 0.0.
//   - a ordem de escrita na saída é a da original (fidelidade de alias quando a
//     saída aponta para a mesma posição que uma entrada).

#ifndef D3PRIV_MATH_ANIM_HPP
#define D3PRIV_MATH_ANIM_HPP

namespace d3priv {

// 0x14018c1b0. a=rcx, b=rdx (quaternions de 4 floats), out=r8.
// Escreve em out o quaternion a com o sinal trocado em TODOS os 4 componentes
// se o produto escalar(a,b) < 0 ou NaN (caminho curto); senão copia a. Devolve
// o produto escalar já "positivo" (trocado de sinal no mesmo caso).
float quat_dot_sinal(const float* a, const float* b, float* out) noexcept;

// 0x14018c0d0. a=rcx, b=rdx, t=xmm2, out=r9. nlerp de quaternion:
// out = normaliza( a + (b-a)*t ) nos 4 componentes. Sem proteção para
// comprimento zero (1/sqrt direto). Grava out[0..2] antes de ler a[3]/b[3].
void quat_nlerp(const float* a, const float* b, float t, float* out) noexcept;

// 0x14018ab00. out=rcx, m=rdx (matriz no layout do jogo, offsets 0..0x20).
// Matriz -> quaternion normalizado (Shepperd: escolhe o maior entre traço e a
// diagonal m0/m4/m8 para estabilidade, 4 ramos). Escreve a saída no meio das
// leituras (ordem preservada).
void matriz_para_quaternion(float* out, const float* m) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MATH_ANIM_HPP
