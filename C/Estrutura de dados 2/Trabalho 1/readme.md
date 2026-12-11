Biblioteca de Grafos em C

Biblioteca desenvolvida em linguagem C para criação, leitura, representação e análise de grafos. O projeto reúne as funcionalidades desenvolvidas nas três partes do trabalho da disciplina: representações de grafos e busca em largura, grafos ponderados e caminhos mínimos com Dijkstra, e operações de coloração de vértices.

1. Objetivos

- Desenvolver uma biblioteca reutilizável para manipulação de grafos.
- Implementar diferentes representações para grafos não direcionados.
- Ler grafos a partir de arquivos de texto.
- Calcular informações estruturais, como quantidade de vértices, arestas e graus.
- Implementar algoritmos de busca e caminhos mínimos.
- Comparar estratégias de representação e implementação de algoritmos.
- Disponibilizar funções para verificar 2-coloribilidade e encontrar a menor cor disponível para um vértice.

2. Tecnologias utilizadas

- Linguagem C (padrão C11).
- GCC.
- Make.
- Bibliotecas padrão da linguagem C.

3. Estrutura do projeto

Trabalho 1/
├── dados/
│   ├── grafo_W_1.txt
│   └── coloracao/
│       ├── bipartido.txt
│       ├── nao_bipartido.txt
│       ├── desconexo_bipartido.txt
│       ├── laco.txt
│       └── q2_menor_cor.txt
├── include/
│   ├── Lista.h
│   ├── Matriz.h
│   ├── bfs.h
│   ├── Pesado.h
│   └── Coloracao.h
├── src/
│   ├── Lista.c
│   ├── Matriz.c
│   ├── bfs.c
│   ├── Pesado.c
│   ├── Coloracao.c
│   ├── main.c
│   └── main_pesado.c
├── resultados/
├── Makefile
└── README.md

Descrição dos principais arquivos

- "Lista.h" e "Lista.c": declaração e implementação da representação por lista de adjacência.
- "Matriz.h" e "Matriz.c": declaração e implementação da representação por matriz de adjacência.
- "bfs.h" e "bfs.c": funções de busca em largura para as representações por lista e matriz.
- "Pesado.h" e "Pesado.c": estrutura e operações para grafos ponderados, incluindo o algoritmo de Dijkstra e benchmark.
- "Coloracao.h" e "Coloracao.c": funções relacionadas à 2-coloribilidade e à escolha da menor cor disponível.
- "main.c": programa principal utilizado com as funcionalidades de grafos não ponderados.
- "main_pesado.c": programa utilizado para consultas e benchmarks em grafos ponderados.
- "Makefile": automatiza a compilação do projeto.
- "dados/": contém os arquivos de entrada dos grafos.
- "dados/coloracao/": contém as instâncias utilizadas nos testes de coloração.
- "resultados/": armazena resultados gerados pelas execuções.

4. Parte 1 — Representações de grafos e busca em largura

A primeira parte implementa grafos não direcionados por meio de duas estruturas: matriz de adjacência e lista de adjacência.

4.1 Matriz de adjacência

A matriz de adjacência utiliza uma estrutura bidimensional em que cada posição indica a existência ou ausência de uma aresta entre dois vértices.

- Espaço: "O(V²)".
- Vantagem: consulta direta da existência de uma aresta.
- Desvantagem: pode consumir muita memória em grafos grandes, especialmente quando são esparsos.

4.2 Lista de adjacência

A lista de adjacência mantém, para cada vértice, uma lista com seus vizinhos.

- Espaço: "O(V + E)".
- Vantagem: costuma ser mais econômica em grafos esparsos.
- Desvantagem: para verificar se dois vértices são adjacentes, pode ser necessário percorrer a lista de vizinhos.

Nas complexidades acima, "V" representa o número de vértices e "E" o número de arestas.

4.3 Leitura e informações do grafo

As funções de leitura constroem o grafo a partir de um arquivo de texto. Também são disponibilizadas operações para obter e salvar informações como:

- Número de vértices.
- Número de arestas.
- Grau mínimo.
- Grau máximo.
- Grau médio, calculado por "2E / V" para grafos não direcionados.

4.4 Busca em largura (BFS)

A biblioteca implementa BFS para as representações por matriz e lista de adjacência. A partir de um vértice inicial, a busca visita os vértices por níveis e registra:

- Vértice: identificador do vértice visitado.
- Pai: vértice pelo qual o vértice atual foi descoberto.
- Nível: distância, em quantidade de arestas, em relação à origem.

