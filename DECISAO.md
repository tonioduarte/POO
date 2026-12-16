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

# Unidade III

## 5. Por que a sua classe virou um template?
Sem transformar `SessaoGravacao` no template `RegistroSessao<T>`, precisaríamos copiar a mesma classe de histórico protegido por herança privada para cada tipo de dado produzido durante uma sessão no estúdio: primeiro a classe original para listar nomes de takes (`std::string`), depois uma segunda cópia idêntica para registrar medições de pico de sinal em dBFS (`double`), e uma terceira cópia para eventos inteiros de andamento ou marcadores de compasso (`int`), alterando apenas o tipo armazenado e a formatação do resumo.

## 6. Qual a razão de domínio de cada restrição?
- **`!std::is_pointer_v<T>`**: Proíbe instanciar o histórico com ponteiros crus (como `TrilhaAudio*` ou `std::string*`), porque a sessão precisa deter seus registros por valor; se guardasse ponteiros, o histórico manteria referências pendentes assim que uma trilha ou buffer temporário fosse destruído fora da sessão.
- **`std::is_copy_constructible_v<T>`**: Exige que o tipo armazenado possa ser copiado (proibindo instanciar com `TrilhaVoz` ou `std::unique_ptr<TrilhaAudio>`), porque as trilhas físicas e os canais exclusivos da mesa são recursos únicos do estúdio que não podem ser replicados para dentro de um histórico cronológico consultado por cópia.

## 7. Por que cada operação de erro tem a forma que tem?
- **`std::optional<T>` (`RegistroSessao<T>::obterUltimoRegistro`)**: Quem chama pergunta qual foi o último registro gravado na sessão (take ou medição) e pode continuar normalmente caso a sessão recém-criada ainda não tenha registros; a ausência (`std::nullopt`) é resposta legítima do domínio, não falha.
- **`std::variant<ConfiguracaoCanal, MotivoRecusaCanal>` (`interpretarConfiguracaoCanal`)**: Quem chama precisa saber exatamente por que a configuração do canal foi recusada (`IdentificadorVazio`, `GanhoForaDaFaixa`, `TaxaAmostragemInvalida` ou `CanalMidiInvalido`) para escolher o próximo caminho na mesa — corrigir o ganho, ajustar a taxa de amostragem ou trocar o canal MIDI.
- **Exceção (`ErroConteudoCanal` em `exigirConfiguracaoCanal` e `ErroAcessoSessao` em `RegistroSessao<T>::obter`)**: Quem chama exige um canal configurado ou um índice de take existente como pré-condição para prosseguir e não possui caminho alternativo local se ela falhar; o desenrolar da pilha entrega a exceção já com os dados estruturados da falha (`motivo()`, `valorInformado()` ou `indiceSolicitado()`, `totalDisponivel()`).

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
`ContadorInstancias<T>` não é uma interface nem uma base polimórfica para ser usada por ponteiro de base (`ContadorInstancias*`), por isso não declara destrutor nem métodos virtuais — evitando pagar o custo de `vptr` em cada objeto de trilha e de despacho indireto em `vtable` apenas para contar instâncias. Seus construtores e destrutor são `protected` porque um contador avulso sem uma trilha concreta (`TrilhaVoz` ou `TrilhaBateria`) não representa nenhuma entidade do estúdio: apenas as subclasses concretas podem construí-lo e destruí-lo, impedindo instanciação isolada e `delete` pela base CRTP.

---

## O que o compilador disse

### Quebra 1 — Instanciação de `RegistroSessao<T>` com tipo proibido (`RegistroSessao<TrilhaVoz>`)
- **O que foi feito**: Adicionada temporariamente a linha `RegistroSessao<TrilhaVoz> sessaoProibida("Teste_Quebra_1");` em `src/main.cpp`.
- **Qual `static_assert` disparou**: O segundo `static_assert` (`std::is_copy_constructible_v<T>`), pois `TrilhaVoz` herda de `TrilhaAudio` com cópia deletada.
- **Mensagem real do compilador**:
```text
In file included from C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/contrato.hpp:12,
                 from C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\main.cpp:8:
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp: In instantiation of 'class estudio::RegistroSessao<estudio::TrilhaVoz>':
C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\main.cpp:62:49:   required from here
   62 |         RegistroSessao<TrilhaVoz> sessaoProibida("Teste_Quebra_1");
      |                                                 ^
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp:18:24: error: static assertion failed: RegistroSessao exige tipos copiaveis: o historico replica entradas por valor, proibindo trilhas fisicas unicas.
   18 |     static_assert(std::is_copy_constructible_v<T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp:18:24: note: 'std::is_copy_constructible_v<estudio::TrilhaVoz>' evaluates to false
```

