#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para a função srand()

// --- Constantes e Definições ---

// Tamanho máximo da fila de peças (Requisito: Fixo em 5)
#define TAMANHO_FILA 5 

// --- Struct ---

/**
 * @brief Estrutura que representa uma peça do Tetris.
 * Contém o nome (tipo) e um identificador único.
 */
typedef struct {
    char nome; // Tipo da peça ('I', 'O', 'T', 'L', 'S', 'Z', 'J')
    int id;    // Identificador único da peça
} Peca;

// --- Variáveis Globais para a Fila ---

Peca filaPecas[TAMANHO_FILA]; // O vetor que armazena as peças
int frente = -1;  // Índice da frente da fila (elemento a ser removido)
int tras = -1;    // Índice da traseira da fila (onde o novo elemento será inserido)
int proximoId = 0; // Contador para gerar IDs únicos para cada nova peça

// --- Protótipos das Funções ---

void inicializarFila();
Peca gerarPeca();
void enqueue(Peca novaPeca);
void dequeue();
void exibirFila();
void exibirMenu();
int isFull();
int isEmpty();


// --- Main (Função Principal) ---

int main() {
    int opcao;
    
    // Inicializa a semente para geração de peças aleatórias
    srand(time(NULL)); 
    
    // 1. Inicializa a fila com 5 peças (preenchendo a fila inicialmente)
    inicializarFila();

    printf("🧱 Simulação da Fila de Peças do Tetris Stack (FIFO) 🧩\n");
    printf("========================================================\n");
    
    // Exibe o estado inicial da fila
    exibirFila(); 

    do {
        exibirMenu();
        printf("➡️ Digite sua opção de ação: ");
        
        // Lê a opção do usuário
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; // Trata entrada inválida
        }
        while (getchar() != '\n'); // Limpa o buffer

        printf("\n"); // Espaçamento

        switch (opcao) {
            case 1:
                // Jogar peça (dequeue)
                dequeue();
                break;
            case 2:
                // Inserir nova peça (enqueue)
                enqueue(gerarPeca());
                break;
            case 0:
                printf("👋 Saindo do sistema. Fim da simulação.\n");
                break;
            default:
                printf("⚠️ Opção inválida. Tente novamente.\n");
                break;
        }
        
        // Exibe o estado atual da fila após cada ação (Requisito)
        if (opcao != 0) {
            exibirFila();
            printf("\nPressione ENTER para continuar...");
            getchar(); // Espera o usuário pressionar Enter
        }

    } while (opcao != 0);

    return 0;
}

// -------------------------------------------------------------------
// IMPLEMENTAÇÃO DAS FUNÇÕES DA FILA
// -------------------------------------------------------------------

/**
 * @brief Verifica se a fila está cheia na lógica da Fila Circular.
 * @return 1 se cheia, 0 caso contrário.
 */
int isFull() {
    // A fila está cheia se a próxima posição da traseira for a frente.
    // % TAMANHO_FILA garante o comportamento circular.
    return (frente == (tras + 1) % TAMANHO_FILA); 
}

/**
 * @brief Verifica se a fila está vazia.
 * @return 1 se vazia, 0 caso contrário.
 */
int isEmpty() {
    // Se frente == -1, a fila está vazia.
    return (frente == -1); 
}

/**
 * @brief Inicializa a fila com um número fixo de peças (5).
 */
void inicializarFila() {
    printf("⏳ Inicializando fila com %d peças...\n", TAMANHO_FILA);
    
    // Apenas insere se o vetor tiver espaço para 5
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enqueue(gerarPeca());
    }
    printf("✅ Fila inicializada.\n");
}

/**
 * @brief Gera uma nova peça com um tipo aleatório e um ID único.
 * @return A struct Peca gerada.
 */
Peca gerarPeca() {
    Peca novaPeca;
    char tipos[] = {'I', 'O', 'T', 'L', 'S', 'Z', 'J'};
    int numTipos = 7;
    
    // Sorteia um tipo de peça aleatoriamente
    novaPeca.nome = tipos[rand() % numTipos]; 
    // Atribui o ID único e incrementa o contador global
    novaPeca.id = proximoId++; 

    return novaPeca;
}

/**
 * @brief Insere uma nova peça no final da fila (Enqueue).
 * @param novaPeca A peça a ser inserida.
 */
void enqueue(Peca novaPeca) {
    if (isFull()) {
        printf("🚫 ENQUEUE FALHOU: A Fila de peças futuras está cheia.\n");
        return;
    } 
    
    // 1. Caso a fila esteja vazia: Frente e Traseira vão para 0
    if (isEmpty()) {
        frente = 0;
    }
    
    // 2. Traseira avança (com comportamento circular)
    tras = (tras + 1) % TAMANHO_FILA;
    
    // 3. Insere a nova peça
    filaPecas[tras] = novaPeca;
    
    printf("➕ ENQUEUE: Peça [%c %d] adicionada ao final da fila (posição %d).\n", 
           novaPeca.nome, novaPeca.id, tras);
}

/**
 * @brief Remove a peça da frente da fila (Dequeue).
 */
void dequeue() {
    if (isEmpty()) {
        printf("🚫 DEQUEUE FALHOU: A Fila de peças futuras está vazia. Não há peças para jogar.\n");
        return;
    }

    // A peça a ser "jogada" (removida)
    Peca pecaJogada = filaPecas[frente]; 
    
    printf("➖ DEQUEUE: Peça [%c %d] jogada da frente da fila (posição %d).\n", 
           pecaJogada.nome, pecaJogada.id, frente);

    // 1. Caso a fila tenha apenas um elemento
    if (frente == tras) {
        frente = -1;
        tras = -1; // Fila volta ao estado vazia
    } else {
        // 2. Frente avança (com comportamento circular)
        frente = (frente + 1) % TAMANHO_FILA;
    }
}

/**
 * @brief Exibe o estado atual da fila de peças.
 */
void exibirFila() {
    printf("\n--- ESTADO ATUAL DA FILA (%s) ---\n", isEmpty() ? "Vazia" : (isFull() ? "Cheia" : "Ocupada"));
    
    if (isEmpty()) {
        printf("Fila de peças: VAZIA\n");
        return;
    }
    
    // 

    int i = frente;
    int count = 0;
    
    printf("Fila de peças: ");
    
    // Loop para percorrer a fila circular do início ao fim
    do {
        // Imprime o elemento
        printf("[%c %d] ", filaPecas[i].nome, filaPecas[i].id);
        
        // Avança o índice (circularmente)
        i = (i + 1) % TAMANHO_FILA; 
        
        // Condição de parada: para quando o índice ultrapassar a traseira (no sentido circular)
    } while (i != (tras + 1) % TAMANHO_FILA);

    printf("\n");
    printf("Frente (Dequeue): [%c %d] (Índice %d) | Traseira (Enqueue): [%c %d] (Índice %d)\n", 
           filaPecas[frente].nome, filaPecas[frente].id, frente,
           filaPecas[tras].nome, filaPecas[tras].id, tras);
    printf("------------------------------------------\n");
}

/**
 * @brief Exibe o menu de opções para o jogador.
 */
void exibirMenu() {
    printf("\n--- OPÇÕES DE AÇÃO ---\n");
    printf(" [1] Jogar Peça (Dequeue)\n");
    printf(" [2] Inserir Nova Peça (Enqueue)\n");
    printf(" [0] Sair\n");
    printf("------------------------\n");
}