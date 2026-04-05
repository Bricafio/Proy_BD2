#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;
struct HNSWNode;
class HNSWN;

// Estoy implementado la estructura descrita en el paper con enfoque POO
// "Efficient and robust approximate nearest
// neighbor search using Hierarchical Navigable
// Small World graphs"

// [GLOSARIO DE TÉRMINOS]:
// -- ATRIBUTOS
// LEVEL = L (nivel máximo [0 - n] del nodo actual)
// COORDS = (coordeandas del nodo en el espacio)
// MAX_CONNECTIONS = M_max_0 (Máximo de conexiones posibles de un nodo, M_max_0 = 2*M)
// NEIGHBORS_AT[LEVEL][MAX_CONNECTIONS] = e (matriz dinámica con los vecinos de un nodo por level)
// CURR_QUERY ≈ v (valor de la última query ejecutada)

float distance(double *a_coords, double *b_coords, unsigned short dimension)
{
    float power_distance = 0;
    for (int i = 0; i < dimension; i++)
        power_distance += pow(a_coords[i] - b_coords[i], 2);
    return power_distance;
};

struct minDistanceQuery{
    double *QUERY_COORDS;
    unsigned short QUERY_DIMENSION;
    minDistanceQuery(double *query_coords, unsigned short query_dimension)
        : QUERY_COORDS(query_coords), QUERY_DIMENSION(query_dimension) {};
    bool operator()(HNSWNode *a, HNSWNode *b);
}; typedef priority_queue<HNSWNode *, vector<HNSWNode *>, minDistanceQuery> MIN_DISTANCE_QUERY;

struct maxDistanceQuery{
    double *QUERY_COORDS;
    unsigned short QUERY_DIMENSION;
    maxDistanceQuery(double *query_coords, unsigned short query_dimension)
        : QUERY_COORDS(query_coords), QUERY_DIMENSION(query_dimension) {};
    bool operator()(HNSWNode *a, HNSWNode *b);
}; typedef priority_queue<HNSWNode *, vector<HNSWNode *>, maxDistanceQuery> MAX_DISTANCE_QUERY;

struct HNSWNode
{
    unsigned long long ID;
    unsigned short LEVEL;
    double *COORDS;
    MAX_DISTANCE_QUERY *NEIGHBORS_AT;
    unsigned long long CURR_QUERY = 0;

    HNSWNode(double *query, unsigned long long id, unsigned short dimension, float level_factor)
    {   
        this->ID = id;
        this->LEVEL = (unsigned short)(-log((float)(rand() + 1.0f) / (RAND_MAX + 1.0f)) * level_factor);
        this->COORDS = new double[dimension];
        for(int i=0; i < dimension; i++) this->COORDS[i] = query[i];
        this->NEIGHBORS_AT = (MAX_DISTANCE_QUERY *)(operator new[]((LEVEL + 1) * sizeof(MAX_DISTANCE_QUERY)));
        for (int i = 0; i <= LEVEL; i++)
            new (&this->NEIGHBORS_AT[i]) MAX_DISTANCE_QUERY(maxDistanceQuery(this->COORDS, dimension));
    };

    ~HNSWNode()
    {
        for (int i = 0; i <= LEVEL; i++)
        {
            while (!this->NEIGHBORS_AT[i].empty())
            {
                delete NEIGHBORS_AT->top();
                NEIGHBORS_AT[i].pop();
            }
        }
        delete[] this->NEIGHBORS_AT;
    };
};

inline bool maxDistanceQuery::operator()(HNSWNode *a, HNSWNode *b){
    float power_distance_a = distance(QUERY_COORDS, a->COORDS, QUERY_DIMENSION);
    float power_distance_b = distance(QUERY_COORDS, b->COORDS, QUERY_DIMENSION);
    return (power_distance_a < power_distance_b) ? true : false;
};

inline bool minDistanceQuery::operator()(HNSWNode *a, HNSWNode *b){
    float power_distance_a = distance(QUERY_COORDS, a->COORDS, QUERY_DIMENSION);
    float power_distance_b = distance(QUERY_COORDS, b->COORDS, QUERY_DIMENSION);
    return (power_distance_a > power_distance_b) ? true : false;
};

