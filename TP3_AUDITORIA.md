# Auditoria do TP3 — Protection Vehicle System

Esta auditoria foi feita comparando o código do projeto com o enunciado do TP3.

## Q1 — Programação Genérica — 3,0 pts

| Critério | Situação |
|---|---|
| Template reutilizável com dois tipos | Implementado: `vehicle_registry<T>` e `calculate_total_protection_value<T>` usados com `CarVehicle` e `Motorcycle` |
| CRTP sem vtable | Implementado: `instance_counter<Derived>` |
| Concept declarado | Implementado: `calculable_vehicle` |
| Concept usado na assinatura | Implementado com `template <calculable_vehicle T>` |
| Violação do concept com erro claro | Implementado em `examples/concept_violation.cpp`; compilação foi verificada e falhou por violação explícita do concept |
| Ranges com pelo menos dois adaptadores | Implementado: `filter` + `transform` |
| README da programação genérica | Implementado |

## Q2 — Tratamento de Erros — 2,0 pts

| Critério | Situação |
|---|---|
| Hierarquia própria | Implementada: `domain_error` + três exceções específicas |
| `std::optional` | Implementado em `find_vehicle_by_plate()` |
| `std::variant` | Implementado em `vehicle_result` e tratado com `std::visit` |
| Demonstração no `main` | Implementada: exceções, optional encontrado/não encontrado e variant sucesso/erro |

## Q3 — STL e Concorrência — 3,0 pts

| Critério | Situação |
|---|---|
| Dois containers diferentes | Implementados: `std::map` e `std::set` |
| Três algoritmos + lambda com captura | Implementados: `sort`, `count_if`, `accumulate`, `transform`; `count_if` usa captura de `limit` |
| Operação independente paralelizada | Implementada com `std::async` por veículo |
| Estado compartilhado protegido | Implementado com `std::mutex` + `std::lock_guard` |
| `future::get()` | Implementado |
| ThreadSanitizer | Configurado no CMake e documentado; **execução final ainda precisa ser feita no ambiente de entrega** |

## Q4 — Serialização e SOLID — 2,0 pts

| Critério | Situação |
|---|---|
| JSON com `to_json/from_json` | Implementado para `vehicle_record` |
| `version` | Implementado no documento e no registro; versões incompatíveis são rejeitadas |
| `type` | Implementado para reconstrução de carro/motocicleta |
| DIP | `protection_application` depende de `vehicle_repository` por injeção no construtor |
| Produção + teste | `json_repository` + `memory_repository` |
| SOLID no README | Cinco princípios, refatoração SRP e ponto de extensão OCP documentados |

## Q5 — Catch2 — extra +1,0

Implementado:

- Catch2 v3.5.2 via `FetchContent`;
- `tests/test_tp3.cpp`;
- testes de template/concept, erros/optional, round-trip, JSON e DIP;
- integração com CTest via `catch_discover_tests`.

**Pendente de confirmação:** executar `ctest --output-on-failure` no ambiente que tenha acesso às dependências.

## Q6 — Qt — extra +2,0

Implementado:

- alvo `gui` com Qt6 Widgets;
- listagem, adição, remoção e cálculo;
- camada GUI chamando `protection_application`;
- Salvar/Carregar usando `json_repository`;
- configuração CMake com `find_package(Qt6 ... Widgets)`, `qt_standard_project_setup()` e `qt_add_executable()`.

**Pendente de confirmação:** execução da GUI e captura de screenshot real para o README. O enunciado exige esse screenshot.

## Verificações realizadas nesta revisão

- Compilação parcial dos componentes sem dependência externa de JSON: **OK**.
- Compilação proposital de `examples/concept_violation.cpp`: **falha conforme esperado**, com diagnóstico citando `calculable_vehicle`.
- Build completo via CMake: **não foi possível confirmar neste ambiente**, porque as dependências externas não puderam ser baixadas e Qt6 não está instalado aqui.

## Conclusão

Pela inspeção do código, os requisitos obrigatórios Q1–Q4 estão implementados. Não é correto afirmar que a nota de 10,0 está garantida sem executar o build completo, os testes e o ThreadSanitizer no ambiente final. Esses passos são a última verificação necessária.
