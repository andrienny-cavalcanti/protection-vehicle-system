# 🚗 Protection Vehicle System

Sistema de gerenciamento de proteção veicular desenvolvido em **C++20** para a disciplina de **Programação Orientada a Objetos (POO)**.

O projeto evoluiu ao longo das etapas práticas da disciplina, incorporando conceitos de Programação Orientada a Objetos, programação genérica, tratamento de erros, STL, concorrência, persistência de dados e padrões de projeto.

---

## 👩‍💻 Autora

**Nome:** ANDRIENNY CAROLAYNE
**Matrícula:** 20230103196
**Disciplina:** Programação Orientada a Objetos (POO)

---

# 🎯 Objetivo do Projeto

O **Protection Vehicle System** simula um sistema de gerenciamento de proteção veicular.

O sistema permite representar diferentes tipos de veículos, calcular seus valores de proteção, realizar inspeções, pesquisar veículos, armazenar informações em memória ou em arquivo JSON e executar operações utilizando recursos modernos da linguagem C++.

O projeto foi desenvolvido inicialmente com os conceitos fundamentais de POO e posteriormente evoluído para atender aos requisitos das etapas seguintes da disciplina.

---

# 🏗️ Arquitetura do Sistema

A aplicação utiliza uma arquitetura organizada em diferentes responsabilidades:

```text
Protection Vehicle System
│
├── Domain
│   ├── Vehicle
│   ├── CarVehicle
│   ├── Motorcycle
│   ├── Member
│   ├── ProtectionPlan
│   ├── ProtectionContract
│   └── Claim
│
├── Generic Programming
│   ├── vehicle_registry
│   ├── instance_counter
│   ├── vehicle_algorithms
│   ├── vehicle_search
│   ├── vehicle_result
│   ├── vehicle_collections
│   ├── vehicle_statistics
│   └── vehicle_parallel
│
├── Error Handling
│   └── domain_errors
│
├── Repositories
│   ├── vehicle_repository
│   ├── memory_repository
│   ├── json_repository
│   ├── vehicle_factory
│   ├── vehicle_record
│   └── vehicle_record_json
│
├── Application
│   └── protection_application
│
└── Interfaces
    └── Inspectable
```

---

# 📁 Estrutura do Projeto

```text
Protection-Vehicle-System/
│
├── CMakeLists.txt
├── README.md
├── vehicles.json
│
└── src/
    │
    ├── main.cpp
    │
    ├── member.hpp
    ├── member.cpp
    │
    ├── vehicle.hpp
    ├── vehicle.cpp
    │
    ├── car_vehicle.hpp
    ├── car_vehicle.cpp
    │
    ├── motorcycle.hpp
    ├── motorcycle.cpp
    │
    ├── protection_plan.hpp
    ├── protection_plan.cpp
    │
    ├── protection_contract.hpp
    ├── protection_contract.cpp
    │
    ├── claim.hpp
    ├── claim.cpp
    │
    ├── interfaces/
    │   └── inspectable.hpp
    │
    ├── errors/
    │   └── domain_errors.hpp
    │
    ├── generic/
    │   ├── instance_counter.hpp
    │   ├── vehicle_algorithms.hpp
    │   ├── vehicle_collections.hpp
    │   ├── vehicle_parallel.hpp
    │   ├── vehicle_registry.hpp
    │   ├── vehicle_result.hpp
    │   ├── vehicle_result_handler.hpp
    │   ├── vehicle_result_printer.hpp
    │   ├── vehicle_search.hpp
    │   └── vehicle_statistics.hpp
    │
    ├── repositories/
    │   ├── vehicle_repository.hpp
    │   ├── memory_repository.hpp
    │   ├── memory_repository.cpp
    │   ├── json_repository.hpp
    │   ├── json_repository.cpp
    │   ├── vehicle_factory.hpp
    │   ├── vehicle_record.hpp
    │   └── vehicle_record_json.hpp
    │
    └── application/
        ├── protection_application.hpp
        └── protection_application.cpp
```

---

# 🚘 Modelo de Veículos

## Vehicle

`Vehicle` é a classe abstrata base do sistema.

Ela contém informações comuns aos veículos:

* placa;
* modelo;
* ano.

A classe define comportamentos que devem ser implementados pelas classes derivadas.

```cpp
virtual double calculate_protection_value() const = 0;
```

Por ser abstrata, `Vehicle` não pode ser instanciada diretamente.

Também possui destrutor virtual, garantindo a destruição correta dos objetos derivados quando utilizados através de ponteiros para a classe base.

