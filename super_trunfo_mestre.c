#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/*
 * Super Trunfo em C — Nível Mestre
 * Implementando Comparações Avançadas com Atributos Múltiplos
 *
 * Requisitos atendidos:
 *  - Escolha de DOIS atributos distintos (menus dinâmicos com switch)
 *  - Comparação atributo-a-atributo (MAIOR vence; exceção: Densidade — MENOR vence)
 *  - Soma dos dois atributos e definição do vencedor
 *  - Tratamento de empate
 *  - Validação de entrada e default no switch para opções inválidas
 *  - Saídas claras e organizadas
 */

typedef struct {
    char  pais[40];
    unsigned long long populacao;  // habitantes
    double area;                   // km²
    double pib;                    // bilhões de US$
    int    pontosTuristicos;
    double densidade;              // hab/km² (derivado)
    double pibPerCapita;           // US$ (derivado)
} Carta;

/* ---------- Utilidades ---------- */

void limparEntrada(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

void calcular_derivados(Carta *c) {
    c->densidade    = (c->area > 0.0) ? ((double)c->populacao / c->area) : 0.0;
    c->pibPerCapita = (c->populacao > 0) ? ((c->pib * 1e9) / (double)c->populacao) : 0.0;
}

const char* nomeAtributo(int opc) {
    switch (opc) {
        case 1: return "Populacao";
        case 2: return "Area";
        case 3: return "PIB";
        case 4: return "Pontos Turisticos";
        case 5: return "Densidade Demografica";
        case 6: return "PIB per Capita";
        default: return "Atributo Invalido";
    }
}

double valorAtributo(const Carta *c, int opc) {
    switch (opc) {
        case 1: return (double)c->populacao;
        case 2: return c->area;
        case 3: return c->pib;
        case 4: return (double)c->pontosTuristicos;
        case 5: return c->densidade;
        case 6: return c->pibPerCapita;
        default: return 0.0;
    }
}

bool menorVence(int opc) {
    return (opc == 5); // densidade demográfica
}

/* ---------- Interação / Menus ---------- */

void mostrarMenu(int ocultar) {
    printf("\n=== Escolha um atributo ===\n");
    if (ocultar != 1) printf("1 - Populacao\n");
    if (ocultar != 2) printf("2 - Area\n");
    if (ocultar != 3) printf("3 - PIB\n");
    if (ocultar != 4) printf("4 - Pontos Turisticos\n");
    if (ocultar != 5) printf("5 - Densidade Demografica (menor vence)\n");
    if (ocultar != 6) printf("6 - PIB per Capita\n");
    printf("Opcao: ");
}

int lerOpcao(int ocultar) {
    int opc;
    while (1) {
        mostrarMenu(ocultar);
        if (scanf("%d", &opc) != 1) {
            puts("Entrada invalida. Tente novamente.");
            limparEntrada();
            continue;
        }
        switch (opc) {
            case 1: case 2: case 3: case 4: case 5: case 6:
                if (opc == ocultar) {
                    puts("Voce ja escolheu esse atributo. Selecione outro.");
                    break;
                }
                return opc;
            default:
                puts("Opcao inexistente. Tente novamente.");
        }
    }
}

int compararAtributo(const Carta *c1, const Carta *c2, int opc) {
    double v1 = valorAtributo(c1, opc);
    double v2 = valorAtributo(c2, opc);

    printf("\nComparando atributo: %s\n", nomeAtributo(opc));
    printf("  %-18s: %-12.3f    %-18s: %-12.3f\n",
           c1->pais, v1, c2->pais, v2);

    if (menorVence(opc)) {
        if (v1 < v2) { puts("  Regra: MENOR vence -> Carta 1 venceu neste atributo."); return 1; }
        if (v2 < v1) { puts("  Regra: MENOR vence -> Carta 2 venceu neste atributo."); return 2; }
    } else {
        if (v1 > v2) { puts("  Regra: MAIOR vence -> Carta 1 venceu neste atributo."); return 1; }
        if (v2 > v1) { puts("  Regra: MAIOR vence -> Carta 2 venceu neste atributo."); return 2; }
    }
    puts("  Empate neste atributo.");
    return 0;
}

/* ---------- Programa principal ---------- */

int main(void) {
    // Cartas pré-cadastradas (voce pode alterar os valores conforme desejar)
    Carta c1 = { "Brasil",    203080000ULL, 8515767.0, 2140.0, 120 };
    Carta c2 = { "Argentina",  45700000ULL, 2780400.0,  632.0,  60 };

    calcular_derivados(&c1);
    calcular_derivados(&c2);

    printf("=== SUPER TRUNFO — Nivel Mestre (Comparacao com 2 atributos) ===\n");
    printf("Carta 1: %s\n", c1.pais);
    printf("Carta 2: %s\n", c2.pais);

    int op1 = lerOpcao(0);       // primeira escolha
    int op2 = lerOpcao(op1);     // segunda escolha (nao pode repetir a primeira)

    // Comparacao individual
    int r1 = compararAtributo(&c1, &c2, op1);
    int r2 = compararAtributo(&c1, &c2, op2);

    // Soma dos atributos
    double soma1 = valorAtributo(&c1, op1) + valorAtributo(&c1, op2);
    double soma2 = valorAtributo(&c2, op1) + valorAtributo(&c2, op2);

    printf("\n=== SOMA DOS ATRIBUTOS ===\n");
    printf("%s -> %s + %s = %.3f\n", c1.pais, nomeAtributo(op1), nomeAtributo(op2), soma1);
    printf("%s -> %s + %s = %.3f\n", c2.pais, nomeAtributo(op1), nomeAtributo(op2), soma2);

    // Resultado final (operador ternario)
    printf("\n=== RESULTADO FINAL ===\n");
    if (soma1 == soma2) {
        puts("Empate!");
    } else {
        const char *vencedor = (soma1 > soma2) ? c1.pais : c2.pais;
        printf("Vencedor pela soma dos atributos: %s\n", vencedor);
    }

    // Resumo por atributo (opcional)
    int v1 = (r1 == 1) + (r2 == 1);
    int v2 = (r1 == 2) + (r2 == 2);
    printf("\nResumo por atributo: %s %d x %d %s\n",
           c1.pais, v1, v2, c2.pais);

    puts("\nObrigado por jogar!");
    return 0;
}
