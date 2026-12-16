#ifndef ESTUDIO_CONTRATO_HPP
#define ESTUDIO_CONTRATO_HPP

#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "estudio/configuracao_canal.hpp"
#include "estudio/contador_instancias.hpp"
#include "estudio/erros_estudio.hpp"
#include "estudio/exibidor_estudio.hpp"
#include "estudio/sessao_gravacao.hpp"
#include "estudio/sincronizavel_midi.hpp"
#include "estudio/trilha_audio.hpp"
#include "estudio/trilha_bateria.hpp"
#include "estudio/trilha_sintetizador.hpp"
#include "estudio/trilha_voz.hpp"

static_assert(std::is_abstract_v<estudio::TrilhaAudio>,
              "Exigencia (a) violada: TrilhaAudio deve ser uma classe abstrata.");

static_assert(std::has_virtual_destructor_v<estudio::TrilhaAudio>,
              "Exigencia (b) violada: TrilhaAudio deve ter destrutor virtual.");

static_assert(!std::is_copy_constructible_v<estudio::TrilhaAudio>,
              "Exigencia (c) violada: TrilhaAudio nao deve permitir copia por valor.");
static_assert(!std::is_copy_assignable_v<estudio::TrilhaAudio>,
              "Exigencia (c) violada: TrilhaAudio nao deve permitir atribuicao por copia.");

static_assert(sizeof(estudio::SincronizavelMidi) == sizeof(void*),
              "Exigencia (d) violada: SincronizavelMidi deve ser uma interface pura sem dados membros.");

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

static_assert(std::is_convertible_v<estudio::TrilhaVoz*, estudio::TrilhaAudio*>,
              "Exigencia (f) violada: TrilhaVoz deve converter para TrilhaAudio (heranca publica).");
static_assert(std::is_convertible_v<estudio::TrilhaBateria*, estudio::TrilhaAudio*>,
              "Exigencia (f) violada: TrilhaBateria deve converter para TrilhaAudio (heranca publica).");

static_assert(std::is_base_of_v<estudio::TrilhaAudio, estudio::TrilhaSintetizador>,
              "Exigencia (g) violada: TrilhaSintetizador deve derivar de TrilhaAudio.");
static_assert(std::is_base_of_v<estudio::SincronizavelMidi, estudio::TrilhaSintetizador>,
              "Exigencia (g) violada: TrilhaSintetizador deve derivar de SincronizavelMidi.");
static_assert(std::is_convertible_v<estudio::TrilhaSintetizador*, estudio::TrilhaAudio*>,
              "Exigencia (g) violada: TrilhaSintetizador deve converter publicamente para TrilhaAudio.");
static_assert(std::is_convertible_v<estudio::TrilhaSintetizador*, estudio::SincronizavelMidi*>,
              "Exigencia (g) violada: TrilhaSintetizador deve converter publicamente para SincronizavelMidi.");

static_assert(std::is_base_of_v<std::vector<std::string>, estudio::SessaoGravacao>,
              "Exigencia (h) violada: SessaoGravacao deve derivar de std::vector<std::string>.");
static_assert(!std::is_convertible_v<estudio::SessaoGravacao*, std::vector<std::string>*>,
              "Exigencia (h) violada: SessaoGravacao nao deve converter para std::vector (heranca privada).");

static_assert(!std::is_same_v<estudio::RegistroSessao<std::string>, estudio::RegistroSessao<double>>,
              "T1 violado: instanciacoes com T distintos devem gerar tipos distintos.");
static_assert(!std::is_convertible_v<estudio::RegistroSessao<std::string>*, estudio::RegistroSessao<double>*>,
              "T1 violado: instanciacoes distintas do template nao devem converter entre si.");

static_assert(std::is_base_of_v<estudio::ContadorInstancias<estudio::TrilhaVoz>, estudio::TrilhaVoz>,
              "T4 violado: TrilhaVoz deve herdar de ContadorInstancias<TrilhaVoz>.");
static_assert(std::is_base_of_v<estudio::ContadorInstancias<estudio::TrilhaBateria>, estudio::TrilhaBateria>,
              "T4 violado: TrilhaBateria deve herdar de ContadorInstancias<TrilhaBateria>.");
static_assert(!std::has_virtual_destructor_v<estudio::ContadorInstancias<estudio::TrilhaVoz>>,
              "T4 violado: base CRTP nao deve possuir destrutor virtual.");
static_assert(!std::is_default_constructible_v<estudio::ContadorInstancias<estudio::TrilhaVoz>>,
              "T4 violado: construtor da base CRTP deve ser protegido.");

static_assert(std::is_base_of_v<std::runtime_error, estudio::ErroEstudio>,
              "E1 violado: ErroEstudio deve derivar de std::runtime_error.");
static_assert(std::is_base_of_v<estudio::ErroEstudio, estudio::ErroConteudoCanal>,
              "E1 violado: ErroConteudoCanal deve derivar de ErroEstudio.");
static_assert(std::is_base_of_v<estudio::ErroEstudio, estudio::ErroAcessoSessao>,
              "E1 violado: ErroAcessoSessao deve derivar de ErroEstudio.");
static_assert(std::is_nothrow_copy_constructible_v<estudio::ErroConteudoCanal>,
              "E1 violado: ErroConteudoCanal nao deve possuir membros que lancem na copia.");
static_assert(std::is_nothrow_copy_constructible_v<estudio::ErroAcessoSessao>,
              "E1 violado: ErroAcessoSessao nao deve possuir membros que lancem na copia.");

static_assert(std::is_abstract_v<estudio::ExibidorEstudio>,
              "C4 violado: ExibidorEstudio deve ser interface abstrata.");
static_assert(sizeof(estudio::ExibidorEstudio) == sizeof(void*),
              "C4 violado: ExibidorEstudio nao deve possuir dados membros.");

#endif