---

## CarVehicle

Representa um automóvel.

Possui:

* quantidade de portas;
* cálculo próprio do valor de proteção;
* apresentação das informações;
* inspeção.

A classe utiliza herança múltipla:

```cpp
class CarVehicle
    : public Vehicle,
      public Inspectable
```

---

## Motorcycle

Representa uma motocicleta.

Possui:

* cilindrada;
* cálculo próprio do valor de proteção;
* apresentação das informações.

A classe utiliza:

```cpp
class Motorcycle final : public Vehicle
```

O modificador `final` impede que outras classes herdem de `Motorcycle`.

---

# 🔎 Interface Inspectable

A interface `Inspectable` define um comportamento de inspeção.

```cpp
class Inspectable {
public:
    virtual void inspect() const = 0;
    virtual ~Inspectable() = default;
};
```

`CarVehicle` implementa essa interface.

A aplicação demonstra o uso da interface através de uma função que recebe uma referência para `Inspectable`.

---

# 🧬 Conceitos de POO

O projeto demonstra diversos conceitos de Programação Orientada a Objetos.

## Encapsulamento

Os atributos das classes são privados ou protegidos e o acesso é realizado através de métodos públicos.

## Abstração

`Vehicle` representa uma abstração comum para os diferentes tipos de veículos.

## Herança

`CarVehicle` e `Motorcycle` herdam de `Vehicle`.

## Polimorfismo

Diferentes tipos de veículos são armazenados através de:

```cpp
std::unique_ptr<Vehicle>
```

Isso permite que objetos de classes diferentes sejam tratados através da classe base.

## Interface

`Inspectable` define um contrato de comportamento que pode ser implementado por classes concretas.

## Herança múltipla

`CarVehicle` herda de:

```text
Vehicle
Inspectable
```

## Smart Pointers

O projeto utiliza:

```cpp
std::unique_ptr
std::shared_ptr
```

para gerenciamento automático de memória.

---

# 🧩 TP3 — Programação Genérica

A etapa TP3 adicionou recursos modernos de C++20 ao sistema.

## Templates

O projeto possui estruturas genéricas que podem trabalhar com diferentes tipos de veículos.

Um exemplo é o registro genérico de veículos:

```cpp
vehicle_registry<T>
```

A mesma estrutura pode ser utilizada para diferentes tipos derivados.

---

## CRTP

O projeto utiliza o padrão **Curiously Recurring Template Pattern (CRTP)** para realizar contagem de instâncias de tipos derivados.

A execução demonstra, por exemplo:

```text
CRTP instance counters:
CarVehicle alive: 3
Motorcycle alive: 2
```

Isso demonstra o acompanhamento do número de objetos vivos de cada tipo.

---

## Concepts

O projeto utiliza **C++20 Concepts** para restringir templates a tipos que possuem os comportamentos necessários.

Um exemplo é o conceito de veículo calculável, que exige a existência de:

```cpp
calculate_protection_value()
```

Isso permite detectar incompatibilidades de tipos durante a compilação.

---

## Demonstração de violação do Concept

O projeto também possui um exemplo separado em `examples/concept_violation.cpp`.
Esse arquivo tenta instanciar `calculate_total_protection_value()` com `int`, que não possui `calculate_protection_value()`.

A compilação proposital desse arquivo deve falhar com uma mensagem indicando que `int` não satisfaz o Concept `calculable_vehicle`, demonstrando uma falha de compilação clara e relacionada à restrição declarada.

Exemplo:

```bash
g++ -std=c++20 -Isrc examples/concept_violation.cpp -o build/concept_violation
```

O erro de compilação é esperado nesse comando. O exemplo não faz parte do executável principal.

---

## Ranges

O projeto também utiliza operações de `std::ranges` para construir pipelines de processamento.

Um exemplo demonstrado na execução é:

```text
Ranges pipeline (filter | transform):

- Volkswagen T-Cross
- Toyota Corolla
- Honda CB 500
```

O processamento pode combinar operações de:

* filtro;
* transformação;
* iteração.

Também é apresentado um equivalente utilizando um loop tradicional para comparação.

---

# ⚠️ TP3 — Tratamento de Erros

O sistema utiliza diferentes mecanismos modernos para representar situações de sucesso e erro.

## std::optional

Utilizado quando uma busca pode ou não encontrar um veículo.

Exemplo:

```text
Optional - vehicle found:
Plate: ABC-1234
Model: Volkswagen T-Cross
Year: 2024
```