// [GLOSARIO DE TÉRMINOS]:
// -- TIPOS
// MIN_DISTANCE_QUERY (min_heap/priority_queue de distancias con respecto a una query)
// MAX_DISTANCE_QUERY (max_heap/priority_queue de distancias con respecto a una query)
//
// -- ATRIBUTOS
// AVG_CONNECTIONS = M (conexiones promedio de un nodo)
// MAX_CONNECTIONS:  M_max = AVG_CONNECTIONS (máximo de conexiones del level L al 1; fijado por resultados)
//                   M_max_0 = 2*AVG_CONNECTIONS (máximo de conexiones en level 0; fijado por resultados)
// LEVEL_FACTOR = ML (factor de ascenso de nivel, fijado en 1/ln(M) por resultados del paper)
// DIMENSION = d (dimension estática del vector de valores de los nodos)
// N_CANDIDATES = efConstruction (candidatos retornados por busqueda en level)
// ENTRY_NODE = ep (Nodo en el max level, entrada para la busqueda)
// QUERY_COUNTER ≈ v (Contado de query global actual + CURR_QUERY = si el nodo ha sido visitado)
//
// -- PARAMETROS
// query = q (vector de valores del: nodo a insertar o punto de búsqueda)
// curr_level = lc (nivel actual)
// k_neighbors = K (k vecinos más cercanos)

class HNSW
{
private:
    unsigned short DIMENSION;
    float LEVEL_FACTOR;
    unsigned short N_CANDIDATES;
    unsigned short AVG_CONNECTIONS;
    HNSWNode *ENTRY_NODE = nullptr;
    unsigned long long QUERY_COUNTER = 0;
    unsigned long long NODES_COUNTER = 0;

    MAX_DISTANCE_QUERY searchInLevel(double *query, HNSWNode *entry_node, unsigned short curr_level, unsigned short n_candidates)
    {
        // v = lista de nodos visitados se controla mediante el atributo: CURR_QUERY (nodo) == QUERY_COUNTER (global)
        MIN_DISTANCE_QUERY candidates(minDistanceQuery(query, DIMENSION)); // C = Nodos en exploracion
        MAX_DISTANCE_QUERY results(maxDistanceQuery(query, DIMENSION));    // W = Nodos a devolver
        candidates.push(entry_node);                                       // C <- ep (nodo de entrada)  
        results.push(entry_node);                                          // W <- ep (nodo de entrada)   
        this->QUERY_COUNTER += 1; 
        entry_node->CURR_QUERY = QUERY_COUNTER;
        while (candidates.size() > 0) 
        {
            HNSWNode *candidate = candidates.top(); candidates.pop();
            HNSWNode *result = results.top();
            if (distance(query, candidate->COORDS) > distance(query, result->COORDS)) break;
            // No puede ser MIN_DISTANCE_QUERY si el query no coincide, por lo que se deriva la deducion de su tipo
            auto neighbors = candidate->NEIGHBORS_AT[curr_level];
            while (neighbors.size() > 0)
            {
                HNSWNode *neighbor = neighbors.top(); neighbors.pop();
                if (neighbor->CURR_QUERY == QUERY_COUNTER) continue;
                neighbor->CURR_QUERY = QUERY_COUNTER;
                if (distance(query, neighbor->COORDS, DIMENSION) < distance(query, result->COORDS, DIMENSION) || results.size() < n_candidates)
                {
                    candidates.push(neighbor);
                    results.push(neighbor);
                    if (results.size() > n_candidates)
                    {
                        results.pop();
                        result = candidates.top();
                    }
                }
            }
        };
        return results;
    };

public:
    HNSW(
        unsigned short dimension,
        unsigned short n_candidates = 100,
        unsigned short avg_connections = 16,
        float level_factor = -1) 
        :DIMENSION(dimension),
        N_CANDIDATES(n_candidates),
        AVG_CONNECTIONS(avg_connections),
        LEVEL_FACTOR((level_factor <= 0)? 1 / log(avg_connections): level_factor)
    {};

