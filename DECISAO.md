# Registro de Decisões de Projeto (DECISAO.md)

## 1. Por que a base é abstrata?
A classe base `TrilhaAudio` representa a abstração geral de um canal de áudio da mesa de som do estúdio. Operações como `calcularDuracaoSegundos()` e `obterDescricaoTecnica()` não possuem sentido físico na base, pois a duração e a natureza de um áudio dependem estritamente da mídia de origem: em uma gravação vocal ou de bateria a duração decorre do tempo cronometrado do arquivo de amostragem, enquanto em um sintetizador a duração é calculada matematicamente a partir da quantidade de compassos musicais e do andamento em BPM. Se houvesse uma implementação padrão na base (como retornar zero ou uma duração arbitrária), uma subclasse nova que esquecesse de sobrescrever o método herdaria silenciosamente esse valor fictício, quebrando o alinhamento temporal e a mixagem geral de todas as faixas da música no estúdio.

## 2. Por que cada herança é da forma que é?
- **Herança Pública (`TrilhaVoz`, `TrilhaBateria` : public `TrilhaAudio`)**: Cada trilha concreta *é um* canal de áudio legítimo da mesa de mixagem, devendo poder ser manipulada de forma intercambiável e polimórfica pelo engenheiro de som através do ponteiro da base.
- **Herança Múltipla Pública (`TrilhaSintetizador` : public `TrilhaAudio`, public `SincronizavelMidi`)**: O sintetizador é um canal de áudio que adicionalmente cumpre o contrato de sincronização temporal com o relógio MIDI da sessão; essa herança múltipla é segura porque a interface pura não possui atributos nem estado interno, evitando ambiguidades estruturais.
- **Herança Privada (`SessaoGravacao` : private `std::vector<std::string>`)**: Uma sessão de gravação é *construída com* uma lista sequencial de takes, mas *não é* um vetor genérico exposto ao mundo externo; deixamos de expor intencionalmente métodos de inserção arbitrária (`insert`), deleção intermediária (`erase`) e remoção aleatória (`pop_back`), pois em uma sessão de estúdio os takes formam um registro histórico e cronológico imutável que jamais pode ter arquivos inseridos no meio ou removidos fora da ordem da produção musical. Reexpomos seletivamente via `using` apenas as consultas de tamanho (`size`) e estado vazio (`empty`).

## 3. Quem é dono de quê?
O acervo do estúdio (`std::vector<std::unique_ptr<TrilhaAudio>>`) detém a posse exclusiva e intransferível de cada objeto de trilha alocado na memória, o que está explicitamente registrado no tipo estático `std::unique_ptr<TrilhaAudio>`. A destruição de cada trilha é de responsabilidade única do contêiner `vector` no momento em que ele sai de escopo ou é limpo; graças ao destrutor virtual de `TrilhaAudio`, a desalocação invoca de forma determinística os destrutores especializados das classes filhas sem a necessidade de intervenção manual com `delete`.

## 4. Por que cada operador é membro ou livre?
- **`operator<<` (função livre)**: O operando do lado esquerdo é uma referência de `std::ostream&`, uma classe da biblioteca padrão do C++ cujo código-fonte não podemos alterar para adicionar métodos membros; por isso, a sobrecarga precisa ser uma função livre não-membro que recebe o fluxo à esquerda e a trilha à direita.
- **`operator+=` (função membro)**: O operando do lado esquerdo é a própria trilha do estúdio (`TrilhaAudio`), que sofre mutação direta em seu estado interno ao receber um acréscimo de ganho em decibéis (`ganhoDb_`), retornando uma referência a si mesma (`TrilhaAudio&`) para viabilizar encadeamento idiomático.
- **`operator[]` (função membro de `SessaoGravacao`)**: O operando do lado esquerdo é a própria instância da coleção da sessão, atuando como consulta direta e controlada ao take indexado sem expor os mecanismos internos da lista privada.

---

## Registro de Uso de Ferramentas de IA
- **Assistente Utilizado**: Gemini.
- **Para quê**: Planejamento da arquitetura, verificação do portão estrito de compilação C++17 com `-Werror` e estruturação das asserções estáticas de tipo via `<type_traits>` em `contrato.hpp`.
- **O que a IA errou**: Na implementação inicial da classe de coleção `SessaoGravacao` (Etapa 4), a IA gerou uma chamada no método `obterTake(indice)` que utilizava a sintaxe `(*this)[indice]`. Como a própria classe declarava um `operator[]` membro que por sua vez delegava para `obterTake(indice)`, o código compilava perfeitamente no portão, mas causava uma recursão mútua infinita e estouro de pilha (*stack overflow*) em tempo de execução. O erro foi diagnosticado através de inspeção com GDB e corrigido alterando o acesso interno para invocar explicitamente o operador do contêiner base privado: `std::vector<std::string>::operator[](indice)`.