Quando o veículo não existe:

```text
Optional - vehicle not found:
No vehicle found for plate ZZZ-9999.
```

Assim, a ausência de resultado pode ser representada sem utilizar ponteiros nulos.

---

## std::variant

O projeto também utiliza `std::variant` para representar diferentes resultados possíveis de uma operação.

Exemplo de sucesso:

```text
Variant - successful search:

Vehicle found successfully.
Plate: XYZ-5678
Model: Honda CB 500
Year: 2023
Type: Motorcycle
Cylinder capacity: 500 cc
Protection value: R$ 225
```

Exemplo de erro:

```text
Variant - failed search:

Search error: Vehicle with plate 'NOT-FOUND' was not found.
```

---

## Hierarquia de Exceções

O projeto possui uma hierarquia própria de exceções de domínio, com a base `domain_error` e exceções específicas como `invalid_vehicle_error`, `vehicle_not_found_error` e `invalid_contract_error`.

As exceções específicas são lançadas em condições reais: dados inválidos de veículo geram `invalid_vehicle_error`, enquanto a operação `require_vehicle_by_plate()` gera `vehicle_not_found_error` quando a placa não existe.

Exemplo:

```text
Exception hierarchy:
Caught by domain_error: Vehicle plate cannot be empty.
Caught missing vehicle by domain_error: Vehicle with plate 'ZZZ-9999' was not found.
```

O `main.cpp` captura as exceções específicas pela classe base `domain_error`, demonstrando polimorfismo também no tratamento de erros.

---

# 🧮 TP3 — STL

A Standard Template Library é utilizada em diferentes partes do sistema.

## std::map

Utilizado para criar um índice de veículos pela placa:

```text
Vehicle index using std::map:

ABC-1234 -> Volkswagen T-Cross
DEF-5678 -> Toyota Corolla
XYZ-5678 -> Honda CB 500
```

---

## std::set

Utilizado para armazenar placas únicas:

```text
Unique plates using std::set:

ABC-1234
DEF-5678
XYZ-5678
```

O `std::set` garante que não existam elementos duplicados.

---

## Ordenação

Os veículos podem ser ordenados de acordo com o valor de proteção:

```text
Vehicles sorted by protection value:

Honda CB 500 -> R$ 225
Toyota Corolla -> R$ 190
Volkswagen T-Cross -> R$ 170
```

---

## std::transform

O projeto utiliza `std::transform` para extrair informações dos veículos.

Resultado demonstrado:

```text
Models extracted using transform:

- Volkswagen T-Cross
- Toyota Corolla
- Honda CB 500
```

---

## Estatísticas

Também são calculadas estatísticas sobre os veículos.

Exemplo:

```text
Vehicles above R$ 180: 2
Total protection value: R$ 585
```

---

# 🧵 Concorrência

O projeto demonstra processamento concorrente utilizando `std::async` e `std::future`.

Os valores de proteção de cada veículo podem ser calculados independentemente, pois o cálculo de um veículo não depende do resultado de outro.

O resultado agregado é um estado compartilhado entre as tarefas. Por isso, a implementação utiliza `std::mutex` e `std::lock_guard<std::mutex>` para proteger a atualização de `total_value` e `processed_count`.

O `future.get()` é utilizado para aguardar todas as tarefas e coletar suas exceções, garantindo que nenhuma tarefa permaneça em execução antes do retorno da função.

Resultado esperado:

```text
Parallel calculation:
Processed vehicles: 3
Total calculated value: R$ 585
```

## ThreadSanitizer

O CMake possui a opção `ENABLE_THREAD_SANITIZER` para executar a aplicação com ThreadSanitizer:

```bash
cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DENABLE_THREAD_SANITIZER=ON
cmake --build build-tsan
./build-tsan/protection_vehicle_system
```

O teste é considerado limpo quando não houver mensagens de `WARNING: ThreadSanitizer: data race`.

---

# 🗄️ Repository Pattern

O projeto utiliza o padrão **Repository** para separar a lógica da aplicação da forma como os dados são armazenados.

A interface principal é:

```text
vehicle_repository
```

Ela permite trabalhar com diferentes formas de persistência.

Foram implementadas:

```text
memory_repository
json_repository
```

---

# 💾 Memory Repository

O `memory_repository` mantém os veículos em memória.

Essa implementação é útil para demonstrar que a aplicação não precisa conhecer os detalhes de armazenamento.

A aplicação trabalha através da abstração do repositório.

