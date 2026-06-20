/*
 * =====================================================
 * INSTITUTO FEDERAL GOIANO - CAMPUS RIO VERDE
 * Curso: Ciência da Computação - 3º Período
 * Disciplina: Teoria dos Grafos
 * Professor: Andre Cunha
 * Aluno: Luis Claudio Ferreira
 * 
 * Trabalho: Implementação do Algoritmo de Dijkstra
 * Descrição: Encontrar o caminho mínimo em grafos ponderados
 * =====================================================
 */

#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <string>
#include <cstdlib>  // Para system()

using namespace std;

// Definindo infinito como 999999 (mais fácil de visualizar que INT_MAX)
#define INFINITO 999999

// Estrutura para representar uma aresta
// Usei struct porque ficou mais organizado que pair
typedef struct Aresta {
    int destino;    // Para onde vai
    int peso;       // Custo da aresta
} Aresta;

// Typedef para a lista de adjacência (fica mais limpo)
typedef vector<vector<Aresta>> ListaAdjacencia;

// Typedef para a fila de prioridade (Min-Heap)
// Usei greater pra fila ser ordenada do menor pro maior
typedef priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> FilaPrioridade;

// Função para inicializar o grafo com V vértices
void inicializarGrafo(ListaAdjacencia& grafo, int V) {
    grafo.clear();
    grafo.resize(V);
}

// Função para adicionar uma aresta no grafo não direcionado
void adicionarAresta(ListaAdjacencia& grafo, int u, int v, int peso) {
    Aresta a1;
    a1.destino = v;
    a1.peso = peso;
    grafo[u].push_back(a1);
    
    // Como é não direcionado, adiciona nos dois sentidos
    Aresta a2;
    a2.destino = u;
    a2.peso = peso;
    grafo[v].push_back(a2);
}

// =====================================================
// ALGORITMO DE DIJKSTRA
// Complexidade: O((V + E) log V) com fila de prioridade
// =====================================================
void dijkstra(int origem, ListaAdjacencia& grafo, vector<int>& dist, vector<int>& pai) {
    int n = grafo.size();  // Número de vértices
    
    // Inicializa tudo com infinito
    dist.assign(n, INFINITO);
    pai.assign(n, -1);
    
    // Vetor pra marcar quais vértices já foram visitados
    vector<bool> visitado(n, false);
    
    // A distância da origem pra ela mesma é zero
    dist[origem] = 0;
    
    // Fila de prioridade: guarda {distancia, vertice}
    FilaPrioridade pq;
    pq.push({0, origem});// Começa com a origem na fila
    
    // Enquanto tiver vértice na fila
    while (!pq.empty()) {
        // Pega o vértice com menor distância
        int u = pq.top().second;
        pq.pop();
        
        // Se já visitou, pula (evita processar de novo)
        if (visitado[u]) {
            continue;
        }
        visitado[u] = true;// Marca como visitado
        
        // Percorre todos os vizinhos do vértice u
        for (int i = 0; i < grafo[u].size(); i++) {
            int v = grafo[u][i].destino;
            int pesoUV = grafo[u][i].peso;//
            
            // RELAXAMENTO: Verifica se o caminho passando por u é melhor
            if (!visitado[v] && dist[u] + pesoUV < dist[v]) {
                dist[v] = dist[u] + pesoUV;  // Atualiza a distância
                pai[v] = u;                   // Marca o pai (pra reconstruir o caminho)
                pq.push({dist[v], v});        // Coloca na fila
            }
        }
    }
}

// Função pra mostrar o resultado na tela
void exibirResultado(int origem, vector<int>& dist, vector<int>& pai, int V) {
    cout << "\n========================================" << endl;
    cout << "   RESULTADO DO DIJKSTRA" << endl;
    cout << "========================================" << endl;
    cout << "Vertice de origem: " << origem << endl;
    cout << "========================================\n" << endl;
    
    for (int i = 0; i < V; i++) {
        cout << "Vertice " << i << ": ";
        
        if (dist[i] == INFINITO) {
            cout << "INFINITO (nao alcancavel)" << endl;
        } else {
            cout << "Distancia = " << dist[i];
            
            // Reconstrói o caminho usando o vetor de pais
            cout << " | Caminho: ";
            vector<int> caminho;
            int atual = i;
            
            while (atual != -1) {
                caminho.push_back(atual);
                atual = pai[atual];
            }
            
            // Imprime o caminho na ordem certa (do início pro fim)
            for (int j = caminho.size() - 1; j >= 0; j--) {
                cout << caminho[j];
                if (j > 0) cout << " -> ";
            }
            cout << endl;
        }
    }
    cout << "\n========================================\n" << endl;
}

