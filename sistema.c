#include <stdio.h>

struct Usuario
{
    char nome_usuario[21];
    int idade;
    float peso;
};

void cadastro(struct Usuario *usuario)
{
    printf("Digite o seu nome de usuario:\n");
    scanf("%20s", usuario->nome_usuario);

    printf("Digite a sua idade:\n");
    scanf("%d", &usuario->idade);

    while (usuario->idade < 12 || usuario->idade > 120)
    {
        printf("Idade invalida! A idade permitida e de 12 a 120 anos.\n");
        scanf("%d", &usuario->idade);
    }

    printf("Digite o seu peso em KG:\n");
    scanf("%f", &usuario->peso);

    while (usuario->peso < 30 || usuario->peso > 300)
    {
        printf("Peso invalido! O peso permitido e de 30 a 300 kg.\n");
        scanf("%f", &usuario->peso);
    }

    printf("Parabens %s! O seu cadastro foi concluido com sucesso.\n",usuario->nome_usuario);
}

void alterar_cadastro(struct Usuario *usuario)
{
    int opcao;

    printf("Qual informacao voce deseja alterar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Todas\n");
    printf("[5] Retornar ao menu\n");
    scanf("%d",&opcao);

    while(opcao < 1 || opcao > 5){
        printf("Opcao invalida, digite um valor entre 1 e 5\n");
        scanf("%d",&opcao);
    }
    switch (opcao){

        case 1:
            printf("Digite o seu nome de usuario:\n");
            scanf("%20s", usuario->nome_usuario);
            break;

        case 2:
            printf("Digite a sua idade:\n");
            scanf("%d", &usuario->idade);

            while (usuario->idade < 12 || usuario->idade > 120)
            {
                printf("Idade invalida! A idade permitida e de 12 a 120 anos.\n");
                scanf("%d", &usuario->idade);
            }
            break;

        case 3:
            printf("Digite o seu peso em KG:\n");
            scanf("%f", &usuario->peso);

            while (usuario->peso < 30 || usuario->peso > 300)
            {
                printf("Peso invalido! O peso permitido e de 30 a 300 kg.\n");
                scanf("%f", &usuario->peso);
            }
            break;

        case 4:
            cadastro(usuario);
            break;

        case 5:

    }
}

int main()
{
    struct Usuario usuario;

    cadastro(&usuario);
    alterar_cadastro(&usuario);

    return 0;
}