---

# 📄 JSON Repository

O `json_repository` permite persistir os veículos em um arquivo JSON.

O projeto utiliza a biblioteca:

```text
nlohmann/json
```

O arquivo gerado é:

```text
vehicles.json
```

Exemplo da estrutura:

```json
{
    "version": 1,
    "vehicles": [
        {
            "plate": "ABC-1234",
            "model": "Volkswagen T-Cross",
            "year": 2024,
            "type": "car",
            "doors": 4,
            "cylinder_capacity": 0,
            "version": 1
        }
    ]
}
```

A aplicação demonstra tanto o salvamento quanto o carregamento dos veículos.

---

# 🏭 Factory

O projeto utiliza uma `vehicle_factory` para criar objetos concretos a partir dos dados persistidos.

Isso permite que o repositório JSON reconstrua corretamente:

```text
CarVehicle
Motorcycle
```

sem precisar espalhar a lógica de criação pela aplicação.

---

# 🧱 Camada de Aplicação

A classe:

```text
protection_application
```

funciona como uma camada de aplicação entre o programa principal e o repositório.

Ela recebe uma referência para:

```cpp
vehicle_repository
```

e realiza operações como:

```cpp
save_vehicles()
load_vehicles()
```

Dessa forma, a aplicação depende da abstração do repositório e não de uma implementação específica.

---

# 🔌 Inversão de Dependência

A classe `protection_application` recebe o repositório através do construtor:

```cpp
explicit protection_application(
    vehicle_repository& repository
);
```

Isso permite utilizar diferentes implementações:

```text
protection_application
        |
        v
vehicle_repository
        ^
        |
   +----+----+
   |         |
Memory     JSON
Repository Repository
```

Assim, a camada de aplicação não fica diretamente acoplada ao armazenamento em memória ou ao arquivo JSON.

---

# 🧪 Demonstração do Sistema

A execução atual do programa demonstra quatro grandes grupos de funcionalidades:

```text
========================================
Q1 - PROGRAMACAO GENERICA
========================================

Q2 - TRATAMENTO DE ERROS
========================================

Q3 - STL E CONCORRENCIA
========================================

INTERFACE INSPECTABLE

========================================
Q4 - MEMORY REPOSITORY
========================================

========================================
Q4 - JSON REPOSITORY
```

---

# 📊 Dados utilizados na demonstração

O sistema trabalha com três veículos principais:

| Tipo  | Modelo             | Placa    |  Ano | Valor de proteção |
| ----- | ------------------ | -------- | ---: | ----------------: |
| Carro | Volkswagen T-Cross | ABC-1234 | 2024 |            R$ 170 |
| Carro | Toyota Corolla     | DEF-5678 | 2022 |            R$ 190 |
| Moto  | Honda CB 500       | XYZ-5678 | 2023 |            R$ 225 |

O valor total calculado é:

```text
R$ 585
```

---

# 🛠️ Tecnologias Utilizadas

* **C++20**
* **CMake**
* **MSYS2 UCRT64**
* **GNU G++**
* **nlohmann/json**
* **STL**
* **Git**
* **GitHub**
* **Catch2 v3.5.2**
* **Qt 6 Widgets (opcional)**
* **Programação Orientada a Objetos**

---

# ⚙️ Requisitos

Para compilar o projeto, é necessário possuir:

* CMake;
* compilador C++ compatível com C++20;
* MinGW/MSYS2;
* `mingw32-make`.

O projeto utiliza `FetchContent` do CMake para obter automaticamente a biblioteca `nlohmann/json`.

---

# 🔨 Compilação

Abra o terminal na pasta raiz do projeto.

No Windows utilizando MSYS2 UCRT64:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
```

Verifique o compilador:

```powershell
g++ --version
```

Verifique o Make:

```powershell
mingw32-make --version
```

Configure o projeto:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
```

Compile:

```powershell
cmake --build build
```

---

# ▶️ Execução

Após a compilação:

```powershell
.\build\protection_vehicle_system.exe
```

---

# 📦 Persistência JSON

Durante a execução, o sistema cria ou atualiza:

```text
vehicles.json
```

Esse arquivo contém os veículos persistidos pelo `json_repository`.

A aplicação também demonstra o carregamento dos dados e a reconstrução dos objetos através da factory.

---

# 🧠 Conceitos demonstrados

O projeto atualmente reúne os seguintes conceitos:

### Programação Orientada a Objetos