// Função pra salvar o resultado em arquivo
void salvarResultado(int origem, vector<int>& dist, vector<int>& pai, int V) {
    ofstream arquivo("saida.txt");
    
    if (!arquivo.is_open()) {
        cout << "Erro ao criar arquivo saida.txt" << endl;
        return;
    }
    
    arquivo << "========================================" << endl;
    arquivo << "   RESULTADO DO DIJKSTRA" << endl;
    arquivo << "========================================" << endl;
    arquivo << "Vertice de origem: " << origem << endl;
    arquivo << "========================================\n" << endl;
    
    for (int i = 0; i < V; i++) {
        arquivo << "Vertice " << i << ": ";
        
        if (dist[i] == INFINITO) {
            arquivo << "INFINITO (nao alcancavel)" << endl;
        } else {
            arquivo << "Distancia = " << dist[i];
            arquivo << " | Caminho: ";
            
            vector<int> caminho;
            int atual = i;
            while (atual != -1) {
                caminho.push_back(atual);
                atual = pai[atual];
            }
            
            for (int j = caminho.size() - 1; j >= 0; j--) {
                arquivo << caminho[j];
                if (j > 0) arquivo << " -> ";
            }
            arquivo << endl;
        }
    }
    arquivo << "\n========================================\n" << endl;
    
    arquivo.close();
    cout << "Resultado salvo em 'saida.txt'" << endl;
}

// =====================================================
// FUNÇÃO PRINCIPAL
// =====================================================
int main() {
    int opcao;
    int V, E;  // V = vértices, E = arestas
    ListaAdjacencia grafo;
    int origem;
    
    // Menu inicial
    cout << "========================================" << endl;
    cout << "   DIJKSTRA - CAMINHO MINIMO" << endl;
    cout << "========================================" << endl;
    cout << "Aluno: Luis Claudio Ferreira" << endl;
    cout << "Disciplina: Teoria dos Grafos" << endl;
    cout << "========================================\n" << endl;
    
    cout << "Escolha uma opcao:" << endl;
    cout << "1 - Ler grafo de arquivo" << endl;
    cout << "2 - Digitar grafo manualmente" << endl;
    cout << "Opcao: ";
    cin >> opcao;
    
    // Usando switch (é bemmais limpo que if-else)
    switch (opcao) {
        case 1: {
            // LER DO ARQUIVO
            string nomeArquivo;
            cout << "\nDigite o nome do arquivo (ex: grafo.txt): ";
            cin >> nomeArquivo;
            
            ifstream arquivo(nomeArquivo);
            
            if (!arquivo.is_open()) {
                cout << "Erro: nao foi possivel abrir o arquivo!" << endl;
                system("pause");
                return 1;
            }
            
            // Lê V e E da primeira linha
            arquivo >> V >> E;
            inicializarGrafo(grafo, V);
            
            cout << "\nLendo " << E << " arestas..." << endl;
            
            // Lê todas as arestas
            for (int i = 0; i < E; i++) {
                int u, v, w;
                arquivo >> u >> v >> w;
                
                // Validação básica
                if (u < 0 || u >= V || v < 0 || v >= V) {
                    cout << "Erro: vertice invalido na aresta " << i << endl;
                    arquivo.close();
                    system("pause");
                    return 1;
                }
                
                adicionarAresta(grafo, u, v, w);
            }
            
            arquivo.close();
            
            cout << "Arquivo lido com sucesso!" << endl;
            cout << "Digite o vertice de origem (0 a " << V-1 << "): ";
            cin >> origem;
            break;
        }
        
        case 2: {
            // DIGITAR MANUALMENTE
            cout << "\nDigite o numero de vertices (V) e arestas (E): ";
            cin >> V >> E;
            
            inicializarGrafo(grafo, V);
            
            cout << "\nDigite as " << E << " arestas no formato: origem destino peso" << endl;
            cout << "Exemplo: 0 1 4\n" << endl;
            
            for (int i = 0; i < E; i++) {
                int u, v, w;
                cin >> u >> v >> w;
                adicionarAresta(grafo, u, v, w);
            }
            
            cout << "\nDigite o vertice de origem (0 a " << V-1 << "): ";
            cin >> origem;
            break;
        }
        
        default:
            cout << "Opcao invalida!" << endl;
            system("pause");
            return 1;
    }
    
    // Valida a origem
    if (origem < 0 || origem >= V) {
        cout << "Erro: origem invalida!" << endl;
        system("pause");
        return 1;
    }
    
    // Executa o Dijkstra
    cout << "\nExecutando Dijkstra..." << endl;
    vector<int> dist, pai;
    dijkstra(origem, grafo, dist, pai);
    
    // Mostra o resultado
    exibirResultado(origem, dist, pai, V);
    
    // Salva em arquivo
    salvarResultado(origem, dist, pai, V);
    
    cout << "\nPrograma finalizado." << endl;
    system("pause"); //Pausa... minha prioridade é meu CAFÉ!
    
    return 0;
}

/*
 * OBSERVAÇÕES:
 * - Usei fila de prioridade (priority_queue) pra otimizar o algoritmo
 * - Complexidade: O((V + E) log V)
 * - Se usasse vetor simples, seria O(V^2)
 * - O grafo é não direcionado, então cada aresta é adicionada nos dois sentidos
 */