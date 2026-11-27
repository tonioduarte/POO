#ifndef ESTUDIO_CONTRATO_HPP
#define ESTUDIO_CONTRATO_HPP

#include <type_traits>
#include <vector>
#include <string>

#include "estudio/trilha_audio.hpp"
#include "estudio/sincronizavel_midi.hpp"
#include "estudio/trilha_voz.hpp"
#include "estudio/trilha_sintetizador.hpp"
#include "estudio/trilha_bateria.hpp"
#include "estudio/sessao_gravacao.hpp"

// R14: Contrato estático com asserções em tempo de compilação
// Não contém classes nem funções, apenas static_asserts comprovando os requisitos de arquitetura.

// (a) Prova que a base TrilhaAudio é abstrata (R5)
static_assert(std::is_abstract_v<estudio::TrilhaAudio>,
              "Exigencia (a) violada: TrilhaAudio deve ser uma classe abstrata.");

// (b) Prova que a base TrilhaAudio tem destrutor virtual (R5)
static_assert(std::has_virtual_destructor_v<estudio::TrilhaAudio>,
              "Exigencia (b) violada: TrilhaAudio deve ter destrutor virtual.");

// (c) Prova que a base TrilhaAudio não é copiável por valor (R5)
static_assert(!std::is_copy_constructible_v<estudio::TrilhaAudio>,
              "Exigencia (c) violada: TrilhaAudio nao deve permitir copia por valor.");
static_assert(!std::is_copy_assignable_v<estudio::TrilhaAudio>,
              "Exigencia (c) violada: TrilhaAudio nao deve permitir atribuicao por copia.");

// (d) Prova que a interface pura SincronizavelMidi não tem dados membro (apenas vptr) (R6)
static_assert(sizeof(estudio::SincronizavelMidi) == sizeof(void*),
              "Exigencia (d) violada: SincronizavelMidi deve ser uma interface pura sem dados membros.");

// (e) Prova que as classes concretas não são abstratas e são final (R7)
static_assert(!std::is_abstract_v<estudio::TrilhaVoz>,
              "Exigencia (e) violada: TrilhaVoz nao deve ser abstrata.");
static_assert(std::is_final_v<estudio::TrilhaVoz>,
              "Exigencia (e) violada: TrilhaVoz deve ser marcada como final.");
static_assert(!std::is_abstract_v<estudio::TrilhaSintetizador>,
              "Exigencia (e) violada: TrilhaSintetizador nao deve ser abstrata.");
static_assert(std::is_final_v<estudio::TrilhaSintetizador>,
              "Exigencia (e) violada: TrilhaSintetizador deve ser marcada como final.");
static_assert(!std::is_abstract_v<estudio::TrilhaBateria>,
              "Exigencia (e) violada: TrilhaBateria nao deve ser abstrata.");
static_assert(std::is_final_v<estudio::TrilhaBateria>,
              "Exigencia (e) violada: TrilhaBateria deve ser marcada como final.");

// (f) Prova que a classe concreta converte para a base (herança pública de R7)
static_assert(std::is_convertible_v<estudio::TrilhaVoz*, estudio::TrilhaAudio*>,
              "Exigencia (f) violada: TrilhaVoz deve converter para TrilhaAudio (heranca publica).");
static_assert(std::is_convertible_v<estudio::TrilhaBateria*, estudio::TrilhaAudio*>,
              "Exigencia (f) violada: TrilhaBateria deve converter para TrilhaAudio (heranca publica).");

// (g) Prova que a classe de herança múltipla deriva das duas bases publicamente (R8)
static_assert(std::is_base_of_v<estudio::TrilhaAudio, estudio::TrilhaSintetizador>,
              "Exigencia (g) violada: TrilhaSintetizador deve derivar de TrilhaAudio.");
static_assert(std::is_base_of_v<estudio::SincronizavelMidi, estudio::TrilhaSintetizador>,
              "Exigencia (g) violada: TrilhaSintetizador deve derivar de SincronizavelMidi.");
static_assert(std::is_convertible_v<estudio::TrilhaSintetizador*, estudio::TrilhaAudio*>,
              "Exigencia (g) violada: TrilhaSintetizador deve converter publicamente para TrilhaAudio.");
static_assert(std::is_convertible_v<estudio::TrilhaSintetizador*, estudio::SincronizavelMidi*>,
              "Exigencia (g) violada: TrilhaSintetizador deve converter publicamente para SincronizavelMidi.");

// (h) Prova que a classe de R9 deriva privadamente do contêiner STL (deriva mas não converte)
static_assert(std::is_base_of_v<std::vector<std::string>, estudio::SessaoGravacao>,
              "Exigencia (h) violada: SessaoGravacao deve derivar de std::vector<std::string>.");
static_assert(!std::is_convertible_v<estudio::SessaoGravacao*, std::vector<std::string>*>,
              "Exigencia (h) violada: SessaoGravacao nao deve converter para std::vector (heranca privada).");

#endif // ESTUDIO_CONTRATO_HPP
