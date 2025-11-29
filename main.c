#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_TERRITORIOS 6
#define MAX_NOME 20

typedef struct {
    char nome[MAX_NOME];
    int dono;      // 1 ou 2
    int exercitos; // quantidade de exércitos
} Territorio;

void inicializarTerritorios(Territorio t[]);
void mostrarMapa(Territorio t[]);
int jogadorTemTerritorios(Territorio t[], int jogador);
int escolherTerritorioAtaque(Territorio t[], int jogador);
int escolherTerritorioDefesa(Territorio t[], int jogador);
void batalhar(Territorio t[], int idxAtacante, int idxDefensor);

int main() {
    Territorio mapa[NUM_TERRITORIOS];
    int jogadorAtual = 1;

    srand((unsigned int) time(NULL));
    inicializarTerritorios(mapa);

    printf("=====================================\n");
    printf("      DESAFIO WAR ESTRUTURADO\n");
    printf("         VERSAO SIMPLIFICADA\n");
    printf("=====================================\n\n");

    while (jogadorTemTerritorios(mapa, 1) && jogadorTemTerritorios(mapa, 2)) {
        int opcao;
        printf("\n-------------------------------------\n");
        printf("TURNO DO JOGADOR %d\n", jogadorAtual);
        mostrarMapa(mapa);

        printf("\nEscolha uma opcao:\n");
        printf("1 - Atacar\n");
        printf("2 - Passar o turno\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            int idxAtacante = escolherTerritorioAtaque(mapa, jogadorAtual);
            if (idxAtacante == -1) {
                printf("Voce nao possui territorios com exercitos suficientes para atacar.\n");
            } else {
                int idxDefensor = escolherTerritorioDefesa(mapa, jogadorAtual);
                if (idxDefensor == -1) {
                    printf("Nao ha territorios inimigos para atacar.\n");
                } else {
                    batalhar(mapa, idxAtacante, idxDefensor);
                }
            }
        } else {
            printf("Jogador %d decidiu passar o turno.\n", jogadorAtual);
        }

        jogadorAtual = (jogadorAtual == 1) ? 2 : 1;
    }

    if (jogadorTemTerritorios(mapa, 1)) {
        printf("\n=====================================\n");
        printf("      FIM DE JOGO - JOGADOR 1 VENCEU!\n");
        printf("=====================================\n");
    } else {
        printf("\n=====================================\n");
        printf("      FIM DE JOGO - JOGADOR 2 VENCEU!\n");
        printf("=====================================\n");
    }

    return 0;
}

void inicializarTerritorios(Territorio t[]) {
    strcpy(t[0].nome, "Brasil");
    t[0].dono = 1;
    t[0].exercitos = 5;

    strcpy(t[1].nome, "Argentina");
    t[1].dono = 1;
    t[1].exercitos = 5;

    strcpy(t[2].nome, "Chile");
    t[2].dono = 1;
    t[2].exercitos = 5;

    strcpy(t[3].nome, "EUA");
    t[3].dono = 2;
    t[3].exercitos = 5;

    strcpy(t[4].nome, "Canada");
    t[4].dono = 2;
    t[4].exercitos = 5;

    strcpy(t[5].nome, "Mexico");
    t[5].dono = 2;
    t[5].exercitos = 5;
}

void mostrarMapa(Territorio t[]) {
    int i;
    printf("\n===== MAPA ATUAL =====\n");
    for (i = 0; i < NUM_TERRITORIOS; i++) {
        printf("%d - %-8s | Dono: Jogador %d | Exercitos: %d\n",
               i, t[i].nome, t[i].dono, t[i].exercitos);
    }
}

int jogadorTemTerritorios(Territorio t[], int jogador) {
    int i;
    for (i = 0; i < NUM_TERRITORIOS; i++) {
        if (t[i].dono == jogador) {
            return 1;
        }
    }
    return 0;
}

int escolherTerritorioAtaque(Territorio t[], int jogador) {
    int i, escolha;

    printf("\nTerritorios do Jogador %d com pelo menos 2 exercitos (podem atacar):\n",
           jogador);
    for (i = 0; i < NUM_TERRITORIOS; i++) {
        if (t[i].dono == jogador && t[i].exercitos >= 2) {
            printf("%d - %s (Exercitos: %d)\n", i, t[i].nome, t[i].exercitos);
        }
    }

    printf("Digite o numero do territorio atacante (ou -1 para cancelar): ");
    scanf("%d", &escolha);

    if (escolha == -1) {
        return -1;
    }

    if (escolha < 0 || escolha >= NUM_TERRITORIOS ||
        t[escolha].dono != jogador || t[escolha].exercitos < 2) {
        printf("Escolha invalida.\n");
        return -1;
    }

    return escolha;
}

int escolherTerritorioDefesa(Territorio t[], int jogador) {
    int i, escolha;

    printf("\nTerritorios inimigos (podem ser atacados):\n");
    for (i = 0; i < NUM_TERRITORIOS; i++) {
        if (t[i].dono != jogador) {
            printf("%d - %s (Jogador %d, Exercitos: %d)\n",
                   i, t[i].nome, t[i].dono, t[i].exercitos);
        }
    }

    printf("Digite o numero do territorio defensor (ou -1 para cancelar): ");
    scanf("%d", &escolha);

    if (escolha == -1) {
        return -1;
    }

    if (escolha < 0 || escolha >= NUM_TERRITORIOS ||
        t[escolha].dono == jogador) {
        printf("Escolha invalida.\n");
        return -1;
    }

    return escolha;
}

void batalhar(Territorio t[], int idxAtacante, int idxDefensor) {
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("\n=== BATALHA ===\n");
    printf("%s (Jogador %d) ataca %s (Jogador %d)\n",
           t[idxAtacante].nome, t[idxAtacante].dono,
           t[idxDefensor].nome, t[idxDefensor].dono);
    printf("Dado atacante: %d\n", dadoAtacante);
    printf("Dado defensor: %d\n", dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Atacante venceu esta rodada!\n");
        t[idxDefensor].exercitos--;

        if (t[idxDefensor].exercitos <= 0) {
            printf("%s foi conquistado pelo Jogador %d!\n",
                   t[idxDefensor].nome, t[idxAtacante].dono);
            t[idxDefensor].dono = t[idxAtacante].dono;
            t[idxDefensor].exercitos = 1;
            t[idxAtacante].exercitos--;
        }
    } else {
        printf("Defensor venceu esta rodada!\n");
        t[idxAtacante].exercitos--;
    }

    printf("Resultado apos a batalha:\n");
    printf("%s - Jogador %d | Exercitos: %d\n",
           t[idxAtacante].nome, t[idxAtacante].dono, t[idxAtacante].exercitos);
    printf("%s - Jogador %d | Exercitos: %d\n",
           t[idxDefensor].nome, t[idxDefensor].dono, t[idxDefensor].exercitos);
}
