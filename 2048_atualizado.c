
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 27
#define MAX_RANK 10
#define RANK_FILE "ranking.dat"

// --- DEFINIÇÕES DE CORES ANSI ---
#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"

typedef struct 
{
    char nome[MAX_NOME];
    int pontos; 
} Ranking;

typedef struct 
{
    int n; 
    int **tab; 
    int pontos; 
    int desfazer; 
    int trocas; 
    char nome[MAX_NOME];
    int **ultimaJogada; 
    int pontosAnterior; 
} Jogo;

int **criarMatriz(int n) 
{
    int **m = (int **) malloc(sizeof(int *) * n);
    for (int i = 0; i < n; i++) 
    {
        m[i] = (int *) malloc(sizeof(int) * n);
    }
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            m[i][j] = 0;
        }
    }
    return m;
}

void liberarMatriz(int **m, int n) 
{
    for (int i = 0; i < n; i++) 
    {
        free(m[i]);
    }
    free(m);
}

void copiarMatriz(int **dest, int **orig, int n) 
{
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            dest[i][j] = orig[i][j];
        }
    }
}

// FUNÇÃO AUXILIAR PARA IMPRIMIR COM CORES DEPENDENDO DO VALOR
void imprimirCorPeca(int valor) {
    if (valor == 0) {
        printf(WHITE "   ." RESET);
    } else if (valor == 2) {
        printf(WHITE "%4d" RESET, valor);
    } else if (valor == 4) {
        printf(YELLOW "%4d" RESET, valor);
    } else if (valor == 8) {
        printf(MAGENTA "%4d" RESET, valor);
    } else if (valor == 16) {
        printf(BLUE "%4d" RESET, valor);
    } else if (valor == 32) {
        printf(CYAN "%4d" RESET, valor);
    } else if (valor == 64) {
        printf(GREEN "%4d" RESET, valor);
    } else if (valor == 128) {
        printf(BOLD RED "%4d" RESET, valor);
    } else if (valor == 256) {
        printf(BOLD YELLOW "%4d" RESET, valor);
    } else if (valor == 512) {
        printf(BOLD MAGENTA "%4d" RESET, valor);
    } else if (valor == 1024) {
        printf(BOLD BLUE "%4d" RESET, valor);
    } else if (valor >= 2048) {
        printf(BOLD GREEN "%4d" RESET, valor);
    }
}

// IMPRESSÃO DA TABELA 
void imprimirJogo(Jogo *j) 
{
    printf("\n");
    printf(BOLD CYAN "    ");
    for (int c = 0; c < j->n; c++) 
    {
        printf("%4d", c + 1);
    }
    printf(RESET "\n");

    for (int i = 0; i < j->n; i++) 
    {
        printf(BOLD CYAN " %c " RESET, 'A' + i);
        for (int k = 0; k < j->n; k++) 
        {
            imprimirCorPeca(j->tab[i][k]);
        }

        if (i == 0) 
        {
            printf(YELLOW "    Pontos: %d" RESET, j->pontos);
        }
        if (i == 2) 
        {
            printf(MAGENTA "    Desfazer: %d" RESET, j->desfazer);
        }
        if (i == 3) 
        {
            printf(CYAN "    Trocas: %d" RESET, j->trocas);
        }
        printf("\n");
    }
    printf(GREEN "\nBom jogo %s! Digite 'voltar' para retornar ao menu.\n" RESET, j->nome);
}

// NOVA PECA COM A JOGADA
void novaPeca(Jogo *j) 
{
    int empty = 0;
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) 
        {
            if (j->tab[i][k] == 0) empty++;
        }
    }
    if (empty == 0) return;
    
    int pos = rand() % empty; 
    int val = (rand() % 100 < 90) ? 2 : 4;
    int count = 0;
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) 
        {
            if (j->tab[i][k] == 0) 
            {
                if (count == pos) 
                {
                    j->tab[i][k] = val;
                    return;
                }
                count++;
            }
        }
    }
}

void salvarUltimaJogada(Jogo *j)
{
    copiarMatriz(j->ultimaJogada, j->tab, j->n);
    j->pontosAnterior = j->pontos;
}

int desfazer(Jogo *j) 
{
    if (j->desfazer <= 0) return 0;
    copiarMatriz(j->tab, j->ultimaJogada, j->n);
    j->pontos = j->pontosAnterior;
    j->desfazer--;
    return 1;
}