* Encapsulamento
* Abstração
* Herança
* Polimorfismo
* Classe abstrata
* Métodos virtuais puros
* Interfaces
* Herança múltipla
* `final`
* Destrutores virtuais
* Composição
* Agregação
* Smart Pointers

### C++ moderno

* C++20
* Templates
* CRTP
* Concepts
* Ranges
* `std::optional`
* `std::variant`
* Exceções
* `std::map`
* `std::set`
* `std::transform`
* `std::async`
* `std::future`
* `std::mutex`
* `std::lock_guard`
* `std::unique_ptr`
* `std::shared_ptr`

### Arquitetura

* Repository Pattern
* Factory
* Dependency Inversion
* Camada de aplicação
* Persistência em JSON
* Separação entre domínio e infraestrutura

---

# 🧪 TP3 — Testes Automatizados com Catch2

A Q5 foi implementada com Catch2 v3.5.2 via `FetchContent`, conforme o enunciado. O alvo `testes` é registrado no CTest através de `catch_discover_tests`. A integração usada segue a documentação do Catch2 para `Catch2::Catch2WithMain` e registro automático dos `TEST_CASE`s.

Os testes cobrem:

1. template e concept da Q1;
2. hierarquia de exceções e `std::optional` da Q2;
3. round-trip em memória e serialização JSON da Q4;
4. DIP utilizando `memory_repository`, sem depender de arquivo;
5. `version` e `type` na persistência JSON.

Para executar:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTS=ON
cmake --build build
cd build
ctest --output-on-failure
```

O enunciado exige pelo menos quatro `TEST_CASE`s e que `ctest --output-on-failure` termine com todos os testes aprovados. fileciteturn1file6L364-L387

---

# 🖥️ TP3 — Interface Gráfica com Qt 6

A Q6 foi implementada como um alvo opcional chamado `gui`. A interface é uma camada fina sobre `protection_application`: a janela não implementa as regras de criação, remoção, cálculo ou persistência dos veículos; ela chama os métodos da camada de aplicação.

A GUI disponibiliza:

- listagem dos veículos;
- inclusão de carro ou motocicleta;
- remoção do veículo selecionado;
- cálculo do total de proteção;
- botão **Salvar**;
- botão **Carregar**.

Os botões **Salvar** e **Carregar** utilizam `json_repository` e o arquivo `vehicles_gui.json`, integrando a GUI à serialização da Q4.

A configuração CMake utiliza `find_package(Qt6 REQUIRED COMPONENTS Widgets)`, `qt_standard_project_setup()`, `qt_add_executable()` e `Qt6::Widgets`, estrutura compatível com a documentação oficial do Qt para aplicações Widgets. citeturn0search1turn0search3

Para compilar a GUI em uma máquina que tenha Qt 6 instalado e disponível para o CMake:

```bash
cmake -S . -B build-qt -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTS=ON -DENABLE_QT=ON
cmake --build build-qt
```

Depois, execute o alvo `gui` gerado pelo CMake.

**Screenshot exigido pelo enunciado:** o PDF pede que o README contenha um screenshot da janela em execução. fileciteturn1file6L395-L404 Eu não vou declarar esse requisito como concluído sem uma execução real da GUI e uma captura correspondente. Depois de executar `gui`, inclua a captura real no README antes da entrega.

---

# 🧱 SOLID

O projeto aplica os cinco princípios SOLID da seguinte forma:

- **SRP — Single Responsibility Principle:** as responsabilidades foram separadas em componentes específicos. `protection_application` coordena a aplicação, os repositories cuidam do armazenamento, `vehicle_factory` cuida da criação a partir dos registros e os módulos em `generic/` concentram operações genéricas específicas. Uma refatoração importante foi retirar essas responsabilidades do `main.cpp`.
- **OCP — Open/Closed Principle:** `protection_application` depende de `vehicle_repository`. Isso cria um ponto de extensão para novas formas de armazenamento, como um futuro `csv_repository`, sem alterar a lógica da aplicação.
- **LSP — Liskov Substitution Principle:** `CarVehicle` e `Motorcycle` implementam o contrato abstrato de `Vehicle` e podem ser utilizados através de `Vehicle*` ou `std::unique_ptr<Vehicle>`.
- **ISP — Interface Segregation Principle:** `Inspectable` é uma interface pequena e específica para objetos que possuem operação de inspeção. `CarVehicle` implementa essa interface sem obrigar `Motorcycle` a fornecer uma operação que não utiliza.
- **DIP — Dependency Inversion Principle:** `protection_application` recebe no construtor uma referência para a abstração `vehicle_repository`, podendo trabalhar tanto com `memory_repository` quanto com `json_repository`.

---

# 📚 Organização das Responsabilidades

A organização do projeto busca manter cada componente com uma responsabilidade específica.

```text
Domain
  ↓
