#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TOTAL_PERGUNTAS 15
#define TOTAL_AREAS 5

/* Mesma ordem das opções A..E do site: exatas, saúde, humanas, tecnologia, artes */
const char *NOMES_AREAS[TOTAL_AREAS] = {
    "Exatas e Engenharia",
    "Saúde e Biociências",
    "Humanas e Sociais",
    "Tecnologia e Computação",
    "Artes e Comunicação"
};

const char *PERGUNTAS[TOTAL_PERGUNTAS] = {
    "Qual é a sua área favorita?",
    "Em um trabalho em grupo, você fica como:",
    "Qual tipo de notícia chama mais sua atenção?",
    "Num dia livre, o que você mais gostaria de fazer?",
    "Como você prefere aprender algo novo?",
    "Qual é a sua característica mais forte?",
    "Qual qualidade seus amigos mais dizem que tem a ver com você?",
    "Qual ambiente de trabalho você imagina para você?",
    "Que tipo de curso extra você faria por diversão?",
    "Se você ganhasse um orçamento para um projeto, usaria para:",
    "O que mais te incomoda em uma tarefa?",
    "Que tipo de conteúdo você mais consome na internet?",
    "Qual desses desafios parece mais divertido pra você?",
    "Se você pudesse escolher seu trabalho amanhã, qual seria o foco?",
    "Qual frase mais combina com você?"
};

const char *OPCOES[TOTAL_PERGUNTAS][TOTAL_AREAS] = {
    {"Matemática e Física", "Biologia e Química", "História, Sociologia e Filosofia", "Informática e Tecnologia", "Artes, Português e Redação"},
    {"Líder da parte de cálculos e organização", "Pesquisador(a) que testa na prática", "Mediador(a) que ouve e alinha o grupo", "Responsável pela parte técnica (site, programas)", "Criador(a) do visual e da apresentação"},
    {"Uma nova invenção ou descoberta da engenharia", "Um avanço na medicina ou na proteção da natureza", "Mudanças em leis, política ou sociedade", "Lançamento de uma nova tecnologia ou inteligência artificial", "Um filme, uma série ou um show de sucesso"},
    {"Resolver desafios lógicos e quebra-cabeças", "Passar tempo na natureza ou cuidar de animais e plantas", "Conversar com pessoas e conhecer histórias diferentes", "Jogar, montar um PC ou mexer em programas", "Desenhar, tocar, escrever ou editar vídeos"},
    {"Com fórmulas e exercícios", "Em experimentos e aulas práticas", "Lendo, discutindo e trocando opiniões", "Fazendo projetos e tutoriais no computador", "Com vídeos, imagens e exemplos criativos"},
    {"Raciocínio lógico", "Cuidado e empatia com os outros", "Comunicação e capacidade de ouvir", "Persistência para resolver problemas técnicos", "Criatividade e imaginação"},
    {"Você é organizado(a) e pensa em tudo com lógica", "Você é atencioso(a) e se preocupa com todo mundo", "Você é um(a) ótimo(a) ouvinte e sabe dar conselhos", "Você é curioso(a) e entende de tecnologia", "Você é criativo(a) e cheio(a) de ideias"},
    {"Escritório ou canteiro de obras, projetando e calculando", "Hospital, laboratório ou áreas ao ar livre", "Escola, tribunal, empresa ou ONG, lidando com pessoas", "Empresa de tecnologia, trabalhando com código", "Estúdio, agência ou produtora"},
    {"Robótica ou matemática avançada", "Primeiros socorros ou ciências ambientais", "Oratória ou debate", "Programação ou montagem de computadores", "Fotografia, música ou design"},
    {"Construir um protótipo de uma máquina", "Fazer uma pesquisa de campo ou um projeto de saúde", "Criar um projeto social na sua comunidade", "Desenvolver um aplicativo ou um jogo", "Produzir um curta-metragem ou um álbum"},
    {"Resultados sem precisão ou com erros de cálculo", "Falta de cuidado com a saúde e o ambiente", "Falta de diálogo e de respeito entre as pessoas", "Sistemas lentos, confusos ou que não funcionam", "Algo sem criatividade ou muito repetitivo"},
    {"Curiosidades de ciência, engenharia e matemática", "Documentários sobre animais, corpo humano e natureza", "Debates, história e assuntos sobre sociedade", "Reviews de tecnologia, jogos e programação", "Música, vídeos criativos, design e filmes"},
    {"Descobrir o padrão de uma sequência numérica", "Identificar plantas e animais por suas características", "Convencer alguém com bons argumentos", "Achar o erro em um código que não roda", "Inventar uma história ou um personagem do zero"},
    {"Planejar e calcular", "Cuidar e curar", "Ensinar e orientar", "Criar sistemas e soluções digitais", "Criar e expressar ideias"},
    {"\"Tudo pode ser explicado com lógica e números.\"", "\"Quero ajudar a cuidar da vida e do planeta.\"", "\"Entender as pessoas é o mais importante.\"", "\"Quero construir o futuro com tecnologia.\"", "\"Quero deixar minha marca com criatividade.\""}
};

void limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar(void) {
    char lixo[64];
    printf("\nPressione Enter para continuar...");
    fgets(lixo, sizeof(lixo), stdin);
}

/* Lê uma linha e devolve o primeiro caractere (ou 0 se vazia) */
char ler_caractere(void) {
    char linha[64];
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return 0;
    }
    return linha[0];
}

/* Faz uma pergunta e devolve o índice da área escolhida (0 a 4) */
int fazer_pergunta(int numero) {
    int escolha = -1;
    int i;
    char c;
    char *erro = "";

    while (escolha < 0) {
        limpar_tela();
        printf("==============================================\n");
        printf("  QUIZ DE ÁREAS - Pergunta %d de %d\n", numero + 1, TOTAL_PERGUNTAS);
        printf("==============================================\n\n");
        printf("%d. %s\n\n", numero + 1, PERGUNTAS[numero]);

        for (i = 0; i < TOTAL_AREAS; i++) {
            printf("%c - %s\n", 'A' + i, OPCOES[numero][i]);
        }

        printf("\n%s", erro);
        printf("Sua resposta (A a E): ");

        c = (char) toupper((unsigned char) ler_caractere());
        if (c >= 'A' && c < 'A' + TOTAL_AREAS) {
            escolha = c - 'A';
        } else {
            erro = "Opção inválida! Digite uma letra de A a E.\n";
        }
    }

    return escolha;
}

/* Imprime o texto e completa com espaços até a largura (conta caracteres UTF-8, não bytes) */
void imprimir_alinhado(const char *texto, int largura) {
    int caracteres = 0;
    const char *p;

    for (p = texto; *p; p++) {
        if (((unsigned char) *p & 0xC0) != 0x80) {
            caracteres++;
        }
    }

    printf("%s", texto);
    while (caracteres < largura) {
        printf(" ");
        caracteres++;
    }
}

void mostrar_resultado(int pontos[]) {
    int ordem[TOTAL_AREAS];
    int percentual[TOTAL_AREAS];
    int i, j, aux, maximo, barras;

    for (i = 0; i < TOTAL_AREAS; i++) {
        ordem[i] = i;
        percentual[i] = (int) (pontos[i] * 100.0 / TOTAL_PERGUNTAS + 0.5);
    }

    /* Ordena da maior para a menor pontuação */
    for (i = 0; i < TOTAL_AREAS - 1; i++) {
        for (j = i + 1; j < TOTAL_AREAS; j++) {
            if (pontos[ordem[j]] > pontos[ordem[i]]) {
                aux = ordem[i];
                ordem[i] = ordem[j];
                ordem[j] = aux;
            }
        }
    }

    maximo = pontos[ordem[0]];

    limpar_tela();
    printf("==============================================\n");
    printf("  SEU RESULTADO\n");
    printf("==============================================\n\n");

    printf("Maior afinidade:\n");
    for (i = 0; i < TOTAL_AREAS; i++) {
        if (pontos[ordem[i]] == maximo) {
            printf("  >> %s\n", NOMES_AREAS[ordem[i]]);
        }
    }

    printf("\nAfinidade com cada área:\n\n");
    for (i = 0; i < TOTAL_AREAS; i++) {
        int a = ordem[i];
        barras = percentual[a] / 5; /* 20 caracteres = 100% */

        imprimir_alinhado(NOMES_AREAS[a], 25);
        printf(" [");
        for (j = 0; j < 20; j++) {
            printf(j < barras ? "#" : "-");
        }
        printf("] %3d%%\n", percentual[a]);
    }

    pausar();
}

void fazer_quiz(void) {
    int pontos[TOTAL_AREAS] = {0, 0, 0, 0, 0};
    int i;

    /* Cada resposta vale 1 ponto para a área escolhida (igual ao site) */
    for (i = 0; i < TOTAL_PERGUNTAS; i++) {
        pontos[fazer_pergunta(i)]++;
    }

    mostrar_resultado(pontos);
}

int main(void) {
    int opcao = -1;
    char linha[64];

#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    while (opcao != 0) {
        limpar_tela();

        printf("==============================================\n");
        printf("RotaVocacional - Projeto 06 - Uninassau\n");
        printf("Disciplina de Coding, profa. Ana Paula\n");
        printf("==============================================\n\n");

        printf("1 - Ir para os testes\n");
        printf("0 - Sair\n\n");
        printf("Escolha uma opção: ");

        if (fgets(linha, sizeof(linha), stdin) == NULL || sscanf(linha, "%d", &opcao) != 1) {
            opcao = -1;
        }

        if (opcao == 1) {
            fazer_quiz();
        } else if (opcao == 0) {
            printf("\nAté logo!\n");
        } else {
            printf("\nOpção inválida!\n");
            pausar();
        }
    }

    return 0;
}
