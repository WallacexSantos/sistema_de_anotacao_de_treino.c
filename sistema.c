#include <stdio.h>

void cadastro(char nome_usuario[21], int *idade, float *peso)
{
    printf("Digite o seu nome de usuario:\n");
    scanf("%20s", nome_usuario);
    printf("Digite a sua idade:\n");
    scanf("%d",&idade);
    while(idade < 12 || idade > 120)
    {
        printf("Idade invalida! A idade permitida e de 12 a 120 anos.\n");
        scanf("%d",&idade);
    }
    printf("Digite o  seu peso em KG:\n");
    scanf("%f",&peso);
    while(peso < 30 || peso > 300)
    {
        printf("Peso invalido! O peso permitido e de 30 a 300 kg.\n");
        scanf("%f",&peso);
    }
    
}

int main()
{
    char nome_usuario[21];
    int idade;
    float peso;

    cadastro(nome_usuario,&idade,&peso);

    return 0;
}
