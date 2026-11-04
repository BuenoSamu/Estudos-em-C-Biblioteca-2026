#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TEXTO 120
#define MAX_FILA 3

typedef struct
{
    int codigosClientes[MAX_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

typedef struct Cliente
{
    int codigo;
    char dados[TAM_TEXTO];
    int codigoLivroEmprestado; 
    struct Cliente *prox;
} Cliente;

typedef struct Livro
{
    int codigo;
    char descricao[TAM_TEXTO];
    int estoque;
    Fila filaEspera;
    struct Livro *prox;
} Livro;

typedef struct Historico
{
    char operacao[220];
    struct Historico *prox;
} Historico;

void limparEntrada(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int lerInteiro(const char *mensagem, int *valor)
{
    printf("%s", mensagem);

    if (scanf("%d", valor) != 1)
    {
        limparEntrada();
        printf("Entrada invalida. Digite um numero inteiro.\n");
        return 0;
    }

    limparEntrada();
    return 1;
}

void lerTexto(const char *mensagem, char texto[], int tamanho)
{
    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL)
    {
        texto[0] = '\0';
        return;
    }

    texto[strcspn(texto, "\n")] = '\0';
}

void inicializarFila(Fila *fila)
{
    fila->inicio = 0;
    fila->fim = -1;
    fila->quantidade = 0;
}

Cliente *buscarCliente(Cliente *inicio, int codigo)
{
    Cliente *atual = inicio;

    while (atual != NULL)
    {
        if (atual->codigo == codigo)
            return atual;

        atual = atual->prox;
    }

    return NULL;
}

Livro *buscarLivro(Livro *inicio, int codigo)
{
    Livro *atual = inicio;

    while (atual != NULL)
    {
        if (atual->codigo == codigo)
            return atual;

        atual = atual->prox;
    }

    return NULL;
}

void empilharHistorico(Historico **topo, const char *mensagem)
{
    Historico *novo = malloc(sizeof(Historico));

    if (novo == NULL)
    {
        printf("Aviso: nao foi possivel registrar esta operacao no historico.\n");
        return;
    }

    snprintf(novo->operacao, sizeof(novo->operacao), "%s", mensagem);
    novo->prox = *topo;
    *topo = novo;
}

void mostrarHistorico(Historico *topo)
{
    printf("\n--- HISTORICO DE OPERACOES (MAIS RECENTE PRIMEIRO) ---\n");

    if (topo == NULL)
    {
        printf("Nenhuma operacao registrada.\n");
        return;
    }

    while (topo != NULL)
    {
        printf("- %s\n", topo->operacao);
        topo = topo->prox;
    }
}

int cadastrarCliente(Cliente **inicio, Historico **historico)
{
    int codigo;
    Cliente *novo;
    char registro[220];

    if (!lerInteiro("Codigo do cliente (positivo): ", &codigo))
        return 0;

    if (codigo <= 0)
    {
        printf("O codigo deve ser maior que zero.\n");
        return 0;
    }

    if (buscarCliente(*inicio, codigo) != NULL)
    {
        printf("Ja existe um cliente com esse codigo.\n");
        return 0;
    }

    novo = malloc(sizeof(Cliente));

    if (novo == NULL)
    {
        printf("Erro ao alocar memoria para o cliente.\n");
        return 0;
    }

    novo->codigo = codigo;
    lerTexto("Nome e informacoes do cliente: ", novo->dados, TAM_TEXTO);
    novo->codigoLivroEmprestado = -1;
    novo->prox = NULL;

    if (*inicio == NULL)
    {
        *inicio = novo;
    }
    else
    {
        Cliente *atual = *inicio;
        while (atual->prox != NULL)
            atual = atual->prox;

        atual->prox = novo;
    }

    snprintf(registro, sizeof(registro), "Cadastro de cliente - codigo %d", codigo);
    empilharHistorico(historico, registro);

    printf("Cliente cadastrado com sucesso!\n");
    return 1;
}

void listarClientes(Cliente *inicio)
{
    printf("\n--- CLIENTES CADASTRADOS ---\n");

    if (inicio == NULL)
    {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    while (inicio != NULL)
    {
        printf("\nCodigo: %d\n", inicio->codigo);
        printf("Dados: %s\n", inicio->dados);

        if (inicio->codigoLivroEmprestado == -1)
            printf("Emprestimo: nenhum\n");
        else
            printf("Livro emprestado: %d\n", inicio->codigoLivroEmprestado);

        inicio = inicio->prox;
    }
}

int cadastrarLivro(Livro **inicio, Historico **historico)
{
    int codigo;
    int estoque;
    Livro *novo;
    char registro[220];

    if (!lerInteiro("Codigo do livro (positivo): ", &codigo))
        return 0;

    if (codigo <= 0)
    {
        printf("O codigo deve ser maior que zero.\n");
        return 0;
    }

    if (buscarLivro(*inicio, codigo) != NULL)
    {
        printf("Ja existe um livro com esse codigo.\n");
        return 0;
    }

    if (!lerInteiro("Quantidade em estoque: ", &estoque))
        return 0;

    if (estoque < 0)
    {
        printf("O estoque nao pode ser negativo.\n");
        return 0;
    }

    novo = malloc(sizeof(Livro));

    if (novo == NULL)
    {
        printf("Erro ao alocar memoria para o livro.\n");
        return 0;
    }

    novo->codigo = codigo;
    lerTexto("Descricao/informacoes do livro: ", novo->descricao, TAM_TEXTO);
    novo->estoque = estoque;
    inicializarFila(&novo->filaEspera);
    novo->prox = NULL;

    if (*inicio == NULL)
    {
        *inicio = novo;
    }
    else
    {
        Livro *atual = *inicio;
        while (atual->prox != NULL)
            atual = atual->prox;

        atual->prox = novo;
    }

    snprintf(registro, sizeof(registro), "Cadastro de livro - codigo %d", codigo);
    empilharHistorico(historico, registro);

    printf("Livro cadastrado com sucesso!\n");
    return 1;
}

void listarLivros(Livro *inicio)
{
    printf("\n--- LIVROS CADASTRADOS ---\n");

    if (inicio == NULL)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    while (inicio != NULL)
    {
        printf("\nCodigo: %d\n", inicio->codigo);
        printf("Descricao: %s\n", inicio->descricao);
        printf("Exemplares disponiveis: %d\n", inicio->estoque);
        printf("Clientes na fila: %d\n", inicio->filaEspera.quantidade);
        inicio = inicio->prox;
    }
}

int inserirNaFilaEspera(Fila *fila, int codigoCliente)
{
    int i;

    if (fila->quantidade >= MAX_FILA)
    {
        printf("Fila de espera cheia!\n");
        return 0;
    }

    for (i = 0; i < fila->quantidade; i++)
    {
        int posicao = (fila->inicio + i) % MAX_FILA;

        if (fila->codigosClientes[posicao] == codigoCliente)
        {
            printf("Este cliente ja esta na fila deste livro.\n");
            return 0;
        }
    }

    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->codigosClientes[fila->fim] = codigoCliente;
    fila->quantidade++;

    return 1;
}

int retirarDaFila(Fila *fila)
{
    int codigo;

    if (fila->quantidade == 0)
        return -1;

    codigo = fila->codigosClientes[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->quantidade--;

    if (fila->quantidade == 0)
        inicializarFila(fila);

    return codigo;
}

void consultarFilaEspera(Livro *livro, Cliente *clientes)
{
    int i;

    if (livro == NULL)
    {
        printf("Livro nao encontrado.\n");
        return;
    }

    printf("\n--- FILA DO LIVRO %d - %s ---\n",
           livro->codigo, livro->descricao);

    if (livro->filaEspera.quantidade == 0)
    {
        printf("Nao ha clientes aguardando.\n");
        return;
    }

    for (i = 0; i < livro->filaEspera.quantidade; i++)
    {
        int posicao = (livro->filaEspera.inicio + i) % MAX_FILA;
        int codigo = livro->filaEspera.codigosClientes[posicao];
        Cliente *cliente = buscarCliente(clientes, codigo);

        printf("%d - ", i + 1);

        if (cliente != NULL)
            printf("%s (codigo %d)\n", cliente->dados, cliente->codigo);
        else
            printf("Cliente codigo %d\n", codigo);
    }
}

void realizarEmprestimo(Livro *livros, Cliente *clientes,
                        Historico **historico)
{
    int codigoLivro;
    int codigoCliente;
    Livro *livro;
    Cliente *cliente;
    char registro[220];

    if (!lerInteiro("Codigo do livro: ", &codigoLivro) ||
        !lerInteiro("Codigo do cliente: ", &codigoCliente))
        return;

    livro = buscarLivro(livros, codigoLivro);
    cliente = buscarCliente(clientes, codigoCliente);

    if (livro == NULL || cliente == NULL)
    {
        printf("Livro ou cliente nao encontrado. Nada foi alterado.\n");
        return;
    }

    if (cliente->codigoLivroEmprestado != -1)
    {
        printf("Este cliente ja possui um livro emprestado.\n");
        return;
    }

    if (livro->estoque == 0)
    {
        char resposta;

        printf("Livro sem estoque. Deseja entrar na fila de espera? (S/N): ");
        if (scanf(" %c", &resposta) != 1)
        {
            limparEntrada();
            printf("Resposta invalida.\n");
            return;
        }
        limparEntrada();

        if (resposta == 'S' || resposta == 's')
        {
            if (inserirNaFilaEspera(&livro->filaEspera, cliente->codigo))
            {
                snprintf(registro, sizeof(registro),
                         "Reserva - cliente %d - livro %d",
                         cliente->codigo, livro->codigo);
                empilharHistorico(historico, registro);
                printf("Cliente adicionado a fila de espera.\n");
            }
        }
        else
        {
            printf("Reserva nao realizada.\n");
        }
        return;
    }

    if (livro->filaEspera.quantidade > 0)
    {
        printf("Ha clientes aguardando este livro. Entre na fila para respeitar a ordem.\n");
        if (inserirNaFilaEspera(&livro->filaEspera, cliente->codigo))
        {
            snprintf(registro, sizeof(registro),
                     "Reserva - cliente %d - livro %d",
                     cliente->codigo, livro->codigo);
            empilharHistorico(historico, registro);
        }
        return;
    }

    livro->estoque--;
    cliente->codigoLivroEmprestado = livro->codigo;

    snprintf(registro, sizeof(registro),
             "Emprestimo - cliente %d - livro %d",
             cliente->codigo, livro->codigo);
    empilharHistorico(historico, registro);

    printf("Emprestimo realizado. Estoque atual: %d\n", livro->estoque);
}

void realizarDevolucao(Livro *livros, Cliente *clientes,
                       Historico **historico)
{
    int codigoCliente;
    Cliente *cliente;
    Livro *livro;
    char registro[220];

    if (!lerInteiro("Codigo do cliente: ", &codigoCliente))
        return;

    cliente = buscarCliente(clientes, codigoCliente);

    if (cliente == NULL)
    {
        printf("Cliente nao encontrado.\n");
        return;
    }

    if (cliente->codigoLivroEmprestado == -1)
    {
        printf("Este cliente nao possui livro emprestado.\n");
        return;
    }

    livro = buscarLivro(livros, cliente->codigoLivroEmprestado);

    if (livro == NULL)
    {
        printf("Livro relacionado ao emprestimo nao encontrado.\n");
        return;
    }

    livro->estoque++;
    cliente->codigoLivroEmprestado = -1;

    snprintf(registro, sizeof(registro),
             "Devolucao - cliente %d - livro %d",
             cliente->codigo, livro->codigo);
    empilharHistorico(historico, registro);

    printf("Devolucao realizada com sucesso.\n");

    if (livro->filaEspera.quantidade > 0)
    {
        int codigoProximo = livro->filaEspera.codigosClientes[
            livro->filaEspera.inicio
        ];
        Cliente *proximo = buscarCliente(clientes, codigoProximo);

        printf("Proximo cliente da fila: codigo %d", codigoProximo);

        if (proximo != NULL)
            printf(" - %s", proximo->dados);

        printf("\n");

        codigoProximo = retirarDaFila(&livro->filaEspera);

        if (proximo != NULL && proximo->codigoLivroEmprestado == -1)
        {
            livro->estoque--;
            proximo->codigoLivroEmprestado = livro->codigo;

            snprintf(registro, sizeof(registro),
                     "Emprestimo por atendimento da fila - cliente %d - livro %d",
                     proximo->codigo, livro->codigo);
            empilharHistorico(historico, registro);

            printf("Exemplar destinado ao cliente %d.\n", proximo->codigo);
        }
        else
        {
            printf("O cliente chamado nao pode receber o exemplar.\n");
        }
    }
    else
    {
        printf("Nao ha clientes na fila. Estoque atual: %d\n", livro->estoque);
    }
}

void consultarEmprestimos(Cliente *clientes, Livro *livros)
{
    int encontrou = 0;

    printf("\n--- EMPRESTIMOS ATIVOS ---\n");

    while (clientes != NULL)
    {
        if (clientes->codigoLivroEmprestado != -1)
        {
            Livro *livro = buscarLivro(livros, clientes->codigoLivroEmprestado);

            printf("Cliente %d - %s | Livro %d",
                   clientes->codigo, clientes->dados,
                   clientes->codigoLivroEmprestado);

            if (livro != NULL)
                printf(" - %s", livro->descricao);

            printf("\n");
            encontrou = 1;
        }

        clientes = clientes->prox;
    }

    if (!encontrou)
        printf("Nenhum emprestimo ativo.\n");
}

void consultarCliente(Cliente *clientes)
{
    int codigo;
    Cliente *cliente;

    if (!lerInteiro("Codigo do cliente: ", &codigo))
        return;

    cliente = buscarCliente(clientes, codigo);

    if (cliente == NULL)
        printf("Cliente nao encontrado.\n");
    else
        printf("Cliente %d: %s\n", cliente->codigo, cliente->dados);
}

void consultarLivro(Livro *livros)
{
    int codigo;
    Livro *livro;

    if (!lerInteiro("Codigo do livro: ", &codigo))
        return;

    livro = buscarLivro(livros, codigo);

    if (livro == NULL)
        printf("Livro nao encontrado.\n");
    else
    {
        printf("Livro %d: %s\n", livro->codigo, livro->descricao);
        printf("Estoque: %d\n", livro->estoque);
        printf("Na fila: %d\n", livro->filaEspera.quantidade);
    }
}

void liberarClientes(Cliente *inicio)
{
    while (inicio != NULL)
    {
        Cliente *temporario = inicio;
        inicio = inicio->prox;
        free(temporario);
    }
}

void liberarLivros(Livro *inicio)
{
    while (inicio != NULL)
    {
        Livro *temporario = inicio;
        inicio = inicio->prox;
        free(temporario);
    }
}

void liberarHistorico(Historico *topo)
{
    while (topo != NULL)
    {
        Historico *temporario = topo;
        topo = topo->prox;
        free(temporario);
    }
}


int menu(void)
{
    int opcao;

    printf("\n========== SISTEMA DE BIBLIOTECA - V8 ==========\n");
    printf("1  - Cadastrar cliente\n");
    printf("2  - Cadastrar livro\n");
    printf("3  - Listar clientes\n");
    printf("4  - Listar livros\n");
    printf("5  - Buscar cliente\n");
    printf("6  - Buscar livro\n");
    printf("7  - Realizar emprestimo\n");
    printf("8  - Realizar devolucao\n");
    printf("9  - Consultar emprestimos\n");
    printf("10 - Exibir historico de operacoes\n");
    printf("11 - Consultar fila de espera de um livro\n");
    printf("0  - Sair\n");
    printf("================================================\n");

    if (!lerInteiro("Escolha uma opcao: ", &opcao))
        return -1;

    return opcao;
}

int main(void)
{
    Cliente *inicioClientes = NULL;
    Livro *inicioLivros = NULL;
    Historico *topoHistorico = NULL;
    int opcao;

    do
    {
        opcao = menu();

        switch (opcao)
        {
            case 1:
                cadastrarCliente(&inicioClientes, &topoHistorico);
                break;

            case 2:
                cadastrarLivro(&inicioLivros, &topoHistorico);
                break;

            case 3:
                listarClientes(inicioClientes);
                break;

            case 4:
                listarLivros(inicioLivros);
                break;

            case 5:
                consultarCliente(inicioClientes);
                break;

            case 6:
                consultarLivro(inicioLivros);
                break;

            case 7:
                realizarEmprestimo(inicioLivros, inicioClientes,
                                   &topoHistorico);
                break;

            case 8:
                realizarDevolucao(inicioLivros, inicioClientes,
                                  &topoHistorico);
                break;

            case 9:
                consultarEmprestimos(inicioClientes, inicioLivros);
                break;

            case 10:
                mostrarHistorico(topoHistorico);
                break;

            case 11:
            {
                int codigo;
                Livro *livro;

                if (lerInteiro("Codigo do livro: ", &codigo))
                {
                    livro = buscarLivro(inicioLivros, codigo);
                    consultarFilaEspera(livro, inicioClientes);
                }
                break;
            }

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    liberarClientes(inicioClientes);
    liberarLivros(inicioLivros);
    liberarHistorico(topoHistorico);

    return 0;
}