int mover(Jogo *j, char dir)
{
    int moved = 0;
    if (dir == 'a') // esquerda
    {
        for (int i = 0; i < j->n; i++) 
        {
            int ultima = 0;
            for (int j1 = 1; j1 < j->n; j1++) 
            {
                if (j->tab[i][j1] == 0) continue;
                int k = j1;
                while (k > ultima && j->tab[i][k - 1] == 0) 
                {
                    j->tab[i][k - 1] = j->tab[i][k];
                    j->tab[i][k] = 0;
                    k--;
                    moved = 1;
                }
                if (k > ultima && j->tab[i][k - 1] == j->tab[i][k]) 
                {
                    j->tab[i][k - 1] *= 2;
                    j->pontos += j->tab[i][k - 1];
                    j->tab[i][k] = 0;
                    ultima = k;
                    moved = 1;
                }
            }
        }
    } 
    else if (dir == 'd') // direita
    {
        for (int i = 0; i < j->n; i++) 
        {
            int ultima = j->n - 1;
            for (int j1 = j->n - 2; j1 >= 0; j1--) 
            {
                if (j->tab[i][j1] == 0) continue;
                int k = j1;
                while (k < ultima && j->tab[i][k + 1] == 0) 
                {
                    j->tab[i][k + 1] = j->tab[i][k];
                    j->tab[i][k] = 0;
                    k++;
                    moved = 1;
                }
                if (k < ultima && j->tab[i][k + 1] == j->tab[i][k]) 
                {
                    j->tab[i][k + 1] *= 2;
                    j->pontos += j->tab[i][k + 1];
                    j->tab[i][k] = 0;
                    ultima = k;
                    moved = 1;
                }
            }
        }
    } 
    else if (dir == 'w') // cima
    {
        for (int j1 = 0; j1 < j->n; j1++) 
        {
            int ultima = 0;
            for (int i = 1; i < j->n; i++) 
            {
                if (j->tab[i][j1] == 0) continue;
                int k = i;
                while (k > ultima && j->tab[k - 1][j1] == 0) 
                {
                    j->tab[k - 1][j1] = j->tab[k][j1];
                    j->tab[k][j1] = 0;
                    k--;
                    moved = 1;
                }
                if (k > ultima && j->tab[k - 1][j1] == j->tab[k][j1]) 
                {
                    j->tab[k - 1][j1] *= 2;
                    j->pontos += j->tab[k - 1][j1];
                    j->tab[k][j1] = 0;
                    ultima = k;
                    moved = 1;
                }
            }
        }
    } 
    else if (dir == 's') // baixo
    {
        for (int j1 = 0; j1 < j->n; j1++) 
        {
            int ultima = j->n - 1;
            for (int i = j->n - 2; i >= 0; i--) 
            {
                if (j->tab[i][j1] == 0) continue;
                int k = i;
                while (k < ultima && j->tab[k + 1][j1] == 0) 
                {
                    j->tab[k + 1][j1] = j->tab[k][j1];
                    j->tab[k][j1] = 0;
                    k++;
                    moved = 1;
                }
                if (k < ultima && j->tab[k + 1][j1] == j->tab[k][j1]) 
                {
                    j->tab[k + 1][j1] *= 2;
                    j->pontos += j->tab[k + 1][j1];
                    j->tab[k][j1] = 0;
                    ultima = k;
                    moved = 1;
                }
            }
        }
    }
    return moved;
}

int trocarPecas(Jogo *j, char *p1, char *p2) 
{
    int li = p1[0] - 'A', ci = p1[1] - '1';
    int l2 = p2[0] - 'A', c2 = p2[1] - '1';

    if (li < 0 || li >= j->n || ci < 0 || ci >= j->n || l2 < 0 || l2 >= j->n || c2 < 0 || c2 >= j->n)
        return 0;
    
    if (j->tab[li][ci] == 0 || j->tab[l2][c2] == 0)
        return 0;
    
    int tmp = j->tab[li][ci];
    j->tab[li][ci] = j->tab[l2][c2];
    j->tab[l2][c2] = tmp;
    return 1;
}

int ganhou(Jogo *j) 
{
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) 
        {
            if (j->tab[i][k] == 2048) return 1;
        }
    }
    return 0;
}

int movimentosPossiveis(Jogo *j) 
{
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) 
        {
            if (j->tab[i][k] == 0) return 1;
        }
    }
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n - 1; k++) 
        {
            if (j->tab[i][k] == j->tab[i][k + 1] || j->tab[k][i] == j->tab[k + 1][i]) return 1;
        }
    }
    return 0;
}

void ajuda()
{
    printf(CYAN "\n--- Comandos ---\n");
    printf(WHITE "w - mover para cima\n");
    printf("a - mover para esquerda\n");
    printf("s - mover para baixo\n");
    printf("d - mover para direita\n");
    printf("u - desfazer movimento\n");
    printf("t pos1 pos2 - trocar duas pecas (ex: t A1 B2)\n");
    printf("voltar - retorna ao menu\n\n" RESET);
}

