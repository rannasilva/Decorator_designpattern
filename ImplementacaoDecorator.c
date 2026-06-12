#include <stdio.h>
#include <stdlib.h>
/* ==========================
   COMPONENTE BASE
   ========================== */
typedef struct Bebida {
    float (*custo)(struct Bebida*);
    void (*descricao)(struct Bebida*);
} Bebida;
/* ==========================
   CAFÉ SIMPLES
   ========================== */
typedef struct {
    Bebida base;
} Cafe;
float custoCafe(Bebida *b) {
    (void)b;
    return 5.0;
}
void descricaoCafe(Bebida *b) {
    (void)b;
    printf("Cafe");
}
/* ==========================
   DECORATOR BASE
   ========================== */
typedef struct {
    Bebida base;
    Bebida* bebida;
} Decorator;
/* ==========================
   LEITE
   ========================== */
typedef struct {
    Decorator decorator;
} Leite;
float custoLeite(Bebida* b) {
    Leite* leite = (Leite*) b;
    return leite->decorator.bebida->custo(
        leite->decorator.bebida
    ) + 2.0;
}
void descricaoLeite(Bebida* b) {
    Leite* leite = (Leite*) b;
    leite->decorator.bebida->descricao(
        leite->decorator.bebida
    );
    printf(" + Leite");
}
/* ==========================
   CHOCOLATE
   ========================== */
typedef struct {
    Decorator decorator;
} Chocolate;
float custoChocolate(Bebida* b) {
    Chocolate* chocolate = (Chocolate*) b;
    return chocolate->decorator.bebida->custo(
        chocolate->decorator.bebida
    ) + 3.0;
}
void descricaoChocolate(Bebida* b) {
    Chocolate* chocolate = (Chocolate*) b;
    chocolate->decorator.bebida->descricao(
        chocolate->decorator.bebida
    );
    printf(" + Chocolate");
}

int main() {
    /* Cafe simples */
    Cafe cafe;
    cafe.base.custo = custoCafe;
    cafe.base.descricao = descricaoCafe;
    printf("Pedido 1:\n");
    cafe.base.descricao((Bebida*)&cafe);
    printf("\nValor: R$ %.2f\n\n",
           cafe.base.custo((Bebida*)&cafe));
    /* Cafe com leite */
    Leite leite;
    leite.decorator.base.custo = custoLeite;
    leite.decorator.base.descricao = descricaoLeite;
    leite.decorator.bebida = (Bebida*)&cafe;
    printf("Pedido 2:\n");
    leite.decorator.base.descricao((Bebida*)&leite);
    printf("\nValor: R$ %.2f\n\n",
           leite.decorator.base.custo((Bebida*)&leite));
    /* Cafe com leite e chocolate */
    Chocolate chocolate;
    chocolate.decorator.base.custo = custoChocolate;
    chocolate.decorator.base.descricao = descricaoChocolate;
    chocolate.decorator.bebida = (Bebida*)&leite;
    printf("Pedido 3:\n");
    chocolate.decorator.base.descricao((Bebida*)&chocolate);
    printf("\nValor: R$ %.2f\n",
           chocolate.decorator.base.custo((Bebida*)&chocolate));
    return 0;
}
