# Sistema de Gerenciamento de Estúdio Musical

Este projeto implementa um modelo orientado a objetos em C++17 para a gestão de recursos de áudio, sessões e faixas sonoras em um estúdio de gravação musical. O sistema organiza faixas de áudio analógicas, acústicas e sintetizadas, estabelecendo contratos claros para processamento e sincronização temporal.

A arquitetura foi concebida para atender rigorosamente às boas práticas de POO, separando contratos abstratos de implementações concretas, prevenindo vazamentos de recursos por meio de gerenciamento estrito de posse (`std::unique_ptr`) e garantindo a integridade dos tipos através de asserções estáticas em tempo de compilação.

## Estrutura do Projeto

- `include/estudio/`: Cabeçalhos das classes e contratos estáticos.
- `src/`: Implementações dos métodos e ponto de entrada (`main.cpp`).
- `CMakeLists.txt`: Configuração do build com CMake 3.16+.
- `Makefile`: Interface simplificada de compilação e verificação.
- `DECISAO.md`: Justificativas arquiteturais e documentação de decisões.

## Compilação e Execução

Para compilar o projeto:
```bash
make
```

Para executar a demonstração:
```bash
make roda
```

Para executar a verificação do portão estrito (`-Werror`) e contadores:
```bash
make verifica
```

Para limpar os artefatos de compilação:
```bash
make limpa
```
