# Registro de Decisões de Projeto (DECISAO.md)

## 1. Por que a base é abstrata?
A classe base `TrilhaAudio` representa o conceito genérico de uma faixa sonoplástica dentro do estúdio. Operações fundamentais como calcular a duração efetiva em segundos ou obter descrições técnicas detalhadas dependem diretamente do meio físico ou digital da trilha (gravação vocal acústica, dados MIDI sintetizados ou captação de bateria). Não faz sentido haver uma implementação padrão na base, pois qualquer cálculo genérico inventaria valores incorretos para mídias essencialmente distintas. Se possuísse corpo padrão, subclasses poderiam herdá-lo por omissão, corrompendo a precisão da mixagem no estúdio.

## 2. Por que cada herança é da forma que é?
- **Pública**: Utilizada nas classes concretas para com a base `TrilhaAudio`, pois expressa a relação "é-um" do domínio (uma trilha vocal é uma trilha de áudio e pode ser tratada polimorficamente como tal).
- **Múltipla**: Aplicada na classe concreta `TrilhaSintetizador`, que herda publicamente de `TrilhaAudio` e da interface pura `SincronizavelMidi`. É uma herança múltipla segura porque a interface não possui dados membros nem estado, servindo estritamente como cumprimento de um contrato operacional.
- **Privada**: Aplicada na classe de coleção do domínio (`SessaoGravacao`), que herda privadamente de `std::vector`. O estúdio é implementado com a ajuda de um vetor dinâmico, mas uma sessão de gravação *não é* um vetor público: operações arbitrárias como `insert` ou `erase` em qualquer índice foram omitidas para impedir alterações desordenadas no arranjo da sessão. Apenas métodos de consulta segura e inspeção são reexpostos via `using`.

## 3. Quem é dono de quê?
A posse dos objetos de áudio no acervo polimórfico pertence exclusivamente ao contêiner gerenciador, expressa no tipo estático `std::unique_ptr<TrilhaAudio>`. Cada ponteiro exclusivo garante propriedade única e ciclo de vida determinístico. Quando o contêiner ou o escopo é destruído, os destrutores virtuais das subclasses são invocados automaticamente, sem vazamento de memória e sem necessidade de `delete` manual.

## 4. Por que cada operador é membro ou livre?
- O `operator<<` foi implementado como **função livre**, pois o operando do lado esquerdo é uma instância de `std::ostream`, classe pertencente à biblioteca padrão que não pode ser modificada para inclusão de novos métodos membros.
- O operador de atribuição cumulativa `operator+=` foi implementado como **função membro**, pois o operando à esquerda é o próprio objeto do estúdio que sofre mutação direta em seu estado interno (ajuste de ganho em decibéis), retornando referência a si mesmo conforme as convenções idiomáticas do C++.

---

## Registro de Uso de Ferramentas de IA
- **Assistente Utilizado**: Antigravity (Google DeepMind).
- **Finalidade**: Auxílio na estruturação modular do projeto em CMake, elaboração das asserções de tipos em C++17 e refinamento dos alvos do Makefile.
- **Observações e Correções**: Durante a modelagem inicial, garantiu-se que a interface pura não contivesse nenhum dado membro e que a herança privada de contêiner não permitisse conversão implícita para o tipo base do contêiner, reforçando a integridade do domínio musical e evitando acoplamentos espúrios.
