# Padrão de Projeto GoF — Decorator

Implementação didática do padrão **Decorator** (Estrutural) em linguagem **C**, usando structs aninhadas e ponteiros de função.

------------------------------------------------------------------------

## O que é o padrão Decorator?

O Decorator é um padrão estrutural catalogado pelo Gang of Four (GoF) que permite **anexar responsabilidades adicionais a um objeto dinamicamente**, sem modificar sua classe original. É uma alternativa flexível à herança para estender funcionalidades.

> "Attach additional responsibilities to an object dynamically. Decorators provide a flexible alternative to subclassing for extending functionality."
> — GoF, *Design Patterns*, 1994

------------------------------------------------------------------------

## Estrutura

O padrão possui quatro participantes:

| Participante GoF   | Nome no código   | Descrição                                                      |
|--------------------|------------------|----------------------------------------------------------------|
| Component          | `Bebida`         | Struct base com ponteiros de função `custo()` e `descricao()`  |
| ConcreteComponent  | `Cafe`           | Implementação concreta da bebida base (R$ 5,00)                |
| Decorator          | `Decorator`      | Struct intermediária que contém uma referência a `Bebida*`     |
| ConcreteDecorator  | `Leite`, `Chocolate` | Adicionam custo e texto à descrição da bebida decorada     |

------------------------------------------------------------------------

### Diagrama de encadeamento

```
[Chocolate] --> [Leite] --> [Cafe]
    +3.00         +2.00      5.00   =  R$ 10,00
```

------------------------------------------------------------------------

## Implementação em C

Como C não possui herança nem polimorfismo nativamente, o padrão é simulado com:

- **Structs** no lugar de classes
- **Ponteiros de função** dentro das structs para simular métodos virtuais
- **Structs aninhadas** com o campo base sempre na **primeira posição**, tornando o cast de ponteiro seguro pela especificação C99/C11

------------------------------------------------------------------------

### Componente base

```c
typedef struct Bebida {
    float (*custo)(struct Bebida*);
    void  (*descricao)(struct Bebida*);
} Bebida;
```

### Componente concreto

```c
typedef struct {
    Bebida base;
} Cafe;

float custoCafe(Bebida *b) {
    (void)b;   // parâmetro obrigatório pela interface, não utilizado aqui
    return 5.0;
}

void descricaoCafe(Bebida *b) {
    (void)b;
    printf("Cafe");
}
```

> O `(void)b` silencia o warning `-Wunused-parameter` do gcc. O parâmetro existe para respeitar a assinatura definida na interface `Bebida`, mas o café simples tem custo e descrição fixos.

------------------------------------------------------------------------

### Decorator base

```c
typedef struct {
    Bebida  base;
    Bebida* bebida;  // referência ao objeto decorado
} Decorator;
```

------------------------------------------------------------------------

### Decoradores concretos

Cada decorador delega a chamada ao objeto interno e acrescenta seu valor:

```c
float custoLeite(Bebida* b) {
    Leite* leite = (Leite*) b;
    return leite->decorator.bebida->custo(
               leite->decorator.bebida) + 2.0;
}

float custoChocolate(Bebida* b) {
    Chocolate* chocolate = (Chocolate*) b;
    return chocolate->decorator.bebida->custo(
               chocolate->decorator.bebida) + 3.0;
}
```

------------------------------------------------------------------------

### Montagem dos pedidos

Os objetos são criados na **pilha** (sem `malloc`). Cada decorador recebe a referência ao objeto anterior, formando a cadeia:

```c
// Pedido 3: Cafe + Leite + Chocolate
Cafe cafe;
cafe.base.custo     = custoCafe;
cafe.base.descricao = descricaoCafe;

Leite leite;
leite.decorator.base.custo     = custoLeite;
leite.decorator.base.descricao = descricaoLeite;
leite.decorator.bebida         = (Bebida*)&cafe;

Chocolate chocolate;
chocolate.decorator.base.custo     = custoChocolate;
chocolate.decorator.base.descricao = descricaoChocolate;
chocolate.decorator.bebida         = (Bebida*)&leite;
```

------------------------------------------------------------------------

## Como compilar e executar

```bash
gcc -Wall -Wextra -o cafe decorator.c
./cafe
```

------------------------------------------------------------------------
### Saída esperada

```
Pedido 1:
Cafe
Valor: R$ 5.00

Pedido 2:
Cafe + Leite
Valor: R$ 7.00

Pedido 3:
Cafe + Leite + Chocolate
Valor: R$ 10.00
```

------------------------------------------------------------------------

## Vantagens e desvantagens

| Vantagens | Desvantagens |
|-----------|--------------|
| Estende comportamento sem modificar código existente | Cadeias longas podem dificultar a depuração |
| Composição livre dos ingredientes | O cast `(Leite*)` é manual, sem verificação em tempo de execução |
| Alternativa leve à herança múltipla em C | A ordem de empilhamento afeta o resultado final |
| Segue o Princípio Aberto/Fechado (OCP) | Inicialização dos campos da struct é verbosa no `main()` |
| Sem alocação dinâmica | funciona só na pilha  |

------------------------------------------------------------------------

## Referências

- GAMMA, E. et al. *Design Patterns: Elements of Reusable Object-Oriented Software*. Addison-Wesley, 1994.
- FREEMAN, E.; ROBSON, E. *Head First Design Patterns*. 2. ed. O'Reilly Media, 2020.
- ISO/IEC 9899:2011 — Programming Languages — C (C11 Standard).