### Quebra 2 — Troca de `if constexpr` por `if` comum em `RegistroSessao<T>::gerarResumo()`
- **O que foi feito**: Substituído temporariamente `if constexpr (std::is_arithmetic_v<T>)` por `if (std::is_arithmetic_v<T>)` em `include/estudio/sessao_gravacao.hpp`.
- **Para qual `T` cada ramo deixou de valer**:
  - O ramo aritmético (`static_cast<double>(entrada)`) deixou de valer para `T = std::string`, pois não há conversão de `std::string` para `double`.
  - O ramo textual (`entrada.size()` e operador ternário `this->empty() ? "(vazio)" : this->back()`) deixou de valer para `T = double`, pois `double` não possui o método `.size()` nem é compatível com `const char*` no operador ternário.
- **Mensagem real do compilador**:
```text
In file included from C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/contrato.hpp:12,
                 from C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\main.cpp:8:
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp: In instantiation of 'std::string estudio::RegistroSessao<T>::gerarResumo() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]':
C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\main.cpp:66:66:   required from here
   66 |         std::cout << " [T1 string] " << registroTakes.gerarResumo() << "\n";
      |                                         ~~~~~~~~~~~~~~~~~~~~~~~~~^~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp:56:38: error: invalid 'static_cast' from type 'const std::__cxx11::basic_string<char>' to type 'double'
   56 |                 const double valor = static_cast<double>(entrada);
      |                                      ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp: In instantiation of 'std::string estudio::RegistroSessao<T>::gerarResumo() const [with T = double; std::string = std::__cxx11::basic_string<char>]':
C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\main.cpp:73:67:   required from here
   73 |         std::cout << " [T1 double] " << medicoesPicoDb.gerarResumo() << "\n";
      |                                         ~~~~~~~~~~~~~~~~~~~~~~~~~~^~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp:69:44: error: request for member 'size' in 'entrada', which is of non-class type 'const double'
   69 |                 totalCaracteres += entrada.size();
      |                                    ~~~~~~~~^~~~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/include/estudio/sessao_gravacao.hpp:71:54: error: operands to '?:' have different types 'const char*' and '__gnu_cxx::__alloc_traits<std::allocator<double>, double>::value_type' {aka 'double'}
   71 |             const std::string ultimo = this->empty() ? "(vazio)" : this->back();
      |                                        ~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~
```

### Quebra 3 — Novo valor no `enum class MotivoRecusaCanal` sem tratamento no `switch`
- **O que foi feito**: Acrescentado temporariamente `FormatoArquivoInvalido` em `enum class MotivoRecusaCanal` sem adicionar um `case` correspondente no `switch (motivo)` de `descrever(...)`.
- **Mensagem real do compilador** (aviso `-Wswitch` promovido a erro pelo portão `[-Werror=switch]`):
```text
C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\configuracao_canal.cpp: In function 'std::string_view estudio::descrever(MotivoRecusaCanal)':
C:\Users\Anton\OneDrive\Documentos\programacao_UFPB\P3\ProgOrientadaObj\POO\src\configuracao_canal.cpp:8:12: error: enumeration value 'FormatoArquivoInvalido' not handled in switch [-Werror=switch]
    8 |     switch (motivo) {
      |            ^
cc1plus.exe: all warnings being treated as errors
```

---

## O que o compilador disse — Segundo front-end (Qt 6)

