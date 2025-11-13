#include <stdio.h>
#include <stdlib.h> 
#include <time.h>   
#include <stdbool.h> 
#include <ctype.h>  

// Constantes do Jogo
#define TAMANHO 10
#define AGUA '~'
#define NAVIO 'S'
#define ACERTO 'X'
#define ERRO 'O'
#define DESCONHECIDO '?'

// Navios (Tamanho e Quantidade)
const int TAMANHO_NAVIO[] = {5, 4, 3, 3, 2}; // Porta-aviões, Encouraçado, Cruzeiro, Submarino, Destróier
const int CONTAGEM_NAVIO = 5;

// Estrutura para coordenadas
typedef struct {
    int r; // Row (Linha)
    int c; // Col (Coluna)
} Coordenada;

// --- Protótipos das Funções ---

// Funções do Tabuleiro
void inicializar_tabuleiro(char tabuleiro[TAMANHO][TAMANHO], char preenchimento);
void imprimir_tabuleiro_jogo(char tabuleiro_jogador[TAMANHO][TAMANHO], char tabuleiro_visao_cp[TAMANHO][TAMANHO]);
void imprimir_cabecalho();

// Funções de Posicionamento
void posicionar_todos_navios(char tabuleiro[TAMANHO][TAMANHO]);
bool posicionar_navio(char tabuleiro[TAMANHO][TAMANHO], int tamanho);
bool local_valido(char tabuleiro[TAMANHO][TAMANHO], int r, int c, int dir, int tamanho);

// Funções do Jogo
Coordenada obter_palpite_jogador();
Coordenada obter_palpite_cp(char tabuleiro_jogador[TAMANHO][TAMANHO]);
int calcular_acertos_totais();
bool atualizar_jogo(char tabuleiro_alvo[TAMANHO][TAMANHO], char tabuleiro_visao[TAMANHO][TAMANHO], Coordenada palpite, int *acertos_restantes);

// --- Função Principal (main) ---

int main() {
    // 1. Inicialização
    char tabuleiro_jogador[TAMANHO][TAMANHO];
    char tabuleiro_cp[TAMANHO][TAMANHO];
    char tabuleiro_visao_cp[TAMANHO][TAMANHO]; // O que o jogador vê do tabuleiro do computador

    int acertos_totais_jogador = calcular_acertos_totais();
    int acertos_totais_cp = acertos_totais_jogador;

    // Semente para aleatoriedade
    srand(time(NULL));

    // Preenche os tabuleiros com água (~) ou desconhecido (?)
    inicializar_tabuleiro(tabuleiro_jogador, AGUA);
    inicializar_tabuleiro(tabuleiro_cp, AGUA);
    inicializar_tabuleiro(tabuleiro_visao_cp, DESCONHECIDO);

    // 2. Posicionamento
    posicionar_todos_navios(tabuleiro_jogador);
    posicionar_todos_navios(tabuleiro_cp);

    // 3. Loop do Jogo
    bool turno_jogador = true;

    while (acertos_totais_jogador > 0 && acertos_totais_cp > 0) {
        // Limpa a tela
        system("cls || clear");

        printf("================= BATALHA NAVAL =================\n");
        imprimir_tabuleiro_jogo(tabuleiro_jogador, tabuleiro_visao_cp);
        printf("Sua Frota: %d/%d | Frota Inimiga: %d/%d\n", acertos_totais_jogador, calcular_acertos_totais(), acertos_totais_cp, calcular_acertos_totais());
        printf("-------------------------------------------------\n");

        if (turno_jogador) {
            // Turno do Jogador
            printf("Seu turno. Faça seu palpite.\n");
            Coordenada palpite = obter_palpite_jogador();

            // Valida se o jogador já atirou ali
            if (tabuleiro_visao_cp[palpite.r][palpite.c] != DESCONHECIDO) {
                printf("Voce ja atirou nesse local! Tente novamente.\n");
            } else {
                bool acertou = atualizar_jogo(tabuleiro_cp, tabuleiro_visao_cp, palpite, &acertos_totais_cp);
                if (acertou) {
                    printf("ACERTOU! (em %d, %d)\n", palpite.r, palpite.c);
                } else {
                    printf("AGUA! (em %d, %d)\n", palpite.r, palpite.c);
                }
            }
            turno_jogador = false; // Passa o turno
        } else {
            // Turno do Computador
            printf("Turno do Computador...\n");
            Coordenada palpite_cp = obter_palpite_cp(tabuleiro_jogador);
            
            bool acertou = atualizar_jogo(tabuleiro_jogador, NULL, palpite_cp, &acertos_totais_jogador);
            if (acertou) {
                printf("O Computador ACERTOU seu navio! (em %d, %d)\n", palpite_cp.r, palpite_cp.c);
            } else {
                printf("O Computador ERROU! (em %d, %d)\n", palpite_cp.r, palpite_cp.c);
            }
            turno_jogador = true; // Passa o turno
        }
        
        // Pequena pausa para o jogador ler o resultado
        printf("Pressione ENTER para continuar...");
        while(getchar() != '\n'); // Limpa o buffer de input
        getchar(); // Espera pelo Enter
    }

    // 4. Fim de Jogo
    system("cls || clear");
    printf("================= FIM DE JOGO =================\n");
    if (acertos_totais_cp == 0) {
        printf("Parabens! Voce venceu a Batalha Naval!\n");
    } else {
        printf("O Computador destruiu sua frota. Voce perdeu.\n");
    }

    // Revelar tabuleiros
    printf("\n--- SEU TABULEIRO (Final) ---\n");
    imprimir_cabecalho();
    imprimir_tabuleiro_jogo(tabuleiro_jogador, NULL);

    printf("\n--- TABULEIRO COMPUTADOR (Solucao) ---\n");
    imprimir_cabecalho();
    imprimir_tabuleiro_jogo(tabuleiro_cp, NULL);

    return 0;
}

