#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

struct Usuario
{
    char nome_usuario[21];
    int idade;
    float peso;
};

// Struct dedicada apenas aos dados de um exercício
struct Exercicio
{
    char nomes_exercicios[31];
    float carga[10];
    int series;
    int repeticoes[10];
    int grupo;         // Guarda a qual sessão/ficha o exercício pertence
};

// Struct dedicada apenas ao controle geral do programa
struct Controle
{
    int cadastros;         // Total de exercícios cadastrados no geral
    int total_sessoes;     // Controla quantas sessões/fichas de treino já foram feitas
};

// Declarações de interface
void interface_menu()
{
    printf("\n========================================\n");
    printf("            MENU PRINCIPAL              \n");
    printf("========================================\n");
    printf("[1] Cadastrar treino\n");
    printf("[2] Listar fichas de treino\n");
    printf("[3] Calcular 1RM\n");
    printf("[4] Melhor performance\n");
    printf("[5] Avaliar performance\n");
    printf("[6] Alterar cadastro\n");
    printf("[7] Alterar ficha de treino\n");
    printf("[8] Manual do usuario\n");
    printf("[9] Sair\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

void interface_alterar_cadastro()
{
    printf("\n========================================\n");
    printf("         ALTERAR CADASTRO               \n");
    printf("========================================\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Todas\n");
    printf("[5] Retornar ao menu\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

void interface_menu_manual()
{
    printf("\n========================================\n");
    printf("         MANUAL DO USUARIO - AJUDA      \n");
    printf("========================================\n");
    printf("[1] Introducao e Boas-Vindas\n");
    printf("[2] Guia das Opcoes do Menu Principal\n");
    printf("[3] Dicas Importantes para um Bom Uso\n");
    printf("[4] Sobre o Criador\n");
    printf("[5] Voltar ao Menu Principal\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

// Funções relacionadas ao cadastro do usuário
void cadastro_nome(struct Usuario *usuario)
{
    printf("\n========================================\n");
    printf("         CADASTRO DE USUARIO            \n");
    printf("========================================\n");
    printf("Digite o seu primeiro nome (sem espacos, max. 20 caracteres):\n> ");
    scanf("%20s", usuario->nome_usuario);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastro_idade(struct Usuario *usuario)
{
    printf("Digite a sua idade:\n> ");
    scanf("%d", &usuario->idade);

    while (usuario->idade < 12 || usuario->idade > 120)
    {
        printf("[Erro] Idade invalida! A idade permitida e de 12 a 120 anos.\n> ");
        scanf("%d", &usuario->idade);
    }
}

void cadastro_peso(struct Usuario *usuario)
{
    printf("Digite o seu peso em KG:\n> ");
    scanf("%f", &usuario->peso);

    while (usuario->peso < 30 || usuario->peso > 300)
    {
        printf("[Erro] Peso invalido! O peso permitido e de 30 a 300 kg.\n> ");
        scanf("%f", &usuario->peso);
    }
}

void cadastro(struct Usuario *usuario)
{
    cadastro_nome(usuario);
    cadastro_idade(usuario);
    cadastro_peso(usuario);

    printf("\n========================================\n");
    printf("Parabens %s! O seu cadastro foi concluido com sucesso.\n", usuario->nome_usuario);
    printf("========================================\n");
}

void alterar_cadastro(struct Usuario *usuario)
{
    int opcao;

    interface_alterar_cadastro();
    scanf("%d", &opcao);

    while (opcao < 1 || opcao > 5)
    {
        printf("[Erro] Opcao invalida, digite um valor entre 1 e 5:\n> ");
        scanf("%d", &opcao);
    }

    switch (opcao)
    {
        case 1:
            cadastro_nome(usuario);
            break;

        case 2:
            printf("\n========================================\n");
            printf("         ALTERAR IDADE                  \n");
            printf("========================================\n");
            cadastro_idade(usuario);
            break;

        case 3:
            printf("\n========================================\n");
            printf("         ALTERAR PESO                   \n");
            printf("========================================\n");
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
void cadastrar_treino(struct Exercicio exercicios[], struct Controle *controle)
{
    int quant_exercicios = 0;
    int grupo_atual = controle->total_sessoes;
    int qtd_series;

    printf("\n========================================\n");
    printf("             CADASTRAR TREINO           \n");
    printf("========================================\n");
    printf("O treino teve quantos exercicios? (Max. 10)\n> ");
    scanf("%d", &quant_exercicios);

    while (quant_exercicios < 1 || quant_exercicios > 10)
    {
        printf("[Erro] Digite uma quantidade entre 1 e 10:\n> ");
        scanf("%d", &quant_exercicios);
    }

    if (controle->cadastros + quant_exercicios > 999)
    {
        printf("[Erro] Limite de exercicios cadastrados atingido!\n");
        return;
    }

    for (int i = 0; i < quant_exercicios; i++)
    {
        printf("\n--- Exercicio %d de %d ---\n", i + 1, quant_exercicios);
        printf("Digite o nome do exercicio:\n> ");
        scanf("%30s", exercicios[controle->cadastros].nomes_exercicios);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Digite a quantidade de series:\n> ");
        scanf("%d", &qtd_series);

        while (qtd_series < 1 || qtd_series > 10)
        {
            printf("[Erro] Digite uma quantidade de series entre 1 e 10:\n> ");
            scanf("%d", &qtd_series);
        }

        exercicios[controle->cadastros].series = qtd_series;

        for (int j = 0; j < qtd_series; j++)
        {
            printf("  -> Serie %d - Repeticoes:\n  > ", j + 1);
            scanf("%d", &exercicios[controle->cadastros].repeticoes[j]);

            while (exercicios[controle->cadastros].repeticoes[j] <= 0)
            {
                printf("[Erro] Digite um numero de repeticoes maior que zero:\n> ");
                scanf("%d", &exercicios[controle->cadastros].repeticoes[j]);
            }

            printf("  -> Serie %d - Carga (kg):\n  > ", j + 1);
            scanf("%f", &exercicios[controle->cadastros].carga[j]);

            while (exercicios[controle->cadastros].carga[j] <= 0)
            {
                printf("[Erro] Digite uma carga maior que zero:\n> ");
                scanf("%f", &exercicios[controle->cadastros].carga[j]);
            }
        }

        // Associa o exercício ao grupo da sessão atual
        exercicios[controle->cadastros].grupo = grupo_atual;

        controle->cadastros++;
        printf("\n[Sucesso] Exercicio cadastrado\n");
    }

    controle->total_sessoes++;
    printf("========================================\n");
}


void nenhum_cadastro_encontrado(struct Exercicio exercicios[], struct Controle *controle)
{
    int opcao;

    printf("\nNenhum exercicio cadastrado ate o momento.\n");
    printf("\n[0] Retornar ao menu");
    printf("\n[1] Cadastrar treino\n> ");
    scanf("%d", &opcao);

    while(opcao < 0 || opcao > 1){
        printf("\n[ERRO] Digite uma opcao entre 0 e 1:\n> ");
        scanf("%d", &opcao);
    }
    switch(opcao)
    {
        case 0:
            break;

        case 1:
            system("cls");
            cadastrar_treino(exercicios, controle);
            break;
    }
}


// Função exclusiva para exibir as fichas de treino
void exibir_fichas(struct Exercicio exercicios[], struct Controle *controle)
{
    printf("\n========================================\n");
    printf("            FICHAS DE TREINO            ");
    printf("\n========================================\n");

    for (int g = 0; g < controle->total_sessoes; g++)
    {
        printf("\n--- Treino / Ficha %d ---\n", g + 1);

        for (int i = 0; i < controle->cadastros; i++)
        {
            if (exercicios[i].grupo == g)
            {
                printf("  * Exercicio: %s\n", exercicios[i].nomes_exercicios);
                printf("    Series: %d\n", exercicios[i].series);

                for (int j = 0; j < exercicios[i].series; j++)
                {
                    printf("      -> Serie %d: %d reps | %.2f kg\n",
                           j + 1,
                           exercicios[i].repeticoes[j],
                           exercicios[i].carga[j]);
                }
            }
        }
    }

    printf("========================================\n");
}


// Função para listar fichas de treino
void listar_ficha_de_treino(struct Exercicio exercicios[], struct Controle *controle)
{
    int opcao;

    if (controle->cadastros == 0)
    {
        nenhum_cadastro_encontrado(exercicios, controle);
        return;
    }

    exibir_fichas(exercicios, controle);

    printf("\nVoltar ao menu ou cadastrar mais treinos.\n");
    printf("\n[0] Retornar ao menu");
    printf("\n[1] Cadastrar treino\n> ");
    scanf("%d", &opcao);

    while (opcao < 0 || opcao > 1)
    {
        printf("\n[ERRO] Digite uma opcao entre 0 e 1:\n> ");
        scanf("%d", &opcao);
    }

    switch (opcao)
    {
        case 0:
            break;

        case 1:
            system("cls");
            cadastrar_treino(exercicios, controle);
            break;
    }
}


// Função para alterar ficha de treino
void alterar_ficha_treino(struct Exercicio exercicios[], struct Controle *controle)
{
    int ficha_escolhida;
    int grupo_alvo;

    if (controle->cadastros == 0)
    {
        nenhum_cadastro_encontrado(exercicios, controle);
        return;
    }

    // Exibe as fichas sem oferecer opções adicionais
    exibir_fichas(exercicios, controle);

    printf("\n========================================\n");
    printf("         ALTERAR FICHA DE TREINO        \n");
    printf("========================================\n");

    printf("Digite o numero da ficha que deseja alterar (1 a %d):\n> ",
           controle->total_sessoes);

    scanf("%d", &ficha_escolhida);

    grupo_alvo = ficha_escolhida - 1;

    while (grupo_alvo < 0 || grupo_alvo >= controle->total_sessoes)
    {
        printf("[ERRO] Ficha invalida! Digite um numero entre 1 e %d:\n> ",
               controle->total_sessoes);

        scanf("%d", &ficha_escolhida);
        grupo_alvo = ficha_escolhida - 1;
    }

    for (int i = 0; i < controle->cadastros; i++)
    {
        if (exercicios[i].grupo == grupo_alvo)
        {
            printf("\n--- Alterando Exercicio: %s ---\n",
                   exercicios[i].nomes_exercicios);

            printf("Novo nome do exercicio:\n> ");
            scanf("%30s", exercicios[i].nomes_exercicios);

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            int nova_qtd_series;

            printf("Nova quantidade de series:\n> ");
            scanf("%d", &nova_qtd_series);

            while (nova_qtd_series < 1 || nova_qtd_series > 10)
            {
                printf("[Erro] Digite uma quantidade de series entre 1 e 10:\n> ");
                scanf("%d", &nova_qtd_series);
            }

            exercicios[i].series = nova_qtd_series;

            for (int j = 0; j < nova_qtd_series; j++)
            {
                printf("  -> Serie %d - Novas repeticoes:\n  > ", j + 1);
                scanf("%d", &exercicios[i].repeticoes[j]);

                while (exercicios[i].repeticoes[j] <= 0)
                {
                    printf("[Erro] Digite um numero de repeticoes maior que zero:\n> ");
                    scanf("%d", &exercicios[i].repeticoes[j]);
                }

                printf("  -> Serie %d - Nova carga (kg):\n  > ", j + 1);
                scanf("%f", &exercicios[i].carga[j]);

                while (exercicios[i].carga[j] <= 0)
                {
                    printf("[Erro] Digite uma carga maior que zero:\n> ");
                    scanf("%f", &exercicios[i].carga[j]);
                }
            }

            printf("\n[Sucesso] Exercicio atualizado!\n");
        }
    }

    printf("\n========================================\n");
    printf("       FICHA ATUALIZADA COM SUCESSO     \n");
    printf("========================================\n");
}

// Calculos/analisar performance

float calcular_formula_1rm(float carga, int reps) {
    return carga * (1.0f + reps / 30.0f);
}

void calcular_1rm()
{
    float carga, rm;
    int reps;
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("         CALCULADORA DE 1RM             \n");
        printf("========================================\n");

        printf("Digite a carga levantada (kg):\n> ");
        scanf("%f", &carga);

        while (carga <= 0)
        {
            printf("[Erro] Digite um valor maior que zero:\n> ");
            scanf("%f", &carga);
        }

        printf("Digite a quantidade de repeticoes:\n> ");
        scanf("%d", &reps);

        while (reps <= 0)
        {
            printf("[Erro] Digite um valor maior que zero:\n> ");
            scanf("%d", &reps);
        }

        rm = calcular_formula_1rm(carga, reps);

        printf("\n========================================\n");
        printf("1RM estimado: %.1f kg (100%% RM)\n", rm);
        printf("========================================\n");
        printf("\nReps |   Carga   |  %% RM\n");
        printf("-----+-----------+--------\n");

        for (int r = 1; r <= 15; r++)
        {
            float percentual = (30.0f / (30.0f + r)) * 100.0f;
            float carga_alvo = rm * (30.0f / (30.0f + r));

            printf(" %2d  | %6.1f kg | %5.1f%%\n", r, carga_alvo, percentual);
        }

        printf("\n[0] Retornar ao menu");
        printf("\n[1] Calcular novamente\n> ");
        scanf("%d", &opcao);

        while (opcao < 0 || opcao > 1)
        {
            printf("[ERRO] Digite uma opcao entre 0 e 1:\n> ");
            scanf("%d", &opcao);
        }

        if (opcao == 1)
        {
            system("cls");
        }

    } while (opcao == 1);
}

void melhor_performance(struct Exercicio exercicios[], struct Controle *controle)
{
    char pesquisa[31];
    int encontrados = 0;
    int opcao;

    if (controle->cadastros == 0)
    {
       nenhum_cadastro_encontrado(exercicios, controle);
    }
    else
    {
        printf("\n========================================\n");
        printf("            MELHOR PERFORMANCE          \n");
        printf("========================================\n");

        printf("Digite o nome do exercicio que voce deseja analisar:\n> ");
        scanf("%30s", pesquisa);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        printf("\n--- Resultados para \"%s\" ---\n", pesquisa);

        for (int i = 0; i < controle->cadastros; i++)
        {
            if (strcmp(exercicios[i].nomes_exercicios, pesquisa) == 0)
            {
                encontrados++;
                printf("\n[Ocorrencia %d] (Sessao/Grupo: %d)\n", encontrados, exercicios[i].grupo + 1);
                printf("  * Exercicio: %s\n", exercicios[i].nomes_exercicios);
                printf("    Series: %d\n", exercicios[i].series);

                for (int j = 0; j < exercicios[i].series; j++)
                {
                    printf("      -> Serie %d: %d reps | %.2f kg\n",
                           j + 1,
                           exercicios[i].repeticoes[j],
                           exercicios[i].carga[j]);
                }
            }
        }

        if (encontrados == 0)
        {
            printf("\nNenhum exercicio com o nome \"%s\" foi encontrado.\n", pesquisa);
        }

        printf("========================================\n");
        printf("\nVoltar ao menu ou cadastrar mais treinos.\n");
        printf("\n[0] Retornar ao menu");
        printf("\n[1] Cadastrar novo treino\n> ");
        scanf("%d", &opcao);

    while (opcao < 0 || opcao > 1)
    {
        printf("\n[ERRO] Digite uma opcao entre 0 e 1:\n> ");
        scanf("%d", &opcao);
    }

    switch (opcao)
    {
    case 0:
        break;

    case 1:
        system("cls");
        cadastrar_treino(exercicios, controle);
        break;
    }
    }
}
void avaliar_performance(struct Exercicio exercicios[], struct Controle *controle, struct Usuario *usuario)
{
    float tabela_terra_3col[7][3] = {
        { 0.8,  1.3,  2.0 },
        { 1.0,  1.7,  2.4 },
        { 0.9,  1.6,  2.2 },
        { 0.8,  1.4,  2.0 },
        { 0.7,  1.2,  1.7 },
        { 0.5,  0.9,  1.4 },
        { 0.4,  0.7,  1.1 }
    };

    float um_rm_terra;
    int faixa_etaria = -1;
    float proporcao;
    int opcao;

    printf("\n========================================\n");
    printf("         AVALIAR PERFORMANCE (TERRA)    \n");
    printf("========================================\n");

    printf("Usuario: %s\n", usuario->nome_usuario);
    printf("Idade registrada: %d anos\n", usuario->idade);
    printf("Peso registrado: %.2f kg\n", usuario->peso);

    printf("\nDigite o seu 1RM estimado no Levantamento Terra (kg):\n> ");
    scanf("%f", &um_rm_terra);

    while (um_rm_terra <= 0) {
        printf("[Erro] O 1RM deve ser maior que zero:\n> ");
        scanf("%f", &um_rm_terra);
    }

    if (usuario->idade >= 12 && usuario->idade <= 17) {
        faixa_etaria = 0;
    } else if (usuario->idade >= 18 && usuario->idade <= 29) {
        faixa_etaria = 1;
    } else if (usuario->idade >= 30 && usuario->idade <= 39) {
        faixa_etaria = 2;
    } else if (usuario->idade >= 40 && usuario->idade <= 49) {
        faixa_etaria = 3;
    } else if (usuario->idade >= 50 && usuario->idade <= 59) {
        faixa_etaria = 4;
    } else if (usuario->idade >= 60 && usuario->idade <= 69) {
        faixa_etaria = 5;
    } else {
        faixa_etaria = 6;
    }

    proporcao = um_rm_terra / usuario->peso;

    printf("\n----------------------------------------\n");
    printf("RESULTADO DA AVALIACAO:\n");
    printf("- Peso corporal: %.2f kg\n", usuario->peso);
    printf("- 1RM Terra: %.2f kg\n", um_rm_terra);
    printf("- Proporcao: %.2f vezes o seu peso corporal\n", proporcao);

    printf("- Nivel de Forca: ");

    if (proporcao >= tabela_terra_3col[faixa_etaria][2]) {
        printf("AVANCADO\n");
    } else if (proporcao >= tabela_terra_3col[faixa_etaria][1]) {
        printf("INTERMEDIARIO\n");
    } else if (proporcao >= tabela_terra_3col[faixa_etaria][0]) {
        printf("INICIANTE\n");
    } else {
        printf("ABAIXO DE INICIANTE (Foco em progressao de carga)\n");
    }
    printf("========================================\n");

    printf("========================================\n");

    printf("\n[0] Retornar ao menu");
    printf("\n[1] Avaliar novamente\n> ");
    scanf("%d", &opcao);

    while (opcao < 0 || opcao > 1)
    {
        printf("\n[ERRO] Digite uma opcao entre 0 e 1:\n> ");
        scanf("%d", &opcao);
    }

    switch (opcao)
    {
        case 0:
            break;

        case 1:
            system("cls");
            avaliar_performance(exercicios, controle, usuario);
            break;
    }
}

void manual_sistema()
{
    int opcao;
    int c;

    do
    {
        system("cls");
        interface_menu_manual();
        scanf("%d", &opcao);

        while ((c = getchar()) != '\n' && c != EOF);

        while (opcao < 1 || opcao > 5)
        {
            printf("[Erro] Opcao invalida! Digite um valor entre 1 e 5:\n> ");
            scanf("%d", &opcao);
            while ((c = getchar()) != '\n' && c != EOF);
        }

        switch (opcao)
        {
            case 1:
                system("cls");
                printf("\n========================================\n");
                printf(" 1. INTRODUCAO E BOAS-VINDAS\n");
                printf("----------------------------------------\n");
                printf(" Seja muito bem-vindo ao seu assistente \n");
                printf(" pessoal de treinos! Este programa foi  \n");
                printf(" desenvolvido para ajudar voce a        \n");
                printf(" organizar sua rotina de musculacao de  \n");
                printf(" maneira simples e pratica direto no  \n");
                printf(" terminal.\n\n");
                printf(" Com ele, voce podera:\n");
                printf(" - Registrar seus treinos por sessoes;\n");
                printf(" - Acompanhar cargas, series e reps;\n");
                printf(" - Calcular seu 1RM (carga maxima);\n");
                printf(" - Monitorar sua evolucao e forca.\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 2:
                system("cls");
                printf("\n========================================\n");
                printf(" 2. GUIA DAS OPCOES DO MENU PRINCIPAL   \n");
                printf("========================================\n");
                printf(" [1] CADASTRAR TREINO: Registra exercicios...\n");
                printf(" [2] LISTAR FICHAS: Mostra treinos salvos...\n");
                printf(" [3] CALCULAR 1RM: Estima carga maxima...\n");
                printf(" [4] MELHOR PERFORMANCE: Historico de cargas...\n");
                printf(" [5] AVALIAR PERFORMANCE: Analisa forca no Terra...\n");
                printf(" [6] ALTERAR CADASTRO: Altera dados do usuario...\n");
                printf(" [7] ALTERAR FICHA: Modifica treinos salvos...\n");
                printf(" [8] MANUAL DO USUARIO: Abre este guia...\n");
                printf(" [9] SAIR: Encerra o programa.\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 3:
                system("cls");
                printf("\n========================================\n");
                printf(" 3. DICAS IMPORTANTES PARA UM BOM USO    \n");
                printf("========================================\n");
                printf(" - PADRAO DE NOMES:\n");
                printf("   Escreva o nome dos exercicios sempre\n");
                printf("   do mesmo jeito (Ex: 'Supino') para \n");
                printf("   ajudar nas buscas de performance!\n\n");
                printf(" - VALIDACAO DE DADOS:\n");
                printf("   O sistema possui travas de seguranca.\n");
                printf("   Se errar, leia a mensagem e tente de novo.\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 4:
                system("cls");
                printf("\n========================================\n");
                printf(" 4. SOBRE O CRIADOR                      \n");
                printf("========================================\n");
                printf(" Desenvolvido por: Wallace Santos       \n");
                printf(" GitHub: WallacexSantos                 \n");
                printf(" Obrigado por utilizar o sistema!       \n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 5:
                break;
        }

    } while (opcao != 5);
}

// Menu principal
void menu(struct Usuario *usuario, struct Exercicio exercicios[], struct Controle *controle)
{
    int opcao;

    do
    {
        Sleep(2000);
        system("cls");

        interface_menu();
        scanf("%d", &opcao);

        while (opcao < 1 || opcao > 9)
        {
            printf("[Erro] Opcao invalida, digite uma opcao valida entre 1 e 9:\n> ");
            scanf("%d", &opcao);
        }

        switch (opcao)
        {
            case 1:
                system("cls");
                cadastrar_treino(exercicios, controle);
                break;

            case 2:
                system("cls");
                listar_ficha_de_treino(exercicios, controle);
                break;

            case 3:
                system("cls");
                calcular_1rm();
                break;

            case 4:
                system("cls");
                melhor_performance(exercicios, controle);
                break;

            case 5:
                system("cls");
                avaliar_performance(exercicios, controle, usuario);
                break;

            case 6:
                system("cls");
                alterar_cadastro(usuario);
                break;

            case 7:
                system("cls");
                alterar_ficha_treino(exercicios, controle);
                break;

            case 8:
                system("cls");
                manual_sistema();
                break;

            case 9:
                system("cls");
                printf("\n========================================\n");
                printf("Saindo do programa...\n");
                printf("========================================\n");
                break;
        }

    } while (opcao != 9);
}

int main()
{
    struct Usuario usuario;
    struct Exercicio exercicios[999];
    struct Controle controle;

    // Inicializacao das variaveis de controle
    controle.cadastros = 0;
    controle.total_sessoes = 0;

    cadastro(&usuario);
    menu(&usuario, exercicios, &controle);

    return 0;
}