### Quebra 1 — Desligar o `AUTOMOC` no `CMakeLists.txt`
- **O que foi feito**: Removido temporariamente `set(CMAKE_AUTOMOC ON)` de dentro do bloco `if(ESTUDIO_COM_GUI)` no `CMakeLists.txt`, seguido de `make limpa` e `make`.
- **De que etapa vem a falha**: A compilação (`main_gui.cpp.obj` e `janela_estudio.cpp.obj`) passa sem erros; a falha ocorre na **ligação** (`ld.exe` ao gerar `estudio_gui.exe`), porque o `moc` não foi executado para gerar o arquivo com a implementação da tabela virtual prometida por `Q_OBJECT`.
- **Mensagem real do terminal**:
```text
[12/12] Linking CXX executable estudio_gui.exe
FAILED: [code=1] estudio_gui.exe
C:/msys64/ucrt64/bin/../lib/gcc/x86_64-w64-mingw32/16.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: CMakeFiles/estudio_gui.dir/src/gui/main_gui.cpp.obj:main_gui.cpp:(.rdata$.refptr._ZTV13JanelaEstudio[.refptr._ZTV13JanelaEstudio]+0x0): undefined reference to `vtable for JanelaEstudio'
collect2.exe: error: ld returned 1 exit status
ninja: build stopped: subcommand failed.
```

### Quebra 2 — Inverter a ordem das bases em `JanelaEstudio` (`ExibidorEstudio` antes de `QWidget`)
- **O que foi feito**: Alterada temporariamente a declaração em `src/gui/janela_estudio.hpp` para `class JanelaEstudio final : public estudio::ExibidorEstudio, public QWidget`.
- **Primeira mensagem (com o nome da interface `estudio::ExibidorEstudio`)**:
```text
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/build/estudio_gui_autogen/MXUWEOXILK/moc_janela_estudio.cpp:67:60: error: 'staticMetaObject' is not a member of 'estudio::ExibidorEstudio'
   67 |     QMetaObject::SuperData::link<estudio::ExibidorEstudio::staticMetaObject>(),
      |                                                            ^~~~~~~~~~~~~~~~