O vértice inicial tem nível zero. Vértices não alcançáveis a partir da origem permanecem com pai e nível iguais a "-1".

Complexidades:

- BFS com lista de adjacência: "O(V + E)".
- BFS com matriz de adjacência: "O(V²)".

Os resultados da busca podem ser salvos em arquivos.

5. Parte 2 — Grafos ponderados e caminhos mínimos

A segunda parte acrescenta suporte a grafos não direcionados ponderados, representados por listas de adjacência. Cada aresta armazena seu vértice de destino e um peso do tipo "double".

5.1 Funcionalidades

- Criar e liberar grafos ponderados.
- Adicionar arestas com pesos.
- Ler grafos ponderados a partir de arquivos.
- Calcular distâncias mínimas a partir de um vértice de origem.
- Armazenar os predecessores para reconstruir os caminhos mínimos.
- Executar Dijkstra com vetor ou com heap mínimo.
- Realizar benchmark para comparar os dois métodos.

5.2 Algoritmo de Dijkstra com vetor

Nesta versão, a seleção do próximo vértice com menor distância estimada é feita por uma busca em um vetor.

Complexidade aproximada: "O(V² + E)".

5.3 Algoritmo de Dijkstra com heap mínimo

Nesta versão, um heap mínimo é utilizado para selecionar o vértice com menor distância estimada. Essa estratégia tende a ser mais eficiente em grafos esparsos.

Complexidade aproximada: "O((V + E) log E)" para a estratégia implementada com heap e inserções de estimativas.

5.4 Pesos negativos

O algoritmo de Dijkstra não é adequado para grafos com arestas de peso negativo. A implementação verifica essa condição e não prossegue com o cálculo quando encontra pesos negativos.

5.5 Benchmark

A função de benchmark executa os métodos selecionados a partir de diferentes vértices de origem e registra os tempos para permitir a comparação entre Dijkstra com vetor e Dijkstra com heap mínimo. Os resultados dependem do grafo, do ambiente e das condições de execução.

6. Parte 3 — Coloração de vértices

A terceira parte acrescenta o módulo "Coloracao", que utiliza a representação por lista de adjacência ("GrafoLista").

O módulo disponibiliza operações relacionadas à coloração de vértices, utilizando conceitos de grafos bipartidos, 2-coloribilidade e algoritmo guloso.

6.1 Conceitos de coloração

A coloração de vértices consiste em atribuir cores aos vértices de um grafo de maneira que dois vértices adjacentes não recebam a mesma cor.

O número cromático representa a menor quantidade de cores necessárias para realizar uma coloração válida de um grafo.

Um grafo é considerado 2-colorível quando pode ser colorido utilizando apenas duas cores. Essa propriedade é equivalente à definição de grafo bipartido.

6.2 Verificação de 2-coloribilidade

A função:

grafo_e_2_colorivel(const GrafoLista *grafo)

verifica se é possível atribuir uma de duas cores a cada vértice, de modo que vértices ligados por uma aresta tenham cores diferentes.

A implementação utiliza a equivalência entre grafos bipartidos e grafos 2-coloríveis. É realizada uma busca em largura em cada componente conexa: um vértice recebe uma cor e seus vizinhos recebem a cor oposta.

Se uma aresta ligar dois vértices que receberam a mesma cor, o grafo não é 2-colorível.

A função considera todas as componentes do grafo, incluindo vértices isolados.

Valores de retorno:

- "1": o grafo é 2-colorível.
- "0": o grafo não é 2-colorível.

Complexidade:

- Tempo: "O(V + E)".
- Espaço: "O(V)".

6.3 Menor cor disponível para um vértice

A função:

menor_cor_disponivel(
    const GrafoLista *grafo,
    int v,
    const int *cores,
    int num_cores
)

determina a menor cor positiva que pode ser atribuída ao vértice "v", considerando as cores já atribuídas aos seus vizinhos.

O vetor "cores" representa a coloração parcial:

- "cores[i] == 0": o vértice ainda não foi colorido.
- "cores[i] > 0": cor atribuída ao vértice.

Os identificadores dos vértices recebidos pela função vão de "1" até o número de vértices do grafo.

A função identifica as cores presentes nos vizinhos já coloridos e retorna a menor cor positiva que não aparece entre eles.

Em caso de entrada inválida ou falha de alocação, retorna "-1".

Complexidade:

- Tempo: "O(grau(v) + C)".
- Espaço: "O(C)".