Application
  ↓
Repository
  ↓
Persistence
```

Os veículos pertencem ao domínio.

A camada `protection_application` coordena as operações.

Os repositories abstraem o armazenamento.

O `json_repository` realiza a persistência em arquivo JSON.

Essa separação facilita a manutenção e permite substituir a forma de armazenamento sem modificar as regras principais da aplicação.

---

# 🎓 Objetivos Acadêmicos

O projeto tem como objetivo demonstrar, na prática, a aplicação de conceitos estudados na disciplina de Programação Orientada a Objetos.

Entre os principais objetivos estão:

* organizar um sistema em classes;
* aplicar encapsulamento;
* utilizar abstração;
* implementar herança;
* demonstrar polimorfismo;
* utilizar classes abstratas;
* implementar interfaces;
* utilizar herança múltipla;
* utilizar Smart Pointers;
* aplicar programação genérica;
* utilizar Templates;
* utilizar Concepts;
* utilizar Ranges;
* tratar erros com mecanismos modernos do C++;
* utilizar containers da STL;
* realizar processamento concorrente;
* aplicar Repository Pattern;
* utilizar Factory;
* realizar persistência em JSON;
* aplicar inversão de dependência;
* organizar o projeto através de CMake.

---

# ✅ Status do Projeto

A implementação contém os requisitos do TP3 e os extras Q5/Q6. A verificação final de build, CTest, ThreadSanitizer e execução da GUI deve ser realizada no ambiente de entrega antes do envio final.

```text
[✓] POO
[✓] Herança
[✓] Polimorfismo
[✓] Abstração
[✓] Interface
[✓] Smart Pointers
[✓] Programação Genérica
[✓] Templates
[✓] CRTP
[✓] Concepts
[✓] Ranges
[✓] Tratamento de erros
[✓] Optional
[✓] Variant
[✓] Hierarquia de exceções
[✓] STL
[✓] Map
[✓] Set
[✓] Transform
[✓] Concorrência
[✓] Repository
[✓] Memory Repository
[✓] JSON Repository
[✓] Factory
[✓] Application Layer
[✓] Dependency Inversion
[✓] Catch2 (Q5 - implementação)
[✓] Qt 6 GUI (Q6 - implementação)
[!] CTest / execução completa: verificar no ambiente de entrega
[!] ThreadSanitizer: executar no ambiente de entrega
[!] Screenshot real da GUI: inserir após executar a GUI
[✓] CMake
[✓] C++20
```

---

# 🏁 Considerações Finais

O **Protection Vehicle System** evoluiu de uma aplicação inicial de gerenciamento de proteção veicular para uma aplicação estruturada utilizando recursos modernos da linguagem C++.

Além dos fundamentos de Programação Orientada a Objetos, a versão atual demonstra programação genérica, tratamento estruturado de erros, utilização da STL, processamento concorrente, persistência em JSON e separação de responsabilidades através do padrão Repository.

A arquitetura permite que novas funcionalidades e novas formas de armazenamento sejam adicionadas sem modificar desnecessariamente as classes de domínio.

Dessa forma, o projeto representa uma aplicação prática e integrada dos conceitos estudados na disciplina de **Programação Orientada a Objetos**.

## Interface gráfica Qt6 (opcional)

O projeto inclui uma interface desktop em Qt6 na pasta `src/gui/`. A GUI funciona como uma camada fina sobre `protection_application`, reutilizando as regras do domínio e o repositório JSON.

### Recursos da primeira tela

- Dashboard com quantidade de veículos e valor total de proteção;
- cadastro de carros e motocicletas;
- remoção do veículo selecionado;
- atualização do total de proteção;
- salvar e carregar o estado em `vehicles_gui.json`;
- mensagens de status e validação por meio das exceções do domínio.

### Compilar a GUI

A GUI é opcional e não altera o build padrão do projeto. É necessário ter Qt6 com o componente Widgets instalado.

```bash
cmake -B build-qt -G "MinGW Makefiles" -DENABLE_QT=ON -DENABLE_TESTS=OFF -DCMAKE_BUILD_TYPE=Debug
cmake --build build-qt
```

O executável da interface será gerado como `gui.exe` dentro da pasta de build.
