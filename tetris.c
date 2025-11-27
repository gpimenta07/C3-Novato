#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// --- Constantes e Definições ---

// Tamanho fixo da fila de peças futuras
#define TAMANHO_FILA 5 
// Capacidade limitada da pilha de reserva
#define CAPACIDADE_PILHA 3 

// --- Struct ---

/**
 * @brief Estrutura que representa uma peça do Tetris.
 */
typedef struct {
    char nome; // Tipo da peça ('I', 'O', 'T', 'L', etc.)
    int id;    // Identificador único da peça
} Peca;

// --- Variáveis Globais da Fila ---

Peca filaPecas[TAMANHO_FILA];
int frente = -1;  // Índice da frente da fila
int tras = -1;    // Índice da traseira da fila
int proximoId = 0; // Contador para gerar IDs únicos

// --- Variáveis Globais da Pilha ---

Peca pilhaReserva[CAPACIDADE_PILHA];
int topo = -1; // Índice do topo da pilha (último elemento inserido)

// --- Protótipos das Funções ---

// Funções Auxiliares
void exibirMenu();
Peca gerarPeca();

// Funções da Fila Circular (FIFO)
void inicializarFila();
int isFullFila();
int isEmptyFila();
void enqueue(Peca novaPeca);
Peca dequeue();
void exibirFila();

// Funções da Pilha (LIFO)
int isFullPilha();
int isEmptyPilha();
void push(Peca pecaReservada);
Peca pop();
void exibirPilha();

// Funções de Ação do Jogo
void jogarPeca();
void reservarPeca();
void usarPecaReservada();


// --- Main (Função Principal) ---

int main() {
    int opcao;
    
    // Inicializa a semente para geração de peças aleatórias
    srand(time(NULL)); 
    
    // 1. Inicializa a fila com 5 peças (preenchendo-a)
    inicializarFila();
    // A pilha é inicializada implicitamente pelo 'topo = -1'

    printf("🧱 Simulação do Gerenciamento de Peças (Fila & Pilha) 🧩\n");
    printf("========================================================\n");
    
    do {
        // Exibir o estado atual da fila e da pilha após cada ação (Requisito)
        exibirFila();
        exibirPilha();
        
        exibirMenu();
        printf("➡️ Digite sua opção de ação: ");
        
        if (scanf("%d", &opcao) != 1) {
            opcao = -1;
        }
        while (getchar() != '\n'); 

        printf("\n");

        switch (opcao) {
            case 1:
                jogarPeca();
                break;
            case 2:
                reservarPeca();
                break;
            case 3:
                usarPecaReservada();
                break;
            case 0:
                printf("👋 Saindo do sistema. Fim da simulação.\n");
                break;
            default:
                printf("⚠️ Opção inválida. Tente novamente.\n");
                break;
        }
        
        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }

    } while (opcao != 0);

    return 0;
}

// -------------------------------------------------------------------
// FUNÇÕES AUXILIARES E DE CONTROLE DE PEÇAS
// -------------------------------------------------------------------

/**
 * @brief Exibe o menu de opções para o jogador.
 */
void exibirMenu() {
    printf("\n--- OPÇÕES DE AÇÃO ---\n");
    printf(" [1] Jogar Peça (Remove da Fila)\n");
    printf(" [2] Reservar Peça (Fila -> Pilha)\n");
    printf(" [3] Usar Peça Reservada (Remove da Pilha)\n");
    printf(" [0] Sair\n");
    printf("------------------------\n");
}

/**
 * @brief Gera uma nova peça com um tipo aleatório e um ID único.
 */
Peca gerarPeca() {
    Peca novaPeca;
    char tipos[] = {'I', 'O', 'T', 'L', 'S', 'Z', 'J'};
    int numTipos = 7;
    
    novaPeca.nome = tipos[rand() % numTipos]; 
    novaPeca.id = proximoId++; 
    return novaPeca;
}

/**
 * @brief Simula o ato de jogar uma peça (remove da fila) e substitui por uma nova.
 */
void jogarPeca() {
    if (isEmptyFila()) {
        printf("🚫 Ação FALHOU: Fila vazia. Não há peças para jogar.\n");
        return;
    }
    
    // Remove a peça da frente da fila
    Peca pecaJogada = dequeue(); 
    printf("➡️ Ação 1: Peça [%c %d] JOGADA e removida do jogo.\n", pecaJogada.nome, pecaJogada.id);
    
    // Uma nova peça é automaticamente gerada e adicionada ao final da fila (Requisito)
    enqueue(gerarPeca());
}

/**
 * @brief Move a peça da frente da fila para o topo da pilha de reserva.
 */
void reservarPeca() {
    if (isEmptyFila()) {
        printf("🚫 Ação FALHOU: Fila vazia. Não há peça para reservar.\n");
        return;
    }
    
    if (isFullPilha()) {
        printf("🚫 Ação FALHOU: Pilha de reserva cheia (%d). Use uma peça primeiro.\n", CAPACIDADE_PILHA);
        return;
    }
    
    // 1. Remove (dequeue) a peça da frente da fila
    Peca pecaReserva = dequeue(); 
    printf("➡️ Ação 2: Peça [%c %d] removida da FILA.\n", pecaReserva.nome, pecaReserva.id);
    
    // 2. Insere (push) a peça no topo da pilha
    push(pecaReserva); 
    
    // 3. Adiciona uma nova peça ao final da fila (mantendo o tamanho)
    enqueue(gerarPeca());
}

