#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Headers diferentes para pausa e limpeza de tela conforme o sistema operacional
#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

#define ARQUIVO_DADOS "dados_treino.dat"
#define ARQUIVO_TEMP  "dados_treino.tmp"
#define CAPACIDADE_INICIAL 10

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
    int capacidade;        // Capacidade atual alocada no heap para exercicios
};

// Protótipo necessário por causa de chamadas mútuas (menu / listagens / avaliações <-> cadastrar_treino)
void cadastrar_treino(struct Exercicio **exercicios, struct Controle *controle);

// Funções de portabilidade (Windows / Linux / macOS)
void limpar_tela()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar_segundos(int segundos)
{
#ifdef _WIN32
    Sleep((DWORD)(segundos * 1000));
#else
    sleep((unsigned int)segundos);
#endif
}

// Compara duas strings ignorando maiúsculas e minúsculas (locale C/ASCII)
int iguais_sem_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        // Cast para unsigned char evita comportamento indefinido em char assinado
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

// Funções defensivas de leitura
// Descarta caracteres restantes na linha até '\n' ou EOF para não poluir próximas leituras
void limpar_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int texto_apenas_espacos(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)str[i]))
        {
            return 0;
        }
    }
    return 1;
}

void ler_texto(const char *mensagem, char *destino, int tamanho)
{
    while (1)
    {
        if (mensagem[0] != '\0')
        {
            printf("%s", mensagem);
        }

        if (fgets(destino, tamanho, stdin) == NULL)
        {
            destino[0] = '\0';
            return;
        }

        size_t len = strlen(destino);

        // Remove '\n' final se coube no buffer; caso contrário, limpa o excesso da linha
        if (len > 0 && destino[len - 1] == '\n')
        {
            destino[len - 1] = '\0';
        }
        else
        {
            limpar_buffer();
        }

        if (destino[0] == '\0' || texto_apenas_espacos(destino))
        {
            printf("[Erro] O campo nao pode ficar vazio! Digite novamente.\n");
            continue;
        }

        return;
    }
}

int ler_inteiro(const char *mensagem, const char *erro_intervalo, int min, int max)
{
    int valor;
    int status;
    int sobra;

    while (1)
    {
        if (mensagem[0] != '\0')
        {
            printf("%s", mensagem);
        }

        status = scanf("%d", &valor);

        if (status != 1)
        {
            printf("[Erro] Entrada invalida! Digite apenas numeros inteiros.\n");
            limpar_buffer();
            continue;
        }

        // Rejeita entradas mistas (ex.: "12abc") verificando o próximo caractere após o número
        sobra = getchar();
        if (sobra != '\n' && sobra != EOF)
        {
            ungetc(sobra, stdin);
            limpar_buffer();
            printf("[Erro] Entrada invalida! Digite apenas numeros inteiros.\n");
            continue;
        }

        if (valor < min || valor > max)
        {
            printf("%s", erro_intervalo);
            continue;
        }

        return valor;
    }
}

float ler_float(const char *mensagem, const char *erro_intervalo, float min, float max)
{
    float valor;
    int status;
    int sobra;

    while (1)
    {
        if (mensagem[0] != '\0')
        {
            printf("%s", mensagem);
        }

        status = scanf("%f", &valor);

        if (status != 1)
        {
            printf("[Erro] Entrada invalida! Digite apenas numeros (ex: 75.5).\n");
            limpar_buffer();
            continue;
        }

        // Garante que não há lixo na mesma linha após o valor numérico
        sobra = getchar();
        if (sobra != '\n' && sobra != EOF)
        {
            ungetc(sobra, stdin);
            limpar_buffer();
            printf("[Erro] Entrada invalida! Digite apenas numeros (ex: 75.5).\n");
            continue;
        }

        if (valor < min || valor > max)
        {
            printf("%s", erro_intervalo);
            continue;
        }

        return valor;
    }
}

