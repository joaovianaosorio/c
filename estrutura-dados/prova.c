#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char modelo[50];
    char marca[30];
    int ano;
    float preco;
} CARRO;

void coletarDados(CARRO *frota, int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("\n--- Cadastro do Carro %d ---\n", i + 1);
        
        printf("Modelo: ");
        scanf(" %49[^\n]", frota[i].modelo);
        
        printf("Marca: ");
        scanf(" %29[^\n]", frota[i].marca);
        
        printf("Ano: ");
        scanf("%d", &frota[i].ano);
        
        printf("Preco: ");
        scanf("%f", &frota[i].preco);
    }
}

void exibirDados(const CARRO *frota, int qtd) {
    printf("\n=== Estoque de Carros ===\n");
    for (int i = 0; i < qtd; i++) {
        printf("%d. %s %s (%d) - R$ %.2f\n",
               i + 1,
               frota[i].marca,
               frota[i].modelo,
               frota[i].ano,
               frota[i].preco);
    }
}

void salvarBinario(const CARRO *frota, int qtd) {
    FILE *arquivo = fopen("estoque_carros.bin", "wb");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo estoque_carros.bin");
        return;
    }
    
    fwrite(&qtd, sizeof(int), 1, arquivo);
    fwrite(frota, sizeof(CARRO), qtd, arquivo);
    
    fclose(arquivo);
    printf("\nDados salvos com sucesso em 'estoque_carros.bin'.\n");
}

int main() {
    int qtd;
    
    printf("Quantos carros deseja cadastrar? ");
    if (scanf("%d", &qtd) != 1 || qtd <= 0) {
        printf("Quantidade invalida.\n");
        return 1;
    }
    
    CARRO *frota = (CARRO *)malloc(qtd * sizeof(CARRO));
    if (frota == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }
    
    coletarDados(frota, qtd);
    exibirDados(frota, qtd);
    salvarBinario(frota, qtd);
    
    free(frota);
    frota = NULL;
    
    return 0;
}