void salvarJogo(Jogo *j, char *arq) 
{
    FILE *f = fopen(arq, "w");
    if (!f) 
    { 
        printf(RED "Erro ao salvar!\n" RESET); 
        return;
    }
    fprintf(f, "%d %d %d\n", j->n, j->desfazer, j->trocas);
    fprintf(f, "%d %s\n", j->pontos, j->nome);
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) fprintf(f, "%d ", j->tab[i][k]);
        fprintf(f, "\n");
    }
    for (int i = 0; i < j->n; i++) 
    {
        for (int k = 0; k < j->n; k++) fprintf(f, "%d ", j->ultimaJogada[i][k]);
        fprintf(f, "\n");
    }
    fclose(f);
    printf(GREEN "Jogo salvo com sucesso!\n" RESET);
}

int carregarJogo(Jogo *j, char *arq) 
{
    FILE *f = fopen(arq, "r");
    if (!f) 
    { 
        printf(RED "Erro ao carregar!\n" RESET); 
        return 0;
    }
    fscanf(f, "%d %d %d\n", &j->n, &j->desfazer, &j->trocas);
    fscanf(f, "%d %s\n", &j->pontos, j->nome);
    j->tab = criarMatriz(j->n);
    j->ultimaJogada = criarMatriz(j->n);
    for (int i = 0; i < j->n; i++)
        for (int k = 0; k < j->n; k++)
            fscanf(f, "%d", &j->tab[i][k]);
    for (int i = 0; i < j->n; i++)
        for (int k = 0; k < j->n; k++)
            fscanf(f, "%d", &j->ultimaJogada[i][k]);
    fclose(f);
    printf(GREEN "Jogo carregado com sucesso!\n" RESET);
    return 1;
}

void carregarRanking(Ranking rank[3][MAX_RANK]) 
{
    FILE *f = fopen(RANK_FILE, "r");
    if (!f) 
    {
        for (int t = 0; t < 3; t++)
            for (int i = 0; i < MAX_RANK; i++) 
            { 
                strcpy(rank[t][i].nome, "-"); 
                rank[t][i].pontos = 0; 
            }
        return;
    }
    for (int t = 0; t < 3; t++)
        for (int i = 0; i < MAX_RANK; i++)
            fscanf(f, "%27s %d", rank[t][i].nome, &rank[t][i].pontos);
    fclose(f);
}

void salvarRanking(Ranking rank[3][MAX_RANK]) 
{
    FILE *f = fopen(RANK_FILE, "w");
    if (!f) 
    { 
        printf(RED "Erro ao salvar ranking!\n" RESET); 
        return;
    }
    for (int t = 0; t < 3; t++)
        for (int i = 0; i < MAX_RANK; i++)
            fprintf(f, "%s %d\n", rank[t][i].nome, rank[t][i].pontos);
    fclose(f);
}

void atualizarRanking(Ranking rank[3][MAX_RANK], Jogo *j) 
{
    int t = j->n - 4;
    for (int i = 0; i < MAX_RANK; i++) 
    {
        if (j->pontos > rank[t][i].pontos) 
        {
            for (int k = MAX_RANK - 1; k > i; k--)
                rank[t][k] = rank[t][k - 1];
            strcpy(rank[t][i].nome, j->nome);
            rank[t][i].pontos = j->pontos;
            break;
        }
    }
}

