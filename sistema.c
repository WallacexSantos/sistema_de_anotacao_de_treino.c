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
    int grupo[99];         // Guarda a qual sessão/ficha o exercício pertence
    int cadastros;         // Total de exercícios cadastrados no geral
    int total_sessoes;     // Controla quantas sessões/fichas de treino já foram feitas
};

// Declarações de interface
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

// Funções relacionadas ao cadastro do usuário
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

    printf("Parabens %s! O seu cadastro foi concluido com sucesso.\n", usuario->nome_usuario);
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

// Cadastrar treino
void cadastrar_treino(struct Exercicios *exercicios)
{
    int quant_exercicios = 0;
    int grupo_atual = exercicios->total_sessoes;

    printf("O treino teve quantos exercicios?\n");
    scanf("%d", &quant_exercicios);

    // O grupo deste lote de exercícios será o número da sessão atual


    for (int i = 0; i < quant_exercicios; i++)
    {
        printf("Digite o nome do exercicio %d:\n", i + 1);
        scanf("%30s", exercicios->nomes_exercicios[exercicios->cadastros]);

        // Limpa o buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Digite a quantidade de series:\n");
        scanf("%d", &exercicios->series[exercicios->cadastros]);

        for (int j = 0; j < exercicios->series[exercicios->cadastros]; j++)
        {
            printf("Digite a quantidade de repeticoes da serie %d:\n", j + 1);
            scanf("%d", &exercicios->repeticoes[exercicios->cadastros][j]);

            printf("Digite a carga da serie %d (kg):\n", j + 1);
            scanf("%f", &exercicios->carga[exercicios->cadastros][j]);
        }

        // Associa o exercício ao grupo da sessão atual automaticamente
        exercicios->grupo[exercicios->cadastros] = grupo_atual;

        exercicios->cadastros++;
        printf("Exercicio cadastrado com sucesso!\n");
    }

    // Incrementa a sessão para o próximo cadastro criar um novo grupo
    exercicios->total_sessoes++;
}

// Listar fichas de treino agrupadas por sessão
void listar_ficha_de_treino(struct Exercicios *exercicios)
{
    if (exercicios->cadastros == 0)
    {
        printf("\nNenhum exercicio cadastrado ate o momento.\n");
        return;
    }

    printf("\n========================================\n");
    printf("           FICHAS DE TREINO             ");
    printf("\n========================================\n");

    // Passa por cada sessão/grupo cadastrado
    for (int g = 0; g < exercicios->total_sessoes; g++)
    {
        printf("\n--- Treino / Ficha %d ---\n", g + 1);

        // Procura e exibe todos os exercícios pertencentes a este grupo
        for (int i = 0; i < exercicios->cadastros; i++)
        {
            if (exercicios->grupo[i] == g)
            {
                printf("  * Exercicio: %s\n", exercicios->nomes_exercicios[i]);
                printf("    Series: %d\n", exercicios->series[i]);

                for (int j = 0; j < exercicios->series[i]; j++)
                {
                    printf("      -> Serie %d: %d reps | %.2f kg\n",
                           j + 1,
                           exercicios->repeticoes[i][j],
                           exercicios->carga[i][j]);
                }
            }
        }
    }
    printf("========================================\n");
}

//calculos/analisar performance

void calcular_1rm() {
    float carga, rm;
    int reps;

    printf("=== CALCULADORA DE 1RM ===\n\n");

    printf("Digite a carga levantada (kg): \n");
    scanf("%f", &carga);

    while(carga <= 0){
        printf("\nErro: digite valores maiores que zero.\n");
        scanf("%f", &carga);
    }

    printf("Digite a quantidade de repeticoes: \n");
    scanf("%d", &reps);

    while(reps <= 0){
        printf("\nErro: digite valores maiores que zero.\n");
        scanf("%d", &reps);
    }

    rm = carga * (1 + reps / 30.0);

    printf("\nSeu 1RM estimado e: %.2f kg\n", rm);

}
void melhor_performance(struct Exercicios *exercicios)
{
//adicionar funcao de erro caso nenhum exercicio tenha sido cadastrado
//adicionar barra de pesquisa e listar a performance ao longo do tempo
/ex;
//ficha1 agachamemto...
//ficha5 agahamento ...
/*#include <stdio.h>

int main()
{
    char pesquisa[100], nomes[21][100];
    int quantidade, encontrado;

    printf("Quantos nomes deseja cadastrar? ");
    scanf("%d", &quantidade);

    for (int i = 0; i < quantidade; i++) {
        printf("Digite um nome: ");
        scanf("%20s", nomes[i]);
    }

    printf("Digite o nome para pesquisar: ");
    scanf("%20s", pesquisa);

    encontrado = 0;

    for (int i = 0; i < quantidade; i++) {
        int j = 0;

        while (nomes[i][j] == pesquisa[j] &&
               nomes[i][j] != '\0') {
            j++;
        }

        if (nomes[i][j] == '\0' && pesquisa[j] == '\0') {
            printf("Nome encontrado: %s\n", nomes[i]);
            encontrado = 1;
        }
    }

    if (encontrado == 0) {
        printf("Nome nao encontrado.\n");
    }

    return 0;
}
*/
}

void avaliar_performance(struct Exercicios *exercicios, struct Usuario *usuario)
{

}

// Menu principal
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
                calcular_1rm();
                break;

            case 4:
                melhor_performance(exercicios);
                break;

            case 5:
                avaliar_performance(exercicios, usuario);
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

    // inicializacao das variaveis
    exercicios.cadastros = 0;
    exercicios.total_sessoes = 0;

    cadastro(&usuario);
    menu(&usuario, &exercicios);

    return 0;
}
