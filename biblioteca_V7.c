#include <stdio.h>

#define MAX_LIVROS 3
#define MAX_USUARIOS 3
#define MAX_FILA 3
#define TAM_TEXTO 120

typedef struct
{
    int codigosClientes[MAX_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

typedef struct
{
    int codigo;
    char descricao[TAM_TEXTO];
    int estoque;
    Fila filaEspera;
} Livro;

typedef struct
{
    int codigo;
    char dados[TAM_TEXTO];
    int codigoLivroEmprestado;
} Usuario;

Livro livros[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];

/* Limpa os caracteres restantes da linha de entrada. */
void limparEntrada(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
    }
}

int menu(void)
{
    int escolha;

    printf("\n========== SISTEMA DE BIBLIOTECA ==========\n");
    printf("1 - Cadastrar cliente\n");
    printf("2 - Cadastrar livro\n");
    printf("3 - Listar clientes\n");
    printf("4 - Listar livros\n");
    printf("5 - Realizar emprestimo\n");
    printf("6 - Realizar devolucao\n");
    printf("7 - Consultar emprestimos\n");
    printf("8 - Consultar fila de espera\n");
    printf("9 - Buscar livro\n");
    printf("0 - Sair\n");
    printf("===========================================\n");
    printf("Escolha uma opcao: ");

    if (scanf("%d", &escolha) != 1)
    {
        limparEntrada();
        return -1;
    }

    limparEntrada();
    return escolha;
}

void inicializarFila(Fila *fila)
{
    fila->inicio = 0;
    fila->fim = -1;
    fila->quantidade = 0;
}

int buscarLivro(Livro livros[], int qtdLivros, int codigo)
{
    for (int i = 0; i < qtdLivros; i++)
    {
        if (livros[i].codigo == codigo)
        {
            return i;
        }
    }

    return -1;
}

int buscarUsuario(Usuario usuarios[], int qtdUsuarios, int codigo)
{
    for (int i = 0; i < qtdUsuarios; i++)
    {
        if (usuarios[i].codigo == codigo)
        {
            return i;
        }
    }

    return -1;
}

int cadastrarUsuario(Usuario usuarios[], int qtdUsuarios)
{
    int codigo;

    if (qtdUsuarios >= MAX_USUARIOS)
    {
        printf("\nLimite de clientes atingido!\n");
        return qtdUsuarios;
    }

    printf("\n--- CADASTRAR CLIENTE ---\n");
    printf("Digite o codigo do cliente: ");

    if (scanf("%d", &codigo) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return qtdUsuarios;
    }
    limparEntrada();

    while (codigo <= 0 || buscarUsuario(usuarios, qtdUsuarios, codigo) != -1)
    {
        printf("Codigo invalido ou ja cadastrado!\n");
        printf("Digite outro codigo: ");

        if (scanf("%d", &codigo) != 1)
        {
            limparEntrada();
            printf("Cadastro cancelado.\n");
            return qtdUsuarios;
        }
        limparEntrada();
    }

    usuarios[qtdUsuarios].codigo = codigo;

    printf("Digite o nome e outras informacoes do cliente: ");
    if (fgets(usuarios[qtdUsuarios].dados, TAM_TEXTO, stdin) == NULL)
    {
        usuarios[qtdUsuarios].dados[0] = '\0';
    }

    usuarios[qtdUsuarios].codigoLivroEmprestado = -1;

    qtdUsuarios++;
    printf("Cliente cadastrado com sucesso!\n");

    return qtdUsuarios;
}

int cadastrarLivro(Livro livros[], int qtdLivros)
{
    int codigo;
    int estoque;

    if (qtdLivros >= MAX_LIVROS)
    {
        printf("\nLimite de livros atingido!\n");
        return qtdLivros;
    }

    printf("\n--- CADASTRAR LIVRO ---\n");
    printf("Digite o codigo do livro: ");

    if (scanf("%d", &codigo) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return qtdLivros;
    }
    limparEntrada();

    while (codigo <= 0 || buscarLivro(livros, qtdLivros, codigo) != -1)
    {
        printf("Codigo invalido ou ja cadastrado!\n");
        printf("Digite outro codigo: ");

        if (scanf("%d", &codigo) != 1)
        {
            limparEntrada();
            printf("Cadastro cancelado.\n");
            return qtdLivros;
        }
        limparEntrada();
    }

    livros[qtdLivros].codigo = codigo;

    printf("Digite a descricao do livro: ");
    if (fgets(livros[qtdLivros].descricao, TAM_TEXTO, stdin) == NULL)
    {
        livros[qtdLivros].descricao[0] = '\0';
    }

    printf("Digite a quantidade em estoque: ");

    if (scanf("%d", &estoque) != 1)
    {
        limparEntrada();
        printf("Estoque invalido. Cadastro cancelado.\n");
        return qtdLivros;
    }
    limparEntrada();

    while (estoque < 0)
    {
        printf("O estoque nao pode ser negativo. Digite novamente: ");

        if (scanf("%d", &estoque) != 1)
        {
            limparEntrada();
            printf("Cadastro cancelado.\n");
            return qtdLivros;
        }
        limparEntrada();
    }

    livros[qtdLivros].estoque = estoque;
    inicializarFila(&livros[qtdLivros].filaEspera);

    qtdLivros++;
    printf("Livro cadastrado com sucesso!\n");

    return qtdLivros;
}

void listarUsuarios(Usuario usuarios[], int qtdUsuarios)
{
    printf("\n--- CLIENTES CADASTRADOS ---\n");

    if (qtdUsuarios == 0)
    {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    for (int i = 0; i < qtdUsuarios; i++)
    {
        printf("\nCodigo: %d\n", usuarios[i].codigo);
        printf("Dados: %s", usuarios[i].dados);
        if (usuarios[i].codigoLivroEmprestado == -1)
        {
            printf("Emprestimo: nenhum\n");
        }
        else
        {
            printf("Codigo do livro emprestado: %d\n",
                   usuarios[i].codigoLivroEmprestado);
        }
    }
}

void listarLivros(Livro livros[], int qtdLivros)
{
    printf("\n--- LIVROS CADASTRADOS ---\n");

    if (qtdLivros == 0)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    for (int i = 0; i < qtdLivros; i++)
    {
        printf("\nCodigo: %d\n", livros[i].codigo);
        printf("Descricao: %s", livros[i].descricao);
        printf("Exemplares disponiveis: %d\n", livros[i].estoque);
        printf("Clientes na fila: %d\n",
               livros[i].filaEspera.quantidade);
    }
}

/* Insere no final da fila circular, respeitando FIFO. */
int enfileirarCliente(Fila *fila, int codigoCliente)
{
    if (fila->quantidade >= MAX_FILA)
    {
        printf("A fila de espera esta cheia!\n");
        return 0;
    }

    for (int i = 0; i < fila->quantidade; i++)
    {
        int posicao = (fila->inicio + i) % MAX_FILA;

        if (fila->codigosClientes[posicao] == codigoCliente)
        {
            printf("Este cliente ja esta na fila deste livro!\n");
            return 0;
        }
    }

    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->codigosClientes[fila->fim] = codigoCliente;
    fila->quantidade++;

    printf("Cliente adicionado ao final da fila de espera.\n");
    return 1;
}

/* Remove e retorna o cliente que esta no inicio da fila. */
int desenfileirarCliente(Fila *fila)
{
    int codigoCliente;

    if (fila->quantidade == 0)
    {
        return -1;
    }

    codigoCliente = fila->codigosClientes[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->quantidade--;

    if (fila->quantidade == 0)
    {
        inicializarFila(fila);
    }

    return codigoCliente;
}

void listarFila(Fila fila, Usuario usuarios[], int qtdUsuarios)
{
    if (fila.quantidade == 0)
    {
        printf("Nao ha clientes aguardando este livro.\n");
        return;
    }

    printf("\n--- FILA DE ESPERA (ORDEM FIFO) ---\n");

    for (int i = 0; i < fila.quantidade; i++)
    {
        int posicao = (fila.inicio + i) % MAX_FILA;
        int codigo = fila.codigosClientes[posicao];
        int indice = buscarUsuario(usuarios, qtdUsuarios, codigo);

        printf("%d lugar - ", i + 1);

        if (indice != -1)
        {
            printf("Codigo: %d | Dados: %s",
                   usuarios[indice].codigo,
                   usuarios[indice].dados);
        }
        else
        {
            printf("Cliente de codigo %d\n", codigo);
        }
    }
}

int emprestarLivro(Livro *livro, Usuario *usuario)
{
    if (livro == NULL || usuario == NULL)
    {
        return 0;
    }

    if (livro->estoque <= 0 || usuario->codigoLivroEmprestado != -1)
    {
        return 0;
    }

    livro->estoque--;
    usuario->codigoLivroEmprestado = livro->codigo;

    return 1;
}

int devolverLivro(Livro *livro, Usuario *usuario)
{
    if (livro == NULL || usuario == NULL)
    {
        return 0;
    }

    if (usuario->codigoLivroEmprestado != livro->codigo)
    {
        return 0;
    }

    livro->estoque++;
    usuario->codigoLivroEmprestado = -1;

    return 1;
}

void realizarEmprestimo(Livro livros[], int qtdLivros,
                        Usuario usuarios[], int qtdUsuarios)
{
    int codigoLivro;
    int codigoUsuario;
    int indiceLivro;
    int indiceUsuario;

    printf("\n--- REALIZAR EMPRESTIMO ---\n");

    if (qtdLivros == 0 || qtdUsuarios == 0)
    {
        printf("Cadastre pelo menos um livro e um cliente.\n");
        return;
    }

    printf("Codigo do livro: ");
    if (scanf("%d", &codigoLivro) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return;
    }

    printf("Codigo do cliente: ");
    if (scanf("%d", &codigoUsuario) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return;
    }
    limparEntrada();

    indiceLivro = buscarLivro(livros, qtdLivros, codigoLivro);
    indiceUsuario = buscarUsuario(usuarios, qtdUsuarios, codigoUsuario);

    if (indiceLivro == -1)
    {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (indiceUsuario == -1)
    {
        printf("Cliente nao encontrado!\n");
        return;
    }

    if (usuarios[indiceUsuario].codigoLivroEmprestado != -1)
    {
        printf("Este cliente ja possui um livro emprestado.\n");
        return;
    }

    /* Se nao ha estoque, oferece a entrada na fila. */
    if (livros[indiceLivro].estoque == 0)
    {
        char resposta;

        printf("Livro sem exemplares disponiveis. Deseja entrar na fila? (S/N): ");

        if (scanf(" %c", &resposta) != 1)
        {
            limparEntrada();
            printf("Resposta invalida.\n");
            return;
        }
        limparEntrada();

        if (resposta == 'S' || resposta == 's')
        {
            enfileirarCliente(
                &livros[indiceLivro].filaEspera,
                usuarios[indiceUsuario].codigo
            );
        }
        else
        {
            printf("Reserva nao realizada.\n");
        }

        return;
    }

    /* Nao permite furar uma fila que ja exista. */
    if (livros[indiceLivro].filaEspera.quantidade > 0)
    {
        printf("Ha clientes aguardando. O atendimento seguira a ordem da fila.\n");
        enfileirarCliente(
            &livros[indiceLivro].filaEspera,
            usuarios[indiceUsuario].codigo
        );
        return;
    }

    if (emprestarLivro(&livros[indiceLivro], &usuarios[indiceUsuario]))
    {
        printf("Emprestimo realizado com sucesso!\n");
        printf("Estoque restante: %d\n", livros[indiceLivro].estoque);
    }
    else
    {
        printf("Nao foi possivel realizar o emprestimo.\n");
    }
}

void realizarDevolucao(Livro livros[], int qtdLivros,
                       Usuario usuarios[], int qtdUsuarios)
{
    int codigoUsuario;
    int indiceUsuario;
    int indiceLivro;

    printf("\n--- REALIZAR DEVOLUCAO ---\n");

    if (qtdUsuarios == 0)
    {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    printf("Codigo do cliente: ");
    if (scanf("%d", &codigoUsuario) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return;
    }
    limparEntrada();

    indiceUsuario = buscarUsuario(usuarios, qtdUsuarios, codigoUsuario);

    if (indiceUsuario == -1)
    {
        printf("Cliente nao encontrado!\n");
        return;
    }

    if (usuarios[indiceUsuario].codigoLivroEmprestado == -1)
    {
        printf("Este cliente nao possui livro emprestado.\n");
        return;
    }

    indiceLivro = buscarLivro(
        livros,
        qtdLivros,
        usuarios[indiceUsuario].codigoLivroEmprestado
    );

    if (indiceLivro == -1)
    {
        printf("O livro associado ao emprestimo nao foi encontrado.\n");
        return;
    }

    if (!devolverLivro(&livros[indiceLivro], &usuarios[indiceUsuario]))
    {
        printf("Nao foi possivel realizar a devolucao.\n");
        return;
    }

    printf("Devolucao realizada com sucesso!\n");

    /*
       Se houver fila, o primeiro cliente recebe o exemplar.
       Assim, a ordem FIFO e respeitada e o estoque nao fica
       disponivel para alguem que chegou depois.
    */
    if (livros[indiceLivro].filaEspera.quantidade > 0)
    {
        int proximoCodigo = desenfileirarCliente(
            &livros[indiceLivro].filaEspera
        );
        int proximoIndice = buscarUsuario(
            usuarios,
            qtdUsuarios,
            proximoCodigo
        );

        if (proximoIndice != -1 &&
            usuarios[proximoIndice].codigoLivroEmprestado == -1 &&
            emprestarLivro(&livros[indiceLivro], &usuarios[proximoIndice]))
        {
            printf("Proximo da fila: cliente %d.\n", proximoCodigo);
            printf("O exemplar foi destinado a esse cliente.\n");
        }
        else
        {
            printf("O proximo cliente da fila nao pode receber o livro.\n");
        }
    }
    else
    {
        printf("Nao ha clientes na fila. Estoque atual: %d\n",
               livros[indiceLivro].estoque);
    }
}

void consultarEmprestimos(Livro livros[], int qtdLivros,
                          Usuario usuarios[], int qtdUsuarios)
{
    int encontrou = 0;

    printf("\n--- LIVROS EMPRESTADOS ---\n");

    for (int i = 0; i < qtdUsuarios; i++)
    {
        if (usuarios[i].codigoLivroEmprestado != -1)
        {
            int indiceLivro = buscarLivro(
                livros,
                qtdLivros,
                usuarios[i].codigoLivroEmprestado
            );

            printf("\nCliente: %d | Dados: %s",
                   usuarios[i].codigo,
                   usuarios[i].dados);

            if (indiceLivro != -1)
            {
                printf("Livro: %d | Descricao: %s",
                       livros[indiceLivro].codigo,
                       livros[indiceLivro].descricao);
            }
            else
            {
                printf("Codigo do livro: %d\n",
                       usuarios[i].codigoLivroEmprestado);
            }

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nao ha livros emprestados no momento.\n");
    }
}

void consultarFilaEspera(Livro livros[], int qtdLivros,
                         Usuario usuarios[], int qtdUsuarios)
{
    int codigoLivro;
    int indiceLivro;

    printf("\n--- CONSULTAR FILA DE ESPERA ---\n");

    if (qtdLivros == 0)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    printf("Digite o codigo do livro: ");
    if (scanf("%d", &codigoLivro) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return;
    }
    limparEntrada();

    indiceLivro = buscarLivro(livros, qtdLivros, codigoLivro);

    if (indiceLivro == -1)
    {
        printf("Livro nao encontrado!\n");
        return;
    }

    printf("Livro: %s", livros[indiceLivro].descricao);
    listarFila(
        livros[indiceLivro].filaEspera,
        usuarios,
        qtdUsuarios
    );
}

void pesquisarLivro(Livro livros[], int qtdLivros)
{
    int codigo;
    int indice;

    printf("\n--- BUSCAR LIVRO ---\n");

    if (qtdLivros == 0)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    printf("Digite o codigo do livro: ");
    if (scanf("%d", &codigo) != 1)
    {
        limparEntrada();
        printf("Codigo invalido!\n");
        return;
    }
    limparEntrada();

    indice = buscarLivro(livros, qtdLivros, codigo);

    if (indice == -1)
    {
        printf("Livro nao encontrado!\n");
        return;
    }

    printf("\nCodigo: %d\n", livros[indice].codigo);
    printf("Descricao: %s", livros[indice].descricao);
    printf("Estoque: %d\n", livros[indice].estoque);
    printf("Clientes na fila: %d\n",
           livros[indice].filaEspera.quantidade);
}

int main(void)
{
    int qtdLivros = 0;
    int qtdUsuarios = 0;
    int escolha;

    do
    {
        escolha = menu();

        switch (escolha)
        {
            case 1:
                qtdUsuarios = cadastrarUsuario(usuarios, qtdUsuarios);
                break;

            case 2:
                qtdLivros = cadastrarLivro(livros, qtdLivros);
                break;

            case 3:
                listarUsuarios(usuarios, qtdUsuarios);
                break;

            case 4:
                listarLivros(livros, qtdLivros);
                break;

            case 5:
                realizarEmprestimo(
                    livros, qtdLivros,
                    usuarios, qtdUsuarios
                );
                break;

            case 6:
                realizarDevolucao(
                    livros, qtdLivros,
                    usuarios, qtdUsuarios
                );
                break;

            case 7:
                consultarEmprestimos(
                    livros, qtdLivros,
                    usuarios, qtdUsuarios
                );
                break;

            case 8:
                consultarFilaEspera(
                    livros, qtdLivros,
                    usuarios, qtdUsuarios
                );
                break;

            case 9:
                pesquisarLivro(livros, qtdLivros);
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (escolha != 0);

    return 0;
}