// --- MAIN ---
int main() 
{
    srand(time(NULL)); 
    Jogo jogo;
    int jogoEmAndamento = 0;
    Ranking rank[3][MAX_RANK];
    carregarRanking(rank);

    while (1) 
    {
        char opcao[10]; 
        printf(BOLD CYAN "\n=== Bem vindo ao 2048 ===\n" RESET);
        printf(RED "R. " RESET "Sair do Jogo\n");
        printf(GREEN "N. " RESET "Iniciar um novo jogo\n");
        printf(YELLOW "J. " RESET "Continuar o jogo atual\n");
        printf(BLUE "C. " RESET "Carregar um jogo salvo\n");
        printf(MAGENTA "S. " RESET "Salvar o jogo atual\n");
        printf(CYAN "M. " RESET "Mostrar o Ranking\n");
        printf(WHITE "A. " RESET "Ajuda com as instrucoes do jogo\n");
        printf("Escolha a opcao: ");
        scanf("%s", opcao);

        if (opcao[0] == 'R' || opcao[0] == 'r') 
        {
            char confirmacao[10];
            printf(YELLOW "Tem certeza que deseja sair? (S/N): " RESET);
            scanf("%s", confirmacao);
            if (confirmacao[0] == 'S' || confirmacao[0] == 's') 
            {
                if (jogoEmAndamento) 
                {
                    liberarMatriz(jogo.tab, jogo.n);
                    liberarMatriz(jogo.ultimaJogada, jogo.n);
                }
                salvarRanking(rank);
                printf(GREEN "Saindo do jogo...\n" RESET);
                break;
            } 
            else 
            {
                printf("Voltando ao menu...\n");
                continue;
            }
        }
        else if (opcao[0] == 'N' || opcao[0] == 'n') 
        {
            if (jogoEmAndamento) 
            {
                liberarMatriz(jogo.tab, jogo.n);
                liberarMatriz(jogo.ultimaJogada, jogo.n);
            }
            printf("Digite a dimensao do tabuleiro (4 <= n <= 6): ");
            scanf("%d", &jogo.n);
            if (jogo.n < 4 || jogo.n > 6) 
            {
                printf(RED "Dimensao invalida!\n" RESET);
                continue;
            }
            printf("Digite seu nome: ");
            scanf("%s", jogo.nome);
            jogo.tab = criarMatriz(jogo.n);
            jogo.ultimaJogada = criarMatriz(jogo.n);
            jogo.pontos = 0;
            jogo.desfazer = 3;
            jogo.trocas = 3;
            novaPeca(&jogo);
            jogoEmAndamento = 1;
        }
        else if (opcao[0] == 'J' || opcao[0] == 'j') 
        {
            if (!jogoEmAndamento) 
            {
                printf(RED "Nenhum jogo em andamento!\n" RESET);
                continue;
            }
        }
        else if (opcao[0] == 'C' || opcao[0] == 'c') 
        {
            if (jogoEmAndamento) 
            {
                liberarMatriz(jogo.tab, jogo.n);
                liberarMatriz(jogo.ultimaJogada, jogo.n);
            }
            char arq[100];
            printf("Digite o nome do arquivo: ");
            scanf("%s", arq);
            if (carregarJogo(&jogo, arq)) jogoEmAndamento = 1;
            else continue;
        }
        else if (opcao[0] == 'S' || opcao[0] == 's') 
        {
            if (!jogoEmAndamento) 
            {
                printf(RED "Nenhum jogo em andamento!\n" RESET);
                continue;
            }
            char arq[100];
            printf("Digite o nome do arquivo: ");
            scanf("%s", arq);
            salvarJogo(&jogo, arq);
            continue;
        }
        else if (opcao[0] == 'M' || opcao[0] == 'm') 
        {
            for (int t = 0; t < 3; t++) 
            {
                printf(BOLD YELLOW "\nRanking %dx%d:\n" RESET, t + 4, t + 4);
                for (int i = 0; i < MAX_RANK; i++)
                {
                    printf("%d. %s %d\n", i + 1, rank[t][i].nome, rank[t][i].pontos);
                }
            }
            continue;
        }
        else if (opcao[0] == 'A' || opcao[0] == 'a') 
        {
            ajuda();
            continue;
        }
        else 
        {
            printf(RED "Opcao invalida!\n" RESET);
            continue;
        }

        // LOOP PRINCIPAL DO JOGO 
        while (1) 
        {
            imprimirJogo(&jogo);
            if (!movimentosPossiveis(&jogo)) 
            {
                printf(RED "Nao ha mais movimentos possiveis. Fim de jogo!\n" RESET);
                break;
            }
            if (ganhou(&jogo)) 
            {
                printf(BOLD GREEN "Parabens %s, voce ganhou!\n" RESET, jogo.nome);
            }
            
            char cmd[10];
            printf("Digite um comando: ");
            scanf("%s", cmd);
            
            if (strcmp(cmd, "voltar") == 0)
            {
                break;
            }
            else if (cmd[0] == 'w' || cmd[0] == 'a' || cmd[0] == 's' || cmd[0] == 'd') 
            {
                salvarUltimaJogada(&jogo);
                if (!mover(&jogo, cmd[0])) 
                {
                    printf(RED "Movimento invalido!\n" RESET);
                    continue;
                }
                novaPeca(&jogo);
            }
            else if (cmd[0] == 'u') 
            {
                if (!desfazer(&jogo))
                {
                    printf(RED "Voce ainda nao pode desfazer um movimento!\n" RESET);
                }
            }
            else if (cmd[0] == 't') 
            {
                char pos1[3], pos2[3];
                scanf("%s %s", pos1, pos2);
                if (jogo.trocas == 0)
                {
                    printf(RED "Voce nao possui trocas disponiveis!\n" RESET);
                }
                else if (trocarPecas(&jogo, pos1, pos2))
                {
                    jogo.trocas--;
                    printf(GREEN "Troca realizada com sucesso! Trocas restantes: %d\n" RESET, jogo.trocas);
                }
                else
                {
                    printf(RED "Troca invalida!\n" RESET);
                }
            }
            else if (cmd[0] == 'A' || cmd[0] == 'a')
            {
                ajuda();
            }
            else
            {
                printf(RED "Comando invalido!\n" RESET);
            }
        }
        atualizarRanking(rank, &jogo);
        salvarRanking(rank);
    }
    return 0;
}