```

### Quebra 3 — Classe herdando de duas subclasses de `QObject` (`QWidget` e `QLabel`)
- **O que foi feito**: Criada temporariamente em `src/gui/janela_estudio.hpp` a classe `class JanelaDupla final : public QWidget, public QLabel { Q_OBJECT };`.
- **Mensagem do `moc` (`AutoMoc`)**:
```text
AutoMoc: C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/src/gui/janela_estudio.hpp:19:1: warning: Class JanelaDupla inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```
- **Mensagem do compilador (`c++.exe`)**:
```text
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/src/gui/janela_estudio.hpp:17:7: error: direct base 'QWidget' inaccessible in 'JanelaDupla' due to ambiguity [-Werror=inaccessible-base]
   17 | class JanelaDupla final : public QWidget, public QLabel {
      |       ^~~~~~~~~~~
C:/Users/Anton/OneDrive/Documentos/programacao_UFPB/P3/ProgOrientadaObj/POO/build/estudio_gui_autogen/MXUWEOXILK/moc_janela_estudio.cpp:66:45: error: 'QObject' is an ambiguous base of 'JanelaDupla'
   66 |     auto *_t = static_cast<JanelaDupla *>(_o);
      |                                             ^
```

---

# Unidade III — o segundo front-end

## 9. O que mudou de lugar no seu código para que a GUI fosse possível?
Na entrega anterior da Unidade III, a formatação do resultado da interpretação de canais (`ConfiguracaoCanal` / `MotivoRecusaCanal`) estava dentro de uma lambda local em `src/main.cpp`, acoplada ao front-end de terminal. Para que a janela Qt validasse e exibisse exatamente as mesmas respostas sem duplicar lógica de formatação, extraímos `formatarConfiguracaoCanal` e `formatarResultadoInterpretacao` de `src/main.cpp` para o núcleo em `include/estudio/configuracao_canal.hpp` e `src/configuracao_canal.cpp`, além de introduzir a interface pura `ExibidorEstudio` em `include/estudio/exibidor_estudio.hpp`, implementada tanto por `ExibidorTerminal` quanto por `JanelaEstudio`.

## 10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela está desligada?
A construção da GUI é controlada pela opção `ESTUDIO_COM_GUI` no `CMakeLists.txt` (padrão `ON`): para compilar com a GUI ligada executa-se `cmake -B build -DESTUDIO_COM_GUI=ON && cmake --build build` (gerando `estudio_app` e `estudio_gui`), e para desligá-la executa-se `cmake -B build -DESTUDIO_COM_GUI=OFF && cmake --build build` (gerando apenas `estudio_lib` e `estudio_app`). Como `find_package(Qt6 REQUIRED COMPONENTS Widgets)`, `set(CMAKE_AUTOMOC ON)` e a definição do alvo `estudio_gui` estão inteiramente dentro de `if(ESTUDIO_COM_GUI)`, quando a opção está em `OFF` o `find_package` do Qt nem sequer é chamado e o núcleo mais o terminal compilam normalmente mesmo sem o Qt instalado.

## 11. O Qt cria widgets com `new` e você não escreve `delete`. Isso contradiz o que você aprendeu sobre posse?
Não contradiz, porque a árvore de objetos do Qt é uma disciplina determinística de posse exclusiva assim como `std::unique_ptr` no núcleo: ao passar `this` como pai para `QLineEdit`, `QPushButton`, `QListWidget`, `QLabel` e layouts dentro de `JanelaEstudio`, a janela assume a posse de todos os widgets filhos e os destrói automaticamente ao ser destruída, sem `delete` manual. No nosso projeto, a fronteira entre as duas disciplinas fica em `JanelaEstudio`: do lado da GUI ela é dona dos widgets Qt, enquanto do lado do domínio ela possui a coleção `sessao_` (`RegistroSessao<std::string>`) e o acervo pertence a `std::unique_ptr<TrilhaAudio>`; a fronteira é o método `atualizarListaDaSessao()`, que apenas converte cada `std::string` de `sessao_[i]` para `QString` ao atualizar o `QListWidget`, sem transferir posse de nenhum objeto do núcleo.

## 12. O Qt proíbe duas bases `QObject` em vez de resolvê-las com herança virtual. Por quê?
Um `QObject` carrega identidade única no grafo de objetos da aplicação — nome (`objectName`), ponteiro para o pai, lista de filhos, conexões de sinais e slots e estado interno (`d_ptr`). Se uma classe derivasse de duas subclasses de `QObject` (como `QWidget` e `QLabel`), mesmo com herança virtual ou duplicação haveria conflito de identidade, hierarquia pai/filhos e despacho de sinais para um componente que deveria ser um único elemento na interface; por isso o Qt opta por proibir duas bases `QObject` tanto no `moc` quanto na compilação em vez de tentar resolver o diamante.

---

## Registro de Uso de Ferramentas de IA
- **Assistente Utilizado (Unidade II)**: Gemini.
- **Para quê (Unidade II)**: Planejamento da arquitetura, verificação do portão estrito de compilação C++17 com `-Werror` e estruturação das asserções estáticas de tipo via `<type_traits>` em `contrato.hpp`.
- **O que a IA errou (Unidade II)**: Na implementação inicial da classe de coleção `SessaoGravacao` (Etapa 4), a IA gerou uma chamada no método `obterTake(indice)` que utilizava a sintaxe `(*this)[indice]`. Como a própria classe declarava um `operator[]` membro que por sua vez delegava para `obterTake(indice)`, o código compilava perfeitamente no portão, mas causava uma recursão mútua infinita e estouro de pilha (*stack overflow*) em tempo de execução. O erro foi diagnosticado através de inspeção com GDB e corrigido alterando o acesso interno para invocar explicitamente o operador do contêiner base privado: `std::vector<std::string>::operator[](indice)`.
- **Assistente Utilizado (Unidade III)**: Gemini (Antigravity).
- **Para quê (Unidade III)**: Refatoração de `SessaoGravacao` para o template `RegistroSessao<T>` com `static_assert` e `if constexpr`, extração do contador CRTP `ContadorInstancias<T>`, criação da hierarquia de exceções e do par `interpretarConfiguracaoCanal`/`exigirConfiguracaoCanal`, separação do núcleo e da GUI Qt 6 (`JanelaEstudio`), além da execução e registro das quebras deliberadas.
- **O que a IA errou / ajustou (Unidade III)**: Na instalação inicial dos pacotes no MSYS2 UCRT64 sem atualização completa prévia (`pacman -Syu`), o `cmake.exe` instalado falhou ao iniciar com código `-1073741515` por ausência de `libz-1.dll`; o ambiente foi corrigido atualizando o sistema base do MSYS2 e instalando o grupo `mingw-w64-ucrt-x86_64-toolchain` completo junto ao `qt6-base`. Na janela Qt, também foi necessário converter o tamanho de `std::string_view` explicitamente para `qsizetype` em `QString::fromUtf8` para passar no portão `-Wconversion -Wsign-conversion -Werror`.