    void insert(double *query)
    {
        HNSWNode *new_node = new HNSWNode(query, NODES_COUNTER, AVG_CONNECTIONS, LEVEL_FACTOR);
        if (this->ENTRY_NODE == nullptr || this->ENTRY_NODE->LEVEL < new_node->LEVEL) this->ENTRY_NODE = new_node;
        HNSWNode *entry_point = ENTRY_NODE;
        int curr_level = ENTRY_NODE->LEVEL;
        while (curr_level > new_node->LEVEL)
        {
            MAX_DISTANCE_QUERY candidates = searchInLevel(new_node->COORDS, entry_point, curr_level, 1);
            entry_point = candidates.top();
            curr_level--;
        }
        while (curr_level >= 0)
        {
            MAX_DISTANCE_QUERY candidates = searchInLevel(new_node->COORDS, entry_point, curr_level, N_CANDIDATES);
            
            int max_conections = (curr_level == 0) ? 2 * AVG_CONNECTIONS : AVG_CONNECTIONS;
            while (candidates.size() > max_conections)
                candidates.pop(); // vecinos más cercanos - version simple
            while (candidates.size() > 0)
            {
                HNSWNode *neighbor_node = candidates.top(); candidates.pop();
                if (neighbor_node->ID == new_node->ID) continue;
                neighbor_node->NEIGHBORS_AT[curr_level].push(new_node);
                new_node->NEIGHBORS_AT[curr_level].push(neighbor_node);
            }
            MAX_DISTANCE_QUERY neighbors = new_node->NEIGHBORS_AT[curr_level];
            while (neighbors.size() > 0)
            {
                HNSWNode *neighbor = neighbors.top();
                if (neighbor->NEIGHBORS_AT[curr_level].size() > max_conections)
                    neighbor->NEIGHBORS_AT[curr_level].pop(); // vecinos más cercanos - version simple
                neighbors.pop();
            }
            curr_level--;
        }
        this->NODES_COUNTER += 1;
    };

    vector<HNSWNode*> searchKNN(double *query, unsigned short k_neighbors) {
        vector<HNSWNode*> knn; 
        knn.reserve(k_neighbors);
        HNSWNode *entry_point = ENTRY_NODE; 
        int curr_level = ENTRY_NODE->LEVEL;
        while (curr_level > 0){
            auto candidates = searchInLevel(query, entry_point, curr_level, 1);
            entry_point = candidates.top();
            curr_level--;
        };
        auto candidates = searchInLevel(query, entry_point, curr_level, N_CANDIDATES);
        while (candidates.size() > k_neighbors) {
            HNSWNode* new_node = candidates.top();
            candidates.pop();
        }
        while (candidates.size() > 0){
            knn.push_back(candidates.top()); 
            candidates.pop();
        }
        return knn;
    };

    void print(){
        cout << "[";
            for (int i=0; i < DIMENSION; i++) {
                if (i == (DIMENSION - 1)) cout << ENTRY_NODE->COORDS[i];
                else cout << ENTRY_NODE->COORDS[i] <<  ", " ;
            }
        cout << "] " << endl;
        int curr_level = ENTRY_NODE->LEVEL;
        queue<HNSWNode*> search_node;
        while (curr_level >= 0){
            search_node.push(ENTRY_NODE);
            this->QUERY_COUNTER += 1;
            cout << "[LEVEL " << curr_level << "]: " << endl;
            while (search_node.size() > 0){
                HNSWNode* curr_node = search_node.front(); search_node.pop();
                if (curr_node->CURR_QUERY == QUERY_COUNTER) continue;
                curr_node->CURR_QUERY = QUERY_COUNTER;
                cout << " ╚═[NODE: " << curr_node->ID << "] -> ";
                MAX_DISTANCE_QUERY temp_neighbors = curr_node->NEIGHBORS_AT[curr_level];
                while(temp_neighbors.size() > 0){
                    HNSWNode* neighbor = temp_neighbors.top(); temp_neighbors.pop();
                    search_node.push(neighbor);
                    cout << "[" << neighbor->ID << "] - ";
                }
                cout << " [] " << endl;
            }
            curr_level--;
        }
        cout << endl;
    };

    ~HNSW() {};
};

int main(){
    srand(time(nullptr));

    int dimension  = 2;
    int n_candidates = 100;
    int avg_conections = 16;
    int nodes_to_insert = 1000;
    
    HNSW hnsw(dimension, n_candidates, avg_conections);
    double* coords = new double[dimension];

    while (nodes_to_insert > 0) {
        for (int i=0; i < dimension; i++) coords[i] = (rand() % (1000 + 1));
        hnsw.insert(coords);
        nodes_to_insert--;
    }

    // No recomendable printear con muchos elementos
    // hnsw.print();

    cout << "QUERY: [";
    for (int i=0; i < dimension; i++) {
        coords[i] = (rand() % (1000 + 1));
        if (i == (dimension - 1)) cout << coords[i];
        else cout << coords[i] <<  ", " ;
    }
    cout << "]" << endl;

    vector<HNSWNode*> results = hnsw.searchKNN(coords, 5);
    for (HNSWNode *node : results){
        cout << "[NODE: " << node->ID << "] - [";
        for (int i=0; i < dimension; i++) {
            if (i == (dimension - 1)) cout << node->COORDS[i];
            else cout << node->COORDS[i] <<  ", " ;
        }
        cout << "]" << endl;
    }

    return 0;
}