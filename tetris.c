#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// --- Constantes e Definições ---

#define TAMANHO_FILA 5      // Capacidade da Fila Circular
#define CAPACIDADE_PILHA 3  // Capacidade da Pilha
#define QTD_TROCA_BLOCO 3   // Quantidade de peças para a troca múltipla

// --- Struct ---

/**
 * @brief Estrutura que representa uma peça do Tetris.
 */
typedef struct {
    char nome; // Tipo da peça
    int id;    // Identificador único
} Peca;

// --- Variáveis Globais de Controle ---

// Fila
Peca filaPecas[TAMANHO_FILA];
int frente = -1;
int tras = -1;
int proximoId = 0;

// Pilha
Peca pilhaReserva[CAPACIDADE_PILHA];
int topo = -1;

// --- Protótipos das Funções ---

// Funções Auxiliares
void exibirMenu();
Peca gerarPeca();
void trocar(Peca *a, Peca *b); // Função auxiliar para troca

// Funções da Fila Circular (FIFO)
void inicializarFila();
int isFullFila();
int isEmptyFila();
void enqueue(Peca novaPeca);
Peca dequeue();
void exibirFila();
int getTamanhoFilaAtual(); // Retorna o número real de elementos na fila

// Funções da Pilha (LIFO)
int isFullPilha();
int isEmptyPilha();
void push(Peca pecaReservada);
Peca pop();
void exibirPilha();
int getTamanhoPilhaAtual(); // Retorna o número real de elementos na pilha

// Funções de Ação do Jogo (Nível Mestre)
void jogarPeca();
void reservarPeca();
void usarPecaReservada();
void trocarPecaUnica();        // Nova função: Troca Frente da Fila com Topo da Pilha
void trocarPecasMultiplas();   // Nova função: Troca Bloco (3 peças)

// --- Main (Função Principal) ---

int main() {
    int opcao;
    
    srand(time(NULL)); 
    inicializarFila();
    
    printf("👑 Gerenciador Estratégico de Peças (Nível Mestre) 🧱\n");
    printf("========================================================\n");
    
    do {
        // Exibe o estado atual da fila e da pilha
        exibirFila();
        exibirPilha();
        
        exibirMenu();
        printf("➡️ Digite sua opção de estratégia: ");
        
        if (scanf("%d", &opcao) != 1) { opcao = -1; }
        while (getchar() != '\n'); 

        printf("\n");

        switch (opcao) {
            case 1: jogarPeca(); break;
            case 2: reservarPeca(); break;
            case 3: usarPecaReservada(); break;
            case 4: trocarPecaUnica(); break; // Troca Ponto a Ponto
            case 5: trocarPecasMultiplas(); break; // Troca em Bloco
            case 0: printf("👋 Encerrando o programa.\n"); break;
            default: printf("⚠️ Opção inválida. Tente novamente.\n"); break;
        }
        
        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }

    } while (opcao != 0);

    return 0;
}

// -------------------------------------------------------------------
// FUNÇÕES DE AÇÃO DO JOGO (NOVAS FUNÇÕES PARA O NÍVEL MESTRE)
// -------------------------------------------------------------------

/**
 * @brief Troca a peça da frente da fila com a peça do topo da pilha.
 */
void trocarPecaUnica() {
    if (isEmptyFila()) {
        printf("🚫 Ação FALHOU: Fila vazia. Não há peça para trocar.\n");
        return;
    }
    if (isEmptyPilha()) {
        printf("🚫 Ação FALHOU: Pilha vazia. Não há peça na reserva para trocar.\n");
        return;
    }

    // A fila circular usa `frente` e a pilha usa `topo`.
    // Troca diretamente os conteúdos das structs Peca nos índices controlados.
    
    printf("🔄 Ação 4: Trocando Peça [%c %d] da Fila com Peça [%c %d] da Pilha.\n",
           filaPecas[frente].nome, filaPecas[frente].id,
           pilhaReserva[topo].nome, pilhaReserva[topo].id);

    // Usa a função auxiliar de troca de structs
    trocar(&filaPecas[frente], &pilhaReserva[topo]);

    printf("✅ Troca Única Realizada. Verifique o novo estado abaixo.\n");
}