/**
 * @brief Simula o uso de uma peça reservada (remove do topo da pilha).
 */
void usarPecaReservada() {
    if (isEmptyPilha()) {
        printf("🚫 Ação FALHOU: Pilha de reserva vazia. Não há peças reservadas para usar.\n");
        return;
    }
    
    // Remove (pop) a peça do topo da pilha (LIFO)
    Peca pecaUsada = pop(); 
    printf("➡️ Ação 3: Peça [%c %d] USADA e removida da reserva.\n", pecaUsada.nome, pecaUsada.id);
    
    // Não é gerada uma nova peça para a FILA, pois a fila só é preenchida
    // quando uma peça dela é removida (jogar ou reservar).
}

// -------------------------------------------------------------------
// FUNÇÕES DA FILA CIRCULAR (FIFO)
// -------------------------------------------------------------------

int isFullFila() {
    return (frente == (tras + 1) % TAMANHO_FILA); 
}

int isEmptyFila() {
    return (frente == -1); 
}

void inicializarFila() {
    printf("⏳ Inicializando fila com %d peças...\n", TAMANHO_FILA);
    for (int i = 0; i < TAMANHO_FILA; i++) {
        // Enqueue inicial para preencher
        if (isEmptyFila()) {
            frente = 0;
        }
        tras = (tras + 1) % TAMANHO_FILA;
        filaPecas[tras] = gerarPeca();
    }
}

/**
 * @brief Adiciona um elemento ao final da fila.
 */
void enqueue(Peca novaPeca) {
    if (isFullFila()) {
        // Esta condição não deve ocorrer após a inicialização se sempre fizermos
        // dequeue e enqueue juntos, mas é uma boa prática.
        printf("🚫 ENQUEUE: Fila cheia.\n");
        return;
    } 
    
    if (isEmptyFila()) {
        frente = 0;
    }
    
    tras = (tras + 1) % TAMANHO_FILA;
    filaPecas[tras] = novaPeca;
    
    printf("   [INFO] Peça [%c %d] adicionada à Fila.\n", novaPeca.nome, novaPeca.id);
}

/**
 * @brief Remove e retorna o elemento da frente da fila.
 */
Peca dequeue() {
    // Não precisa checar isEmpty aqui, pois é checado nas funções de ação
    Peca pecaRemovida = filaPecas[frente]; 
    
    if (frente == tras) {
        frente = -1;
        tras = -1; // Fila volta ao estado vazia
    } else {
        frente = (frente + 1) % TAMANHO_FILA;
    }
    
    return pecaRemovida;
}

/**
 * @brief Exibe o estado atual da fila de peças.
 */
void exibirFila() {
    printf("\n--- FILA DE PEÇAS FUTURAS (FIFO, Capacidade %d) ---\n", TAMANHO_FILA);
    
    if (isEmptyFila()) {
        printf("Fila: [ VAZIA ]\n");
        return;
    }
    
    int i = frente;
    
    printf("Fila (Frente -> Traseira): ");
    
    do {
        printf("[%c %d] ", filaPecas[i].nome, filaPecas[i].id);
        i = (i + 1) % TAMANHO_FILA; 
    } while (i != (tras + 1) % TAMANHO_FILA);

    printf("\n");
}

// -------------------------------------------------------------------
// FUNÇÕES DA PILHA (LIFO)
// -------------------------------------------------------------------

/**
 * @brief Verifica se a pilha está cheia.
 */
int isFullPilha() {
    // A pilha está cheia se o topo for o último índice do vetor.
    return (topo == CAPACIDADE_PILHA - 1);
}

/**
 * @brief Verifica se a pilha está vazia.
 */
int isEmptyPilha() {
    // A pilha está vazia se o topo for -1.
    return (topo == -1);
}

/**
 * @brief Insere (empilha) uma peça no topo da pilha.
 */
void push(Peca pecaReservada) {
    if (isFullPilha()) {
        printf("🚫 PUSH: Pilha cheia.\n");
        return;
    }
    
    // 1. Incrementa o topo
    topo++;
    // 2. Insere o elemento no novo topo
    pilhaReserva[topo] = pecaReservada;
    
    printf("   [INFO] Peça [%c %d] reservada no TOPO da Pilha.\n", pecaReservada.nome, pecaReservada.id);
}

/**
 * @brief Remove (desempilha) e retorna o elemento do topo da pilha.
 */
Peca pop() {
    // Não precisa checar isEmpty aqui, pois é checado na função de ação
    
    // 1. Pega o elemento do topo
    Peca pecaRemovida = pilhaReserva[topo];
    
    // 2. Decrementa o topo (o elemento anterior se torna o topo)
    topo--;
    
    return pecaRemovida;
}

/**
 * @brief Exibe o estado atual da pilha de reserva.
 */
void exibirPilha() {
    printf("\n--- PILHA DE RESERVA (LIFO, Capacidade %d) ---\n", CAPACIDADE_PILHA);
    
    if (isEmptyPilha()) {
        printf("Pilha: [ VAZIA ]\n");
        return;
    }

    printf("Pilha (Topo -> Base): ");
    
    // Percorre do topo (topo) até a base (0)
    for (int i = topo; i >= 0; i--) {
        printf("[%c %d] ", pilhaReserva[i].nome, pilhaReserva[i].id);
    }
    printf("\n");
}