// Garante espaço suficiente no vetor dinâmico de exercícios dobrando a capacidade quando preciso
int garantir_capacidade(struct Exercicio **exercicios, struct Controle *controle, int capacidade_minima)
{
    if (capacidade_minima <= controle->capacidade && *exercicios != NULL)
    {
        return 1;
    }

    int nova_capacidade = (controle->capacidade > 0) ? controle->capacidade : CAPACIDADE_INICIAL;
    while (nova_capacidade < capacidade_minima)
    {
        nova_capacidade *= 2;
    }

    // Ponteiro temporário evita perder *exercicios caso o realloc retorne NULL
    struct Exercicio *temp = realloc(*exercicios, (size_t)nova_capacidade * sizeof(struct Exercicio));
    if (temp == NULL)
    {
        printf("[Erro] Falha ao alocar memoria para os exercicios.\n");
        return 0;
    }

    *exercicios = temp;
    controle->capacidade = nova_capacidade;
    return 1;
}

// Grava em arquivo temporário primeiro e só substitui o arquivo final se tudo for escrito com sucesso
int salvar_dados(const struct Usuario *usuario, const struct Exercicio *exercicios, const struct Controle *controle)
{
    FILE *arq = fopen(ARQUIVO_TEMP, "wb");
    if (arq == NULL)
    {
        printf("[Erro] Nao foi possivel criar arquivo temporario para salvar os dados.\n");
        return 0;
    }

    size_t ok_user = fwrite(usuario, sizeof(struct Usuario), 1, arq);
    size_t ok_ctrl = fwrite(controle, sizeof(struct Controle), 1, arq);
    size_t ok_ex = 1;

    if (controle->cadastros > 0)
    {
        if (exercicios == NULL)
        {
            ok_ex = 0;
        }
        else
        {
            ok_ex = (fwrite(exercicios, sizeof(struct Exercicio), (size_t)controle->cadastros, arq) == (size_t)controle->cadastros);
        }
    }

    if (fclose(arq) != 0)
    {
        remove(ARQUIVO_TEMP);
        printf("[Erro] Falha ao fechar o arquivo temporario.\n");
        return 0;
    }

    if (ok_user != 1 || ok_ctrl != 1 || !ok_ex)
    {
        remove(ARQUIVO_TEMP);
        printf("[Erro] Falha ao gravar todos os dados. O arquivo original foi preservado.\n");
        return 0;
    }

    remove(ARQUIVO_DADOS);
    if (rename(ARQUIVO_TEMP, ARQUIVO_DADOS) != 0)
    {
        printf("[Erro] Nao foi possivel atualizar o arquivo de dados final.\n");
        return 0;
    }

    return 1;
}