Onde "C" corresponde ao número de cores consideradas ("num_cores").

6.4 Algoritmo guloso

O algoritmo guloso de coloração utiliza uma estratégia de escolha local: para cada vértice, procura atribuir a menor cor positiva que ainda não esteja sendo utilizada por seus vizinhos já coloridos.

Essa estratégia permite construir colorações válidas, desde que os vértices sejam processados respeitando a regra de não atribuir cores iguais a vértices adjacentes.

A escolha da ordem dos vértices pode influenciar a quantidade total de cores utilizadas. Portanto, o algoritmo guloso não garante encontrar o número cromático mínimo em todos os grafos.

6.5 Teorema das Quatro Cores

O Teorema das Quatro Cores estabelece que qualquer grafo planar pode ser colorido utilizando no máximo quatro cores, de maneira que vértices adjacentes possuam cores diferentes.

Esse resultado é um dos conceitos teóricos relacionados ao estudo da coloração de grafos.

6.6 Instâncias de teste

Foram elaborados arquivos de entrada próprios para validar as funcionalidades de coloração, organizados no diretório "dados/coloracao/".

Os arquivos contemplam diferentes estruturas:

- "bipartido.txt": grafo bipartido.
- "nao_bipartido.txt": grafo com ciclo ímpar.
- "desconexo_bipartido.txt": grafo com componentes desconexas e vértices isolados.
- "laco.txt": grafo com laço.
- "q2_menor_cor.txt": grafo utilizado para testar a escolha da menor cor disponível.

Essas instâncias permitem verificar o comportamento das funções em diferentes situações estruturais.

7. Formato dos arquivos de entrada

7.1 Grafos não ponderados

O formato utilizado pela primeira parte contém o número de vértices na primeira linha e, nas linhas seguintes, os pares de vértices que representam as arestas.

Exemplo:

5
1 2
1 3
2 4
3 5

7.2 Grafos ponderados

Na entrada de grafos ponderados, a primeira linha informa a quantidade de vértices e as linhas seguintes informam as extremidades da aresta e seu peso.

Exemplo ilustrativo:

5
1 2 2.5
1 3 1.0
2 4 3.2
3 5 4.1

Os arquivos utilizados devem seguir o formato esperado pelas respectivas funções de leitura.

8. Compilação

É necessário ter GCC e Make instalados.

Na pasta que contém o "Makefile", execute:

make

O Makefile compila os módulos da biblioteca e gera o executável "programa".

Para remover os arquivos objeto e o executável gerados:

make clean

9. Execução

Para executar o programa principal:

./programa

No Windows, o executável poderá ser iniciado como:

programa.exe

O programa de grafos ponderados está separado em "src/main_pesado.c". Sua compilação/execução deve considerar esse arquivo principal e o módulo "src/Pesado.c", conforme os parâmetros e caminhos de entrada definidos no código.

Antes de executar, confira se os caminhos dos arquivos de entrada definidos nos programas correspondem à localização dos dados no seu ambiente.

9.1 Execução dos testes de coloração

Para compilar o programa de testes da terceira parte, execute:

make teste_coloracao

Em seguida, execute:

./teste_coloracao

O programa realiza os testes utilizando as instâncias armazenadas em "dados/coloracao/" e apresenta os resultados no terminal.

10. Organização dos resultados

Os arquivos gerados pelas execuções são armazenados nos diretórios de resultados do projeto.

- Os resultados de BFS ficam em "resultados/".
- Os arquivos relacionados às execuções e benchmarks de grafos ponderados ficam organizados na estrutura "src/resultados2/" quando utilizados pelo programa correspondente.
- Os testes de coloração apresentam seus resultados diretamente no terminal.

11. Limitações e observações

- As representações e operações descritas para as três partes trabalham com grafos não direcionados.
- A matriz de adjacência exige espaço "O(V²)" e pode não ser adequada para grafos muito grandes.
- Dijkstra pressupõe pesos não negativos.
- O desempenho dos algoritmos varia conforme o tamanho e a densidade do grafo, o hardware, o compilador e as opções de compilação.
- As funções de coloração da terceira parte operam sobre a representação por lista de adjacência.
- A função de coloração gulosa disponibilizada determina a menor cor possível para um vértice considerando seus vizinhos já coloridos; ela não executa, por si só, uma coloração completa de todos os vértices nem calcula o número cromático do grafo.
- As instâncias utilizadas para testar a coloração foram elaboradas especificamente para o projeto.
