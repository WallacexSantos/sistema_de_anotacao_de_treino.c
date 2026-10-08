#include <stdio.h>

struct Usuario
{
    char nome_usuario[21];
    int idade;
    float peso;
};

struct Exercicios
{
    char nomes_exercicios[99][31];
    float carga[99][99];
    int series[99];
    int repeticoes[99][99];
    int cadastros;
};

//implementacao das funcoes

void interface_menu()
{
    printf("\n[1] Cadastrar treino\n");
    printf("[2] Listar fichas de treino\n");
    printf("[3] Calcular 1RM\n");
    printf("[4] Melhor performance\n");
    printf("[5] Avaliar performance\n");
    printf("[6] Alterar cadastro\n");
    printf("[7] Sair\n");
}

void interface_alterar_cadastro()
{
    printf("\nQual informacao voce deseja alterar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Todas\n");
    printf("[5] Retornar ao menu\n");
}

//funcoes relacionadas ao cadastro do usuario

void cadastro_nome(struct Usuario *usuario)
{
    printf("Digite o seu nome de usuario (max. 20 caracteres):\n");
    scanf("%20s", usuario->nome_usuario);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void cadastro_idade(struct Usuario *usuario)
{
    printf("Digite a sua idade:\n");
    scanf("%d", &usuario->idade);

    while (usuario->idade < 12 || usuario->idade > 120)
    {
        printf("Idade invalida! A idade permitida e de 12 a 120 anos.\n");
        scanf("%d", &usuario->idade);
    }
}

void cadastro_peso(struct Usuario *usuario)
{
    printf("Digite o seu peso em KG:\n");
    scanf("%f", &usuario->peso);

    while (usuario->peso < 30 || usuario->peso > 300)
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

    printf("Parabens %s! O seu cadastro foi concluido com sucesso.\n",usuario->nome_usuario);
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
            return;
    }
}

//cadastrar/listar treino

void cadastrar_treino(struct Exercicios *exercicios)
{
    printf("Digite o nome do exercicio:\n");
    scanf("%30s", exercicios->nomes_exercicios[exercicios->cadastros]);

    // Limpa o buffer
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Digite a quantidade de series:\n");
    scanf("%d", &exercicios->series[exercicios->cadastros]);

    for (int i = 0; i < exercicios->series[exercicios->cadastros]; i++)
    {
        printf("Digite a quantidade de repeticoes da serie %d:\n", i + 1);
        scanf("%d", &exercicios->repeticoes[exercicios->cadastros][i]);

        printf("Digite a carga da serie %d (kg):\n", i + 1);
        scanf("%f", &exercicios->carga[exercicios->cadastros][i]);
    }

    exercicios->cadastros++;
    printf("Exercicio cadastrado com sucesso!\n");
}

void listar_ficha_de_treino(struct Exercicios *exercicios)
{
    
}

//calculos/avaliacao performance



//menu

void menu(struct Usuario *usuario, struct Exercicios *exercicios)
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
                cadastrar_treino(exercicios);
                break;

            case 2:
                listar_ficha_de_treino(exercicios);
                break;

            case 3:
                //Calcular 1RM
                break;

            case 4:
                //Melhor performance
                break;

            case 5:
                //Avaliar performance
                break;

            case 6:
                alterar_cadastro(usuario);
                break;

            case 7:
                printf("Saindo do programa...\n");
                break;
        }

    } while (opcao != 7);
}

int main()
{
    struct Usuario usuario;
    struct Exercicios exercicios;
    exercicios.cadastros = 0;

    cadastro(&usuario);
    menu(&usuario, &exercicios);

    return 0;
}
