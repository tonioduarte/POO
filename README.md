# Sistema de Gerenciamento de Estúdio Musical

O projeto tem como objetivo modelar e gerenciar a infraestrutura técnica de canais e tomadas sonoras em um estúdio musical profissional. No contexto de gravação e mixagem, diferentes fontes sonoras — desde captações acústicas de voz e instrumentos percussivos até instrumentos virtuais gerados eletronicamente — precisam ser tratadas sob uma interface unificada, permitindo cálculo temporal, roteamento de sinal e equalização de ganho de forma consistente e segura.

A arquitetura orientada a objetos foi desenhada para representar fielmente o fluxo de trabalho de uma DAW (Digital Audio Workstation) e de uma mesa de som. As trilhas compartilham uma base polimórfica comum que impõe contratos estritos de ciclo de vida e propriedade exclusiva via `std::unique_ptr`, enquanto comportamentos específicos de sincronia temporal por clock MIDI são estendidos através de interfaces puras e herança múltipla sem estado. As tomadas de áudio cronológicas de uma sessão são protegidas por herança privada sobre contêineres padrão, assegurando que o histórico de takes não seja violado durante a produção musical.

## Tabela das Classes do Domínio

| Classe | Papel no Domínio do Estúdio | Forma de Herança | Requisito |
|---|---|---|---|
| `TrilhaAudio` | Abstração genérica de um canal ou trilha sonoplástica no estúdio | N/A (Base Abstrata com destrutor virtual e cópia deletada) | R5, R11 |
| `SincronizavelMidi` | Contrato operacional de sincronização com relógio MIDI e canal de dados | N/A (Interface Pura sem dados membros) | R6 |
| `TrilhaVoz` | Canal dedicado à captação vocal acústica com rastreamento estático de instâncias | Herança simples pública de `TrilhaAudio` (`final`) | R7, R13 |
| `TrilhaSintetizador` | Canal de sintetizador digital sincronizado a compassos e BPM | Herança múltipla pública de `TrilhaAudio` e `SincronizavelMidi` (`final`) | R7, R8 |
| `TrilhaBateria` | Canal de bateria acústica com configuração de kit microfonado | Herança simples pública de `TrilhaAudio` (`final`) | R7, R10 |
| `SessaoGravacao` | Coleção cronológica de takes e gravações brutas da sessão de estúdio | Herança privada de `std::vector<std::string>` expondo consultas via `using` | R9, R12 |

## Como Compilar e Rodar

O projeto utiliza **CMake 3.16+** com padrão **C++17** e inclui um **Makefile** que atende aos quatro alvos obrigatórios:

- **Compilar**:
  ```bash
  make
  ```
- **Compilar e executar a demonstração**:
  ```bash
  make roda
  ```
- **Executar a verificação do portão estrito (`-Werror`) e fechamento em zero**:
  ```bash
  make verifica
  ```
- **Limpar a pasta de compilação**:
  ```bash
  make limpa
  ```

## Saída do Programa (`make roda`)

```
=== 1. o acervo polimorfico ===
 Voz_Principal:
   [Trilha: Voz_Principal | Ganho: 0.000000 dB]
  -> Duracao Efetiva: 245.500000 s
  -> Detalhes: Gravacao vocal solo pelo intérprete: Elis Regina
 Synth_Moog:
   [Trilha: Synth_Moog | Ganho: -1.500000 dB]
  -> Duracao Efetiva: 128.000000 s
  -> Detalhes: Sintetizador digital [Sawtooth] sincronizado em 120 BPM no canal MIDI 1
 Bateria_Acustica:
   [Trilha: Bateria_Acustica | Ganho: 1.000000 dB]
  -> Duracao Efetiva: 245.500000 s
  -> Detalhes: Kit de bateria acustica com 5 pecas microfonadas

=== 2. os operadores ===
 [operator<< inicial]:
 [Trilha: Voz_Guia | Ganho: -3.000000 dB]
  -> Duracao Efetiva: 310.000000 s
  -> Detalhes: Gravacao vocal solo pelo intérprete: Milton Nascimento
 [apos operator+= (+4.5 dB)]:
 [Trilha: Voz_Guia | Ganho: 1.500000 dB]
  -> Duracao Efetiva: 310.000000 s
  -> Detalhes: Gravacao vocal solo pelo intérprete: Milton Nascimento
 Sessao "Producao_Clube_da_Esquina" com 2 takes gravados.
 Take inicial via operator[]: take_01_guia_violao.wav

=== 3. os contadores ===
 dentro do escopo: TrilhaVoz vivos=2 criados=4
 depois do escopo: TrilhaVoz vivos=0
vivos=0
```