// Carrega os dados do arquivo binário para um novo bloco alocado antes de liberar o antigo
int carregar_dados(struct Usuario *usuario, struct Exercicio **exercicios, struct Controle *controle)
{
    FILE *arq = fopen(ARQUIVO_DADOS, "rb");
    if (arq == NULL)
    {
        return 0;
    }

    struct Usuario temp_user;
    struct Controle temp_ctrl;

    if (fread(&temp_user, sizeof(struct Usuario), 1, arq) != 1 ||
        fread(&temp_ctrl, sizeof(struct Controle), 1, arq) != 1)
    {
        fclose(arq);
        return 0;
    }

    if (temp_ctrl.cadastros < 0 || temp_ctrl.total_sessoes < 0)
    {
        fclose(arq);
        return 0;
    }

    int cap_alvo = (temp_ctrl.cadastros > CAPACIDADE_INICIAL) ? temp_ctrl.cadastros : CAPACIDADE_INICIAL;
    struct Exercicio *novo_bloco = malloc((size_t)cap_alvo * sizeof(struct Exercicio));
    if (novo_bloco == NULL)
    {
        fclose(arq);
        return 0;
    }

    if (temp_ctrl.cadastros > 0)
    {
        if (fread(novo_bloco, sizeof(struct Exercicio), (size_t)temp_ctrl.cadastros, arq) != (size_t)temp_ctrl.cadastros)
        {
            free(novo_bloco);
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);

    // Só substitui e libera o bloco anterior após validar toda a leitura do arquivo
    free(*exercicios);
    *exercicios = novo_bloco;
    *usuario = temp_user;
    *controle = temp_ctrl;
    controle->capacidade = cap_alvo;
    return 1;
}

// Mensagem de boas-vindas do Lift Plus
void boas_vindas_lift_plus(const struct Usuario *usuario)
{
    printf("\n========================================\n");
    printf("        BEM-VINDO AO LIFT PLUS!         \n");
    printf("========================================\n");
    printf(" Ola, %s!\n", usuario->nome_usuario);
    printf(" O Lift Plus e o seu assistente de\n");
    printf(" musculacao para registrar sessoes,\n");
    printf(" acompanhar cargas e evoluir seu 1RM.\n");
    printf("========================================\n");
}

// Declarações de interface
void interface_menu()
{
    printf("\n========================================\n");
    printf("         LIFT PLUS - MENU PRINCIPAL     \n");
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
    printf("     MANUAL DO USUARIO - LIFT PLUS      \n");
    printf("========================================\n");
    printf("[1] Introducao e Boas-Vindas\n");
    printf("[2] Guia das Opcoes do Menu Principal\n");
    printf("[3] Dicas Importantes para um Bom Uso\n");
    printf("[4] Sobre o Lift Plus e o Criador\n");
    printf("[5] Voltar ao Menu Principal\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

// Funções relacionadas ao cadastro do usuário
void cadastro_nome(struct Usuario *usuario)
{
    printf("\n========================================\n");
    printf("       CADASTRO DE USUARIO - LIFT PLUS  \n");
    printf("========================================\n");
    ler_texto(
        "Digite o seu nome (max. 20 caracteres):\n> ",
        usuario->nome_usuario,
        sizeof(usuario->nome_usuario)
    );
}

void cadastro_idade(struct Usuario *usuario)
{
    usuario->idade = ler_inteiro(
        "Digite a sua idade:\n> ",
        "[Erro] Idade invalida! A idade permitida e de 12 a 120 anos.\n",
        12, 120
    );
}

void cadastro_peso(struct Usuario *usuario)
{
    usuario->peso = ler_float(
        "Digite o seu peso em KG:\n> ",
        "[Erro] Peso invalido! O peso permitido e de 30 a 300 kg.\n",
        30.0f, 300.0f
    );
}

void cadastro(struct Usuario *usuario)
{
    cadastro_nome(usuario);
    cadastro_idade(usuario);
    cadastro_peso(usuario);

    printf("\n========================================\n");
    printf("   BEM-VINDO AO LIFT PLUS, %s!\n", usuario->nome_usuario);
    printf("   Cadastro concluido. Bom treino!\n");
    printf("========================================\n");
}

void alterar_cadastro(struct Usuario *usuario)
{
    int opcao;

    interface_alterar_cadastro();
    opcao = ler_inteiro(
        "",
        "[Erro] Opcao invalida, digite um valor entre 1 e 5:\n> ",
        1, 5
    );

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

// Recebe ponteiro duplo para poder realocar o vetor de exercícios no heap se faltar espaço
void cadastrar_treino(struct Exercicio **exercicios, struct Controle *controle)
{
    int quant_exercicios = 0;
    int grupo_atual = controle->total_sessoes;
    int qtd_series;

    printf("\n========================================\n");
    printf("             CADASTRAR TREINO           \n");
    printf("========================================\n");

    quant_exercicios = ler_inteiro(
        "O treino teve quantos exercicios? (Max. 10)\n> ",
        "[Erro] Digite uma quantidade entre 1 e 10:\n",
        1, 10
    );

    if (!garantir_capacidade(exercicios, controle, controle->cadastros + quant_exercicios))
    {
        return;
    }

    for (int i = 0; i < quant_exercicios; i++)
    {
        struct Exercicio *atual = &(*exercicios)[controle->cadastros];

        printf("\n--- Exercicio %d de %d ---\n", i + 1, quant_exercicios);
        ler_texto(
            "Digite o nome do exercicio:\n> ",
            atual->nomes_exercicios,
            sizeof(atual->nomes_exercicios)
        );

        qtd_series = ler_inteiro(
            "Digite a quantidade de series:\n> ",
            "[Erro] Digite uma quantidade de series entre 1 e 10:\n",
            1, 10
        );

        atual->series = qtd_series;

        for (int j = 0; j < qtd_series; j++)
        {
            printf("  -> Serie %d - Repeticoes:\n", j + 1);
            atual->repeticoes[j] = ler_inteiro(
                "  > ",
                "[Erro] Digite um numero de repeticoes entre 1 e 1000:\n",
                1, 1000
            );

            printf("  -> Serie %d - Carga (kg):\n", j + 1);
            atual->carga[j] = ler_float(
                "  > ",
                "[Erro] Digite uma carga maior que zero:\n",
                0.01f, 2000.0f
            );
        }

        // Associa o exercício ao grupo da sessão atual
        atual->grupo = grupo_atual;

        controle->cadastros++;
        printf("\n[Sucesso] Exercicio cadastrado\n");
    }

    controle->total_sessoes++;
    printf("========================================\n");
}

void nenhum_cadastro_encontrado(struct Exercicio **exercicios, struct Controle *controle)
{
    int opcao;

    printf("\nNenhum exercicio cadastrado ate o momento.\n");
    printf("\n[0] Retornar ao menu");
    printf("\n[1] Cadastrar treino\n");

    opcao = ler_inteiro(
        "> ",
        "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
        0, 1
    );

    switch (opcao)
    {
        case 0:
            break;

        case 1:
            limpar_tela();
            cadastrar_treino(exercicios, controle);
            break;
    }
}

// Função exclusiva para exibir as fichas agrupadas por sessão (grupo)
void exibir_fichas(const struct Exercicio *exercicios, const struct Controle *controle)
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
void listar_ficha_de_treino(struct Exercicio **exercicios, struct Controle *controle)
{
    int opcao;

    if (controle->cadastros == 0)
    {
        nenhum_cadastro_encontrado(exercicios, controle);
        return;
    }

    exibir_fichas(*exercicios, controle);

    printf("\nVoltar ao menu ou cadastrar mais treinos.\n");
    printf("\n[0] Retornar ao menu");
    printf("\n[1] Cadastrar treino\n");

    opcao = ler_inteiro(
        "> ",
        "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
        0, 1
    );

    switch (opcao)
    {
        case 0:
            break;

        case 1:
            limpar_tela();
            cadastrar_treino(exercicios, controle);
            break;
    }
}

// Função para alterar ficha de treino
void alterar_ficha_treino(struct Exercicio *exercicios, const struct Controle *controle)
{
    int ficha_escolhida;
    int grupo_alvo;

    if (controle->cadastros == 0)
    {
        printf("\nNenhum exercicio cadastrado ate o momento.\n");
        return;
    }

    exibir_fichas(exercicios, controle);

    printf("\n========================================\n");
    printf("         ALTERAR FICHA DE TREINO        \n");
    printf("========================================\n");

    char msg_ficha[100];
    char msg_erro_ficha[120];
    snprintf(msg_ficha, sizeof(msg_ficha),
             "Digite o numero da ficha que deseja alterar (1 a %d):\n> ",
             controle->total_sessoes);
    snprintf(msg_erro_ficha, sizeof(msg_erro_ficha),
             "[ERRO] Ficha invalida! Digite um numero entre 1 e %d:\n",
             controle->total_sessoes);

    ficha_escolhida = ler_inteiro(msg_ficha, msg_erro_ficha, 1, controle->total_sessoes);
    grupo_alvo = ficha_escolhida - 1;

    for (int i = 0; i < controle->cadastros; i++)
    {
        if (exercicios[i].grupo == grupo_alvo)
        {
            printf("\n--- Alterando Exercicio: %s ---\n",
                   exercicios[i].nomes_exercicios);

            ler_texto(
                "Novo nome do exercicio:\n> ",
                exercicios[i].nomes_exercicios,
                sizeof(exercicios[i].nomes_exercicios)
            );

            int nova_qtd_series = ler_inteiro(
                "Nova quantidade de series:\n> ",
                "[Erro] Digite uma quantidade de series entre 1 e 10:\n",
                1, 10
            );

            exercicios[i].series = nova_qtd_series;

            for (int j = 0; j < nova_qtd_series; j++)
            {
                printf("  -> Serie %d - Novas repeticoes:\n", j + 1);
                exercicios[i].repeticoes[j] = ler_inteiro(
                    "  > ",
                    "[Erro] Digite um numero de repeticoes entre 1 e 1000:\n",
                    1, 1000
                );

                printf("  -> Serie %d - Nova carga (kg):\n", j + 1);
                exercicios[i].carga[j] = ler_float(
                    "  > ",
                    "[Erro] Digite uma carga maior que zero:\n",
                    0.01f, 2000.0f
                );
            }

            printf("\n[Sucesso] Exercicio atualizado!\n");
        }
    }

    printf("\n========================================\n");
    printf("       FICHA ATUALIZADA COM SUCESSO     \n");
    printf("========================================\n");
}

// Fórmula de Epley para estimar 1 repetição máxima (1RM)
float calcular_formula_1rm(float carga, int reps)
{
    return carga * (1.0f + reps / 30.0f);
}

int terra_registrado(const char *nome)
{
    if (iguais_sem_case(nome, "terra") ||
        iguais_sem_case(nome, "levantamento_terra") ||
        iguais_sem_case(nome, "levantamento terra"))
    {
        return 1;
    }
    return 0;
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

        carga = ler_float(
            "Digite a carga levantada (kg):\n> ",
            "[Erro] Digite um valor maior que zero:\n",
            0.01f, 2000.0f
        );

        reps = ler_inteiro(
            "Digite a quantidade de repeticoes:\n> ",
            "[Erro] Digite um valor entre 1 e 1000:\n",
            1, 1000
        );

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
        printf("\n[1] Calcular novamente\n");

        opcao = ler_inteiro(
            "> ",
            "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
            0, 1
        );

        if (opcao == 1)
        {
            limpar_tela();
        }

    } while (opcao == 1);
}

void melhor_performance(struct Exercicio **exercicios, struct Controle *controle)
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
        float maior_1rm = 0.0f;
        float melhor_carga = 0.0f;
        int melhores_reps = 0;
        int melhor_serie = 0;
        int melhor_sessao = 0;
        const struct Exercicio *lista = *exercicios;

        printf("\n========================================\n");
        printf("            MELHOR PERFORMANCE          \n");
        printf("========================================\n");

        ler_texto(
            "Digite o nome do exercicio que voce deseja analisar:\n> ",
            pesquisa,
            sizeof(pesquisa)
        );

        printf("\n--- Resultados para \"%s\" ---\n", pesquisa);

        for (int i = 0; i < controle->cadastros; i++)
        {
            if (iguais_sem_case(lista[i].nomes_exercicios, pesquisa))
            {
                encontrados++;
                printf("\n[Ocorrencia %d] (Sessao/Grupo: %d)\n", encontrados, lista[i].grupo + 1);
                printf("  * Exercicio: %s\n", lista[i].nomes_exercicios);
                printf("    Series: %d\n", lista[i].series);

                for (int j = 0; j < lista[i].series; j++)
                {
                    float carga_atual = lista[i].carga[j];
                    int reps_atual = lista[i].repeticoes[j];
                    float rm_atual = calcular_formula_1rm(carga_atual, reps_atual);

                    printf("      -> Serie %d: %d reps | %.2f kg (1RM est.: %.2f kg)\n",
                           j + 1,
                           reps_atual,
                           carga_atual,
                           rm_atual);

                    if (rm_atual > maior_1rm)
                    {
                        maior_1rm = rm_atual;
                        melhor_carga = carga_atual;
                        melhores_reps = reps_atual;
                        melhor_serie = j + 1;
                        melhor_sessao = lista[i].grupo + 1;
                    }
                }
            }
        }

        if (encontrados == 0)
        {
            printf("\nNenhum exercicio com o nome \"%s\" foi encontrado.\n", pesquisa);
        }
        else
        {
            printf("\n----------------------------------------\n");
            printf("MAIOR 1RM ESTIMADO PARA \"%s\":\n", pesquisa);
            printf("- 1RM estimado: %.2f kg\n", maior_1rm);
            printf("- Serie recorde: %.2f kg x %d reps\n", melhor_carga, melhores_reps);
            printf("- Localizacao: Ficha/Sessao %d | Serie %d\n", melhor_sessao, melhor_serie);
        }

        printf("========================================\n");
        printf("\nVoltar ao menu ou cadastrar mais treinos.\n");
        printf("\n[0] Retornar ao menu");
        printf("\n[1] Cadastrar novo treino\n");

        opcao = ler_inteiro(
            "> ",
            "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
            0, 1
        );

        switch (opcao)
        {
            case 0:
                break;

            case 1:
                limpar_tela();
                cadastrar_treino(exercicios, controle);
                break;
        }
    }
}

void avaliar_performance(struct Exercicio **exercicios, struct Controle *controle, struct Usuario *usuario)
{
    // Linhas: faixas etárias (12-17, 18-29, 30-39, 40-49, 50-59, 60-69, 70+)
    // Colunas: multiplicadores do peso corporal para iniciante, intermediario e avancado
    float tabela_terra_3col[7][3] = {
        { 0.8,  1.3,  2.0 },
        { 1.0,  1.7,  2.4 },
        { 0.9,  1.6,  2.2 },
        { 0.8,  1.4,  2.0 },
        { 0.7,  1.2,  1.7 },
        { 0.5,  0.9,  1.4 },
        { 0.4,  0.7,  1.1 }
    };

    int opcao;

    do
    {
        float melhor_1rm = 0.0f;
        float melhor_carga = 0.0f;
        int melhores_reps = 0;
        int melhor_sessao = -1;
        int encontrou_terra = 0;
        int faixa_etaria = -1;
        float proporcao;
        const struct Exercicio *lista = *exercicios;

        limpar_tela();
        printf("\n========================================\n");
        printf("         AVALIAR PERFORMANCE (TERRA)    \n");
        printf("========================================\n");
        printf("Usuario: %s\n", usuario->nome_usuario);
        printf("Idade registrada: %d anos\n", usuario->idade);
        printf("Peso registrado: %.2f kg\n", usuario->peso);

        for (int i = 0; i < controle->cadastros; i++)
        {
            if (terra_registrado(lista[i].nomes_exercicios))
            {
                for (int j = 0; j < lista[i].series; j++)
                {
                    float carga_atual = lista[i].carga[j];
                    int reps_atual = lista[i].repeticoes[j];
                    float rm_atual = calcular_formula_1rm(carga_atual, reps_atual);

                    if (!encontrou_terra || rm_atual > melhor_1rm)
                    {
                        encontrou_terra = 1;
                        melhor_1rm = rm_atual;
                        melhor_carga = carga_atual;
                        melhores_reps = reps_atual;
                        melhor_sessao = lista[i].grupo + 1;
                    }
                }
            }
        }

        if (!encontrou_terra)
        {
            printf("\nNenhum registro de Levantamento Terra encontrado nas fichas.\n");
            printf("Cadastre um treino com o nome \"Terra\" (ou \"Levantamento Terra\")\n");
            printf("para calcular seu 1RM automaticamente.\n");
            printf("========================================\n");
            printf("\n[0] Retornar ao menu");
            printf("\n[1] Cadastrar treino\n");

            opcao = ler_inteiro(
                "> ",
                "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
                0, 1
            );

            if (opcao == 1)
            {
                limpar_tela();
                cadastrar_treino(exercicios, controle);
            }
            return;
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

        proporcao = melhor_1rm / usuario->peso;

        printf("\n----------------------------------------\n");
        printf("MELHOR MARCA ENCONTRADA (SESSAO %d):\n", melhor_sessao);
        printf("- Serie de referencia: %.2f kg x %d reps\n", melhor_carga, melhores_reps);
        printf("- 1RM estimado: %.2f kg\n", melhor_1rm);
        printf("- Peso corporal: %.2f kg\n", usuario->peso);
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
        printf("\n[0] Retornar ao menu");
        printf("\n[1] Atualizar / avaliar novamente\n");

        opcao = ler_inteiro(
            "> ",
            "\n[ERRO] Digite uma opcao entre 0 e 1:\n",
            0, 1
        );

    } while (opcao == 1);
}

void manual_sistema()
{
    int opcao;

    do
    {
        limpar_tela();
        interface_menu_manual();
        opcao = ler_inteiro(
            "",
            "[Erro] Opcao invalida! Digite um valor entre 1 e 5:\n> ",
            1, 5
        );

        switch (opcao)
        {
            case 1:
                limpar_tela();
                printf("\n========================================\n");
                printf(" 1. INTRODUCAO E BOAS-VINDAS\n");
                printf("----------------------------------------\n");
                printf(" Bem-vindo ao LIFT PLUS!\n\n");
                printf(" O Lift Plus foi criado para ajudar voce\n");
                printf(" a organizar treinos, registrar series,\n");
                printf(" cargas e repeticoes, estimar seu 1RM e\n");
                printf(" acompanhar sua evolucao direto no\n");
                printf(" terminal.\n\n");
                printf(" Com o Lift Plus, voce pode:\n");
                printf(" - Cadastrar fichas por sessao de treino;\n");
                printf(" - Consultar historico e melhor 1RM;\n");
                printf(" - Avaliar sua forca no Levantamento Terra;\n");
                printf(" - Alterar cadastro e fichas salvas.\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 2:
                limpar_tela();
                printf("\n========================================\n");
                printf(" 2. GUIA DAS OPCOES DO LIFT PLUS        \n");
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
                limpar_tela();
                printf("\n========================================\n");
                printf(" 3. DICAS IMPORTANTES PARA UM BOM USO    \n");
                printf("========================================\n");
                printf(" - PADRAO DE NOMES NO LIFT PLUS:\n");
                printf("   Escreva o nome dos exercicios sempre\n");
                printf("   do mesmo jeito (Ex: 'Supino') para \n");
                printf("   ajudar nas buscas de performance!\n\n");
                printf(" - VALIDACAO DE DADOS:\n");
                printf("   O Lift Plus possui travas de seguranca.\n");
                printf("   Se errar, leia a mensagem e tente de novo.\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 4:
                limpar_tela();
                printf("\n========================================\n");
                printf(" 4. SOBRE O LIFT PLUS E O CRIADOR       \n");
                printf("========================================\n");
                printf(" Projeto: Lift Plus\n");
                printf(" Desenvolvido por: Wallace Santos\n");
                printf(" GitHub: WallacexSantos\n");
                printf(" Obrigado por treinar com o Lift Plus!\n");
                printf("========================================\n");
                printf("Pressione ENTER para voltar ao menu do manual...");
                getchar();
                break;

            case 5:
                break;
        }

    } while (opcao != 5);
}

// Menu principal (salva alterações em cadastro, fichas e cadastros de treino)
void menu(struct Usuario *usuario, struct Exercicio **exercicios, struct Controle *controle)
{
    int opcao;

    do
    {
        pausar_segundos(2);
        limpar_tela();

        interface_menu();
        opcao = ler_inteiro(
            "",
            "[Erro] Opcao invalida, digite uma opcao valida entre 1 e 9:\n> ",
            1, 9
        );

        switch (opcao)
        {
            case 1:
                limpar_tela();
                cadastrar_treino(exercicios, controle);
                salvar_dados(usuario, *exercicios, controle);
                break;

            case 2:
                limpar_tela();
                listar_ficha_de_treino(exercicios, controle);
                break;

            case 3:
                limpar_tela();
                calcular_1rm();
                break;

            case 4:
                limpar_tela();
                melhor_performance(exercicios, controle);
                break;

            case 5:
                avaliar_performance(exercicios, controle, usuario);
                break;

            case 6:
                limpar_tela();
                alterar_cadastro(usuario);
                salvar_dados(usuario, *exercicios, controle);
                break;

            case 7:
                limpar_tela();
                alterar_ficha_treino(*exercicios, controle);
                salvar_dados(usuario, *exercicios, controle);
                break;

            case 8:
                manual_sistema();
                break;

            case 9:
                salvar_dados(usuario, *exercicios, controle);
                limpar_tela();
                printf("Saindo do Lift Plus... Ate mais!\n");
                break;
        }

    } while (opcao != 9);
}

int main()
{
    struct Usuario usuario = {0};
    struct Controle controle = {0};
    controle.capacidade = CAPACIDADE_INICIAL;

    // Alocação inicial no heap; libera no final da main para evitar vazamento de memória
    struct Exercicio *exercicios = malloc((size_t)controle.capacidade * sizeof(struct Exercicio));
    if (exercicios == NULL)
    {
        printf("[Erro] Memoria insuficiente para iniciar o Lift Plus.\n");
        return 1;
    }

    if (!carregar_dados(&usuario, &exercicios, &controle))
    {
        cadastro(&usuario);
        salvar_dados(&usuario, exercicios, &controle);
    }
    else
    {
        boas_vindas_lift_plus(&usuario);
        pausar_segundos(2);
    }

    menu(&usuario, &exercicios, &controle);

    free(exercicios);
    exercicios = NULL;

    return 0;
}