// --- Implementação das Funções ---

// Preenche um tabuleiro
void inicializar_tabuleiro(char tabuleiro[TAMANHO][TAMANHO], char preenchimento) {
    for (int r = 0; r < TAMANHO; r++) {
        for (int c = 0; c < TAMANHO; c++) {
            tabuleiro[r][c] = preenchimento;
        }
    }
}

// Imprime o cabeçalho das colunas (0 1 2 3...)
void imprimir_cabecalho() {
    printf("   "); // Espaço para os números das linhas
    for (int c = 0; c < TAMANHO; c++) {
        printf("%d ", c);
    }
    printf("\n");
}

// Imprime os tabuleiros lado a lado
void imprimir_tabuleiro_jogo(char tabuleiro_jogador[TAMANHO][TAMANHO], char tabuleiro_visao_cp[TAMANHO][TAMANHO]) {
    
    // Imprime o cabeçalho superior
    printf("   --- SEU TABULEIRO ---          --- TABULEIRO INIMIGO ---\n");
    printf("     ");
    for (int c = 0; c < TAMANHO; c++) printf("%d ", c);
    printf("        ");
    for (int c = 0; c < TAMANHO; c++) printf("%d ", c);
    printf("\n");

    for (int r = 0; r < TAMANHO; r++) {
        // Tabuleiro do Jogador
        printf("  %d| ", r); // Número da linha
        for (int c = 0; c < TAMANHO; c++) {
            printf("%c ", tabuleiro_jogador[r][c]);
        }

        // Tabuleiro de Visão do Oponente
        printf("     %d| ", r); // Número da linha
        if (tabuleiro_visao_cp != NULL) {
            for (int c = 0; c < TAMANHO; c++) {
                printf("%c ", tabuleiro_visao_cp[r][c]);
            }
        } else {
             // Usado no fim do jogo para mostrar a solução
            for (int c = 0; c < TAMANHO; c++) {
                printf("%c ", tabuleiro_jogador[r][c]);
            }
        }
        printf("\n");
    }
}

// Calcula o total de "partes" de navios
int calcular_acertos_totais() {
    int total = 0;
    for (int i = 0; i < CONTAGEM_NAVIO; i++) {
        total += TAMANHO_NAVIO[i];
    }
    return total; // (5 + 4 + 3 + 3 + 2 = 17)
}