/**
 * @brief Alterna as N primeiras peças da fila com as N peças da pilha.
 * * N = QTD_TROCA_BLOCO (3).
 */
void trocarPecasMultiplas() {
    int tamanhoFila = getTamanhoFilaAtual();
    int tamanhoPilha = getTamanhoPilhaAtual();

    if (tamanhoFila < QTD_TROCA_BLOCO) {
        printf("🚫 Ação FALHOU: Fila tem apenas %d peças. Necessário %d peças para a troca em bloco.\n", tamanhoFila, QTD_TROCA_BLOCO);
        return;
    }
    if (tamanhoPilha < QTD_TROCA_BLOCO) {
        printf("🚫 Ação FALHOU: Pilha tem apenas %d peças. Necessário %d peças para a troca em bloco.\n", tamanhoPilha, QTD_TROCA_BLOCO);
        return;
    }

    printf("🔄 Ação 5: Trocando BLOCO (Primeiras %d Peças da Fila <-> Todas as %d Peças da Pilha).\n", QTD_TROCA_BLOCO, QTD_TROCA_BLOCO);

    // 1. Troca os elementos da fila (começando de `frente`) com os elementos da pilha (começando da `base` = índice 0)
    for (int i = 0; i < QTD_TROCA_BLOCO; i++) {
        int indiceFila = (frente + i) % TAMANHO_FILA; // Índice circular da fila
        int indicePilha = i; // Índice linear da pilha (da base para o topo)
        
        // Troca o conteúdo das structs
        trocar(&filaPecas[indiceFila], &pilhaReserva[indicePilha]);
    }
    
    printf("✅ Troca Múltipla Realizada. Verifique o novo estado abaixo.\n");
}

// -------------------------------------------------------------------
// IMPLEMENTAÇÃO DAS FUNÇÕES AUXILIARES E DE TROCA
// -------------------------------------------------------------------

/**
 * @brief Exibe o menu de opções MESTRE.
 */
void exibirMenu() {
    printf("\n--- OPÇÕES DE ESTRATÉGIA ---\n");
    printf(" [1] Jogar Peça (Remove da Fila)\n");
    printf(" [2] Reservar Peça (Fila -> Pilha)\n");
    printf(" [3] Usar Peça Reservada (Remove da Pilha)\n");
    printf(" [4] Trocar Peça ÚNICA (Frente Fila <-> Topo Pilha)\n");
    printf(" [5] Trocar MÚLTIPLA (Primeiras 3 da Fila <-> Pilha Completa)\n");
    printf(" [0] Sair\n");
    printf("------------------------------\n");
}

/**
 * @brief Troca os conteúdos de duas structs Peca.
 */
