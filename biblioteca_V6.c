#include <stdio.h>

#define MAX_LIVROS 3
#define MAX_USUARIOS 3
#define TAM_TEXTO 120

typedef struct
{
    int codigo;
    char descricao[TAM_TEXTO];
    int estoque;
} Livro;

typedef struct
{
    int codigo;
    char dados[TAM_TEXTO];
    int codigoLivroEmprestado;
} Usuario;

Livro livros[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];

int menu()
{
    int escolha;

    printf(
        "\n========== MENU ==========\n"
        "1 - Cadastrar livro\n"
        "2 - Cadastrar usuario\n"
        "3 - Listar livros\n"
        "4 - Buscar livro\n"
        "5 - Emprestar livro\n"
        "6 - Devolver livro\n"
        "0 - Sair\n"
        "==========================\n"
    );

    printf("Escolha uma opcao: ");
    scanf("%d", &escolha);

    return escolha;
}


int cadastrarLivro(Livro livros[], int qtdLivros)
{
    int repetidos;

    if (qtdLivros >= MAX_LIVROS)
    {
        printf("\nLimite de livros atingido!\n");
        return qtdLivros;
    }

    printf("\n--- CADASTRAR LIVRO ---\n");

    repetidos = 0;

    printf("Digite o codigo do livro: ");
    scanf("%d", &livros[qtdLivros].codigo);

    for (int i = 0; i < qtdLivros; i++)
    {
        if (livros[qtdLivros].codigo == livros[i].codigo)
        {
            repetidos = 1;
        }
    }

    while (livros[qtdLivros].codigo <= 0 || repetidos == 1)
    {
        printf("Codigo invalido ou repetido!\n");
        printf("Digite outro codigo: ");

        scanf("%d", &livros[qtdLivros].codigo);

        repetidos = 0;

        for (int i = 0; i < qtdLivros; i++)
        {
            if (livros[qtdLivros].codigo == livros[i].codigo)
            {
                repetidos = 1;
            }
        }
    }

    getchar();

    printf("Digite a descricao do livro: ");
    fgets(livros[qtdLivros].descricao, TAM_TEXTO, stdin);

    printf("Digite a quantidade em estoque: ");
    scanf("%d", &livros[qtdLivros].estoque);

    while (livros[qtdLivros].estoque < 0)
    {
        printf("O estoque nao pode ser negativo!\n");
        printf("Digite novamente: ");

        scanf("%d", &livros[qtdLivros].estoque);
    }

    qtdLivros++;

    printf("Livro cadastrado com sucesso!\n");

    return qtdLivros;
}


int cadastrarUsuarios(Usuario usuarios[], int qtdUsuarios)
{
    int repetidos;

    if (qtdUsuarios >= MAX_USUARIOS)
    {
        printf("\nLimite de usuarios atingido!\n");
        return qtdUsuarios;
    }

    printf("\n--- CADASTRAR USUARIO ---\n");

    repetidos = 0;

    printf("Digite o codigo do usuario: ");
    scanf("%d", &usuarios[qtdUsuarios].codigo);

    for (int i = 0; i < qtdUsuarios; i++)
    {
        if (usuarios[qtdUsuarios].codigo == usuarios[i].codigo)
        {
            repetidos = 1;
        }
    }

    while (usuarios[qtdUsuarios].codigo <= 0 || repetidos == 1)
    {
        printf("Codigo invalido ou repetido!\n");
        printf("Digite outro codigo: ");

        scanf("%d", &usuarios[qtdUsuarios].codigo);

        repetidos = 0;

        for (int i = 0; i < qtdUsuarios; i++)
        {
            if (usuarios[qtdUsuarios].codigo == usuarios[i].codigo)
            {
                repetidos = 1;
            }
        }
    }

    getchar();

    printf("Digite os dados do usuario (Nome, CPF etc): ");
    fgets(usuarios[qtdUsuarios].dados, TAM_TEXTO, stdin);

    usuarios[qtdUsuarios].codigoLivroEmprestado = -1;

    qtdUsuarios++;

    printf("Usuario cadastrado com sucesso!\n");

    return qtdUsuarios;
}


void listarTitulos(Livro livros[], int qtdLivros)
{
    printf("\n--- LISTAR LIVROS ---\n");

    if (qtdLivros == 0)
    {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    for (int i = 0; i < qtdLivros; i++)
    {
        printf("\nLivro %d\n", i + 1);
        printf("Codigo: %d\n", livros[i].codigo);
        printf("Descricao: %s", livros[i].descricao);
        printf("Estoque: %d\n", livros[i].estoque);
    }
}


void listarUsuarios(Usuario usuarios[], int qtdUsuarios)
{
    printf("\n--- LISTAR USUARIOS ---\n");

    if (qtdUsuarios == 0)
    {
        printf("Nenhum usuario cadastrado!\n");
        return;
    }

    for (int i = 0; i < qtdUsuarios; i++)
    {
        printf("\nUsuario %d\n", i + 1);
        printf("Codigo: %d\n", usuarios[i].codigo);
        printf("Dados: %s", usuarios[i].dados);

        printf(
            "Codigo do livro emprestado: %d\n",
            usuarios[i].codigoLivroEmprestado
        );
    }
}


int buscarLivro(Livro livros[], int qtd, int codigo)
{
    for (int i = 0; i < qtd; i++)
    {
        if (livros[i].codigo == codigo)
        {
            return i;
        }
    }

    return -1;
}


int buscarUsuario(Usuario usuarios[], int qtd, int codigo)
{
    for (int i = 0; i < qtd; i++)
    {
        if (usuarios[i].codigo == codigo)
        {
            return i;
        }
    }

    return -1;
}


void pesquisarLivro(Livro livros[], int qtdLivros)
{
    int codigo;
    int indice;

    printf("\n--- BUSCAR LIVRO ---\n");

    if (qtdLivros == 0)
    {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    printf("Digite o codigo do livro: ");
    scanf("%d", &codigo);

    indice = buscarLivro(livros, qtdLivros, codigo);

    if (indice != -1)
    {
        printf("\nLivro encontrado!\n");
        printf("Codigo: %d\n", livros[indice].codigo);
        printf("Descricao: %s", livros[indice].descricao);
        printf("Estoque: %d\n", livros[indice].estoque);
    }
    else
    {
        printf("Livro nao encontrado!\n");
    }
}


int emprestarLivro(Livro *livro, Usuario *usuario)
{
    if (livro == NULL || usuario == NULL)
    {
        return 0;
    }

    if (livro->estoque <= 0)
    {
        return 0;
    }

    if (usuario->codigoLivroEmprestado != -1)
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

    if (usuario->codigoLivroEmprestado == -1)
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


void realizarEmprestimo(
    Livro livros[],
    int qtdLivros,
    Usuario usuarios[],
    int qtdUsuarios
)
{
    int codigoLivro;
    int codigoUsuario;
    int indiceLivro;
    int indiceUsuario;

    printf("\n--- EMPRESTAR LIVRO ---\n");

    if (qtdLivros == 0 || qtdUsuarios == 0)
    {
        printf("Cadastre pelo menos um livro e um usuario!\n");
        return;
    }

    printf("Digite o codigo do livro: ");
    scanf("%d", &codigoLivro);

    printf("Digite o codigo do usuario: ");
    scanf("%d", &codigoUsuario);

    indiceLivro = buscarLivro(livros, qtdLivros, codigoLivro);

    indiceUsuario = buscarUsuario(usuarios, qtdUsuarios, codigoUsuario);

    if (indiceLivro == -1)
    {
        printf("Livro nao encontrado!\n");
        return;
    }

    if (indiceUsuario == -1)
    {
        printf("Usuario nao encontrado!\n");
        return;
    }

    if (emprestarLivro(
        &livros[indiceLivro],
        &usuarios[indiceUsuario]
    ))
    {
        printf("\nEmprestimo realizado com sucesso!\n");
        printf("Estoque atual: %d\n", livros[indiceLivro].estoque);
    }
    else
    {
        printf("\nNao foi possivel realizar o emprestimo!\n");
        printf("Verifique o estoque e a situacao do usuario.\n");
    }
}


void realizarDevolucao(
    Livro livros[],
    int qtdLivros,
    Usuario usuarios[],
    int qtdUsuarios
)
{
    int codigoUsuario;
    int indiceUsuario;
    int indiceLivro;
    int codigoLivro;

    printf("\n--- DEVOLVER LIVRO ---\n");

    if (qtdUsuarios == 0)
    {
        printf("Nenhum usuario cadastrado!\n");
        return;
    }

    printf("Digite o codigo do usuario: ");
    scanf("%d", &codigoUsuario);

    indiceUsuario = buscarUsuario(usuarios, qtdUsuarios, codigoUsuario);

    if (indiceUsuario == -1)
    {
        printf("Usuario nao encontrado!\n");
        return;
    }

    codigoLivro = usuarios[indiceUsuario].codigoLivroEmprestado;

    if (codigoLivro == -1)
    {
        printf("Este usuario nao possui livros emprestados!\n");
        return;
    }

    indiceLivro = buscarLivro(livros, qtdLivros, codigoLivro);

    if (indiceLivro == -1)
    {
        printf("Livro emprestado nao encontrado!\n");
        return;
    }

    if (devolverLivro(
        &livros[indiceLivro],
        &usuarios[indiceUsuario]
    ))
    {
        printf("\nDevolucao realizada com sucesso!\n");
        printf("Estoque atual: %d\n", livros[indiceLivro].estoque);
    }
    else
    {
        printf("\nNao foi possivel realizar a devolucao!\n");
    }
}


int main()
{
    int qtdLivros = 0;
    int qtdUsuarios = 0;
    int escolha;

    escolha = menu();

    while (escolha != 0)
    {
        if (escolha == 1)
        {
            qtdLivros = cadastrarLivro(livros, qtdLivros);
        }
        else if (escolha == 2)
        {
            qtdUsuarios = cadastrarUsuarios(usuarios, qtdUsuarios);
        }
        else if (escolha == 3)
        {
            listarTitulos(livros, qtdLivros);
        }
        else if (escolha == 4)
        {
            pesquisarLivro(livros, qtdLivros);
        }
        else if (escolha == 5)
        {
            realizarEmprestimo(
                livros,
                qtdLivros,
                usuarios,
                qtdUsuarios
            );
        }
        else if (escolha == 6)
        {
            realizarDevolucao(
                livros,
                qtdLivros,
                usuarios,
                qtdUsuarios
            );
        }
        else
        {
            printf("\nOpcao invalida!\n");
        }

        escolha = menu();
    }

    printf("\nSaindo do programa...\n");

    return 0;
}