// Coloca todos os navios no tabuleiro
void posicionar_todos_navios(char tabuleiro[TAMANHO][TAMANHO]) {
    for (int i = 0; i < CONTAGEM_NAVIO; i++) {
        // Continua tentando até conseguir posicionar
        while (!posicionar_navio(tabuleiro, TAMANHO_NAVIO[i]));
    }
}

// Tenta posicionar UM navio
bool posicionar_navio(char tabuleiro[TAMANHO][TAMANHO], int tamanho) {
    int dir = rand() % 2; // 0 = Horizontal, 1 = Vertical
    int r = rand() % TAMANHO;
    int c = rand() % TAMANHO;

    if (local_valido(tabuleiro, r, c, dir, tamanho)) {
        // Posiciona o navio
        for (int i = 0; i < tamanho; i++) {
            if (dir == 0) { // Horizontal
                tabuleiro[r][c + i] = NAVIO;
            } else { // Vertical
                tabuleiro[r + i][c] = NAVIO;
            }
        }
        return true;
    }
    return false; // Falhou em posicionar, tentará novamente
}

// Verifica se o posicionamento (r, c, dir, tamanho) é válido
bool local_valido(char tabuleiro[TAMANHO][TAMANHO], int r, int c, int dir, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        int r_atual = r;
        int c_atual = c;

        if (dir == 0) { // Horizontal
            c_atual += i;
        } else { // Vertical
            r_atual += i;
        }

        // 1. Checa Limites
        if (r_atual >= TAMANHO || c_atual >= TAMANHO) {
            return false;
        }
        // 2. Checa Sobreposição
        if (tabuleiro[r_atual][c_atual] == NAVIO) {
            return false;
        }
    }
    return true; // Passou em todos os testes
}

// Pede input ao jogador (Linha Coluna)
Coordenada obter_palpite_jogador() {
    Coordenada palpite;
    int r_input, c_input;

    while (true) {
        printf("Insira a Linha (0-9) e Coluna (0-9). Ex: 5 2\n> ");
        
        // scanf retorna o número de itens lidos com sucesso
        if (scanf("%d %d", &r_input, &c_input) == 2) {
            if (r_input >= 0 && r_input < TAMANHO && c_input >= 0 && c_input < TAMANHO) {
                palpite.r = r_input;
                palpite.c = c_input;
                return palpite;
            } else {
                printf("Coordenadas invalidas. Tente novamente.\n");
            }
        } else {
            // Limpa o buffer de input se o usuário digitar algo não numérico
            printf("Input invalido. Insira apenas numeros.\n");
            while (getchar() != '\n'); 
        }
    }
}

// Gera um palpite aleatório do Computador (sem repetir)
Coordenada obter_palpite_cp(char tabuleiro_jogador[TAMANHO][TAMANHO]) {
    Coordenada palpite;
    bool palpite_valido = false;

    do {
        palpite.r = rand() % TAMANHO;
        palpite.c = rand() % TAMANHO;

        if (tabuleiro_jogador[palpite.r][palpite.c] == AGUA || tabuleiro_jogador[palpite.r][palpite.c] == NAVIO) {
            palpite_valido = true;
        }
        
    } while (!palpite_valido);
    
    return palpite;
}

// Processa o tiro, atualiza o tabuleiro e os acertos
bool atualizar_jogo(char tabuleiro_alvo[TAMANHO][TAMANHO], char tabuleiro_visao[TAMANHO][TAMANHO], Coordenada palpite, int *acertos_restantes) {
    
    char celula_alvo = tabuleiro_alvo[palpite.r][palpite.c];
    bool acertou = false;

    if (celula_alvo == NAVIO) {
        tabuleiro_alvo[palpite.r][palpite.c] = ACERTO;
        if(tabuleiro_visao) tabuleiro_visao[palpite.r][palpite.c] = ACERTO;
        (*acertos_restantes)--; // Decrementa o ponteiro
        acertou = true;

    } else if (celula_alvo == AGUA) {
        tabuleiro_alvo[palpite.r][palpite.c] = ERRO;
        if(tabuleiro_visao) tabuleiro_visao[palpite.r][palpite.c] = ERRO;
        acertou = false;
    }

    return acertou;
}