void trocar(Peca *a, Peca *b) {
    Peca temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Retorna o número de elementos na fila.
 */
int getTamanhoFilaAtual() {
    if (isEmptyFila()) return 0;
    if (isFullFila()) return TAMANHO_FILA;
    
    // Calcula a diferença, ajustando para a circularidade
    return (tras >= frente) ? (tras - frente + 1) : (TAMANHO_FILA - frente + tras + 1);
}

/**
 * @brief Retorna o número de elementos na pilha.
 */
int getTamanhoPilhaAtual() {
    return topo + 1;
}

// -------------------------------------------------------------------
// REAPROVEITAMENTO DAS FUNÇÕES DE FILA E PILHA (Nível Aventureiro)
// -------------------------------------------------------------------

// Funções da Fila Circular (FIFO)
int isFullFila() { return (frente == (tras + 1) % TAMANHO_FILA); }
int isEmptyFila() { return (frente == -1); }

Peca gerarPeca() {
    Peca novaPeca;
    char tipos[] = {'I', 'O', 'T', 'L', 'S', 'Z', 'J'};
    novaPeca.nome = tipos[rand() % 7]; 
    novaPeca.id = proximoId++; 
    return novaPeca;
}

void inicializarFila() {
    for (int i = 0; i < TAMANHO_FILA; i++) {
        if (isEmptyFila()) frente = 0;
        tras = (tras + 1) % TAMANHO_FILA;
        filaPecas[tras] = gerarPeca();
    }
}

void enqueue(Peca novaPeca) {
    if (isFullFila()) { printf("🚫 ENQUEUE: Fila cheia.\n"); return; } 
    if (isEmptyFila()) frente = 0;
    
    tras = (tras + 1) % TAMANHO_FILA;
    filaPecas[tras] = novaPeca;
    printf("   [INFO] Peça [%c %d] adicionada à Fila.\n", novaPeca.nome, novaPeca.id);
}

Peca dequeue() {
    Peca pecaRemovida = filaPecas[frente]; 
    if (frente == tras) { frente = -1; tras = -1; } else { frente = (frente + 1) % TAMANHO_FILA; }
    return pecaRemovida;
}

void exibirFila() {
    printf("\n--- FILA DE PEÇAS FUTURAS (Frente -> Traseira, %d/%d) ---\n", getTamanhoFilaAtual(), TAMANHO_FILA);
    if (isEmptyFila()) { printf("Fila: [ VAZIA ]\n"); return; }
    
    int i = frente;
    printf("Fila: ");
    do {
        printf("[%c %d] ", filaPecas[i].nome, filaPecas[i].id);
        i = (i + 1) % TAMANHO_FILA; 
    } while (i != (tras + 1) % TAMANHO_FILA);
    printf("\n");
}


// Funções de Ação Reutilizadas
void jogarPeca() {
    if (isEmptyFila()) { printf("🚫 Ação FALHOU: Fila vazia.\n"); return; }
    Peca pecaJogada = dequeue(); 
    printf("➡️ Ação 1: Peça [%c %d] JOGADA.\n", pecaJogada.nome, pecaJogada.id);
    enqueue(gerarPeca()); // Mantém a fila cheia
}

void reservarPeca() {
    if (isEmptyFila()) { printf("🚫 Ação FALHOU: Fila vazia.\n"); return; }
    if (isFullPilha()) { printf("🚫 Ação FALHOU: Pilha de reserva cheia (%d).\n", CAPACIDADE_PILHA); return; }
    
    Peca pecaReserva = dequeue(); 
    printf("➡️ Ação 2: Peça [%c %d] removida da FILA.\n", pecaReserva.nome, pecaReserva.id);
    push(pecaReserva); 
    enqueue(gerarPeca()); // Mantém a fila cheia
}


// Funções da Pilha (LIFO)
int isFullPilha() { return (topo == CAPACIDADE_PILHA - 1); }
int isEmptyPilha() { return (topo == -1); }

void push(Peca pecaReservada) {
    if (isFullPilha()) { printf("🚫 PUSH: Pilha cheia.\n"); return; }
    topo++;
    pilhaReserva[topo] = pecaReservada;
    printf("   [INFO] Peça [%c %d] reservada no TOPO da Pilha.\n", pecaReservada.nome, pecaReservada.id);
}

Peca pop() {
    Peca pecaRemovida = pilhaReserva[topo];
    topo--;
    return pecaRemovida;
}

void usarPecaReservada() {
    if (isEmptyPilha()) { printf("🚫 Ação FALHOU: Pilha de reserva vazia.\n"); return; }
    Peca pecaUsada = pop(); 
    printf("➡️ Ação 3: Peça [%c %d] USADA e removida da reserva.\n", pecaUsada.nome, pecaUsada.id);
}

void exibirPilha() {
    printf("\n--- PILHA DE RESERVA (Topo -> Base, %d/%d) ---\n", getTamanhoPilhaAtual(), CAPACIDADE_PILHA);
    if (isEmptyPilha()) { printf("Pilha: [ VAZIA ]\n"); return; }

    printf("Pilha: ");
    for (int i = topo; i >= 0; i--) {
        printf("[%c %d] ", pilhaReserva[i].nome, pilhaReserva[i].id);
    }
    printf("\n");
}