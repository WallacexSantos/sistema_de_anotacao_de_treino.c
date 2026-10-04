#include <stdio.h>

struct Usuario
{
    char nome_usuario[21];
    int idade;
    float peso;
};

void interface_menu()
{
    printf("[1] Cadastrar treino\n");
    printf("[2] Listar fichas de treino\n");
    printf("[3] Calcular 1RM\n");
    printf("[4] Melhor performance\n");
    printf("[5] Avaliar performance\n");
    printf("[6] Alterar cadastro\n");
    printf("[7] Sair\n");
}

void interface_alterar_cadastro()
{
    printf("Qual informacao voce deseja alterar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Todas\n");
    printf("[5] Retornar ao menu\n");
}

void cadastro_nome(struct Usuario *usuario)
{
    printf("Digite o seu nome de usuario:\n");
    scanf("%20s", usuario->nome_usuario);
}

int idade_valida(int idade)
{
    return idade >= 12 && idade <= 120;
}

void cadastro_idade(struct Usuario *usuario)
{
    printf("Digite a sua idade:\n");
    scanf("%d", &usuario->idade);

    while (!idade_valida(usuario->idade))
    {
        printf("Idade invalida! A idade permitida e de 12 a 120 anos.\n");
        scanf("%d", &usuario->idade);
    }
}

int peso_valido(float peso)
{
    return peso >= 30 && peso <= 300;
}

void cadastro_peso(struct Usuario *usuario)
{
    printf("Digite o seu peso em KG:\n");
    scanf("%f", &usuario->peso);

    while (!peso_valido(usuario->peso))
    {
        printf("Peso invalido! O peso permitido e de 30 a 300 kg.\n");
        scanf("%f", &usuario->peso);
    }
}

void cadastro(struct Usuario *usuario)
{
    cadastro_nome(usuario);
    cadastro_idade(usuario);
    cadastro_peso(usuario);

    printf("Parabens %s! O seu cadastro foi concluido com sucesso.\n",
           usuario->nome_usuario);
}

void alterar_cadastro(struct Usuario *usuario)
{
    int opcao;

    interface_alterar_cadastro();
    scanf("%d", &opcao);

    while (opcao < 1 || opcao > 5)
    {
        printf("Opcao invalida, digite um valor entre 1 e 5\n");
        scanf("%d", &opcao);
    }

    switch (opcao)
    {
        case 1:
            cadastro_nome(usuario);
            break;

        case 2:
            cadastro_idade(usuario);
            break;

        case 3:
            cadastro_peso(usuario);
            break;

        case 4:
            cadastro_nome(usuario);
            cadastro_idade(usuario);
            cadastro_peso(usuario);
            break;

        case 5:
            break;
    }
}

void menu(struct Usuario *usuario)
{
    int opcao;

    do
    {
        interface_menu();

        scanf("%d", &opcao);

        while (opcao < 1 || opcao > 7)
        {
            printf("Opcao invalida, digite uma opcao valida\n");
            scanf("%d", &opcao);
        }

        switch (opcao)
        {
            case 1:
                break;

            case 2:
                break;

            case 3:
                break;

            case 4:
                break;

            case 5:
                break;

            case 6:
                alterar_cadastro(usuario);
                break;

            case 7:
                break;
        }

    } while (opcao != 7);
}

int main()
{
    struct Usuario usuario;

    cadastro(&usuario);
    menu(&usuario);

    return 0;
}
