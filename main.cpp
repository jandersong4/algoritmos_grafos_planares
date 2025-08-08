#include <iostream>  
#include <vector>    
#include <algorithm> 
#include <cmath>     


using dbl = long double;

const dbl eps = 1e-9;

using namespace std;

struct Point {
    dbl x, y;

    Point(){}
    Point(dbl x_, dbl y_): x(x_), y(y_) {}

    Point operator * (dbl d) const {
        return Point(x * d, y * d);
    }

    Point operator + (const Point & p) const {
        return Point(x + p.x, y + p.y);
    }

    Point operator - (const Point & p) const {
        return Point(x - p.x, y - p.y);
    }

    dbl cross (const Point & p) const {
        return x * p.y - y * p.x;
    }

    dbl cross (const Point & p, const Point & q) const {
        return (p - *this).cross(q - *this);
    }

    dbl dot (const Point & p) const {
        return x * p.x + y * p.y;
    }

    dbl dot (const Point & p, const Point & q) const {
        return (p - *this).dot(q - *this);
    }

    bool operator < (const Point & p) const {
        if (fabs(x - p.x) < eps) {
            if (fabs(y - p.y) < eps) {
                return false;
            } else {
                return y < p.y;
            }
        } else {
            return x < p.x;
        }
    }

    bool operator == (const Point & p) const {
        return fabs(x - p.x) < eps && fabs(y - p.y) < eps;
    }

    bool operator >= (const Point & p) const {
        return !(*this < p);
    }
    
    int half () const {
        return int(y < 0 || (y == 0 && x < 0));
    }
};

int TipoCurva(Point a, Point b, Point c) {
double v = a.x*(b.y-c.y)+b.x*(c.y-a.y)+c.x*(a.y-b.y);
if (v < 0) return -1; // esquerda.
if (v > 0) return +1; // direita.
return 0; // em frente.
}

std::vector<std::vector<size_t>> find_faces(std::vector<Point> vertices, std::vector<std::vector<size_t>> adj) {
    size_t n = vertices.size(); //número de vertices do grafo.
    std::vector<std::vector<char>> used(n); //vetor utilizado para rastrear se um vertice ja foi utilizado.
    for (size_t i = 0; i < n; i++) { 
        used[i].resize(adj[i].size());
        used[i].assign(adj[i].size(), 0);
        auto compare = [&](size_t l, size_t r) { ///função é usada para classificar as adjacências do vértice i com base em critérios específicos.
            Point pl = vertices[l] - vertices[i]; //calcula a diferença vetorial entre o vértice i e o vértice l.
            Point pr = vertices[r] - vertices[i]; //calcula a diferença vetorial entre o vértice i e o vértice r.
            if (pl.half() != pr.half()) //Se os vetores pl e pr estão em metades diferentes do plano (representado pela função pl.half() != pr.half()), eles são classificados de acordo com suas metades.
                return pl.half() < pr.half();
            return TipoCurva(vertices[i],vertices[l],vertices[r]) > 0; //Caso contrário, eles são classificados com base no resultado da função pl.cross(pr), que verifica se o produto cruzado dos vetores é maior que zero.
        };
        std::sort(adj[i].begin(), adj[i].end(), compare); //as adjacências do vértice i são reorganizadas de acordo com os critérios estabelecidos na função compare.
    }
    std::vector<std::vector<size_t>> faces; // É criado um vetor de vetores chamado faces para armazenar as faces encontradas.
    for (size_t i = 0; i < n; i++) { //Inicia-se um loop externo para percorrer todos os vértices no grafo.
        for (size_t edge_id = 0; edge_id < adj[i].size(); edge_id++) { //Dentro do loop externo, inicia-se um loop interno para percorrer as adjacências do vértice atual i. A variável edge_id é usada para acessar cada adjacência.
            if (used[i][edge_id]) { //Verifica-se se a adjacência atual já foi usada (visitada) anteriormente. Se já foi usada, a iteração continua para a próxima adjacência.
                continue;
            }
            std::vector<size_t> face; //Dentro do loop interno, é criado um vetor chamado face para representar a face atual que está sendo encontrada.
            size_t v = i; //vertice atual i 
            size_t e = edge_id; //D da adjacência atual edge_id, aresta a ser explorada.
            while (!used[v][e]) { //Inicia-se um loop while que continua enquanto a aresta e do vértice v não foi visitada
                used[v][e] = true; //Marca a aresta e do vértice v como visitada, definindo o valor correspondente em used como true. Isso impede que a mesma aresta seja revisitada, evitando ciclos infinitos.
                face.push_back(v); //Adiciona o vértice v atual à lista de vértices que compõem a face, armazenada no vetor face.
                size_t u = adj[v][e]; //Obtém o próximo vértice u que é conectado à aresta e do vértice v. Isso é feito acessando a matriz de adjacência adj e encontrando o vértice vizinho associado à aresta e.
                size_t e1 = std::lower_bound(adj[u].begin(), adj[u].end(), v, [&](size_t l, size_t r) {
                    Point pl = vertices[l] - vertices[u];
                    Point pr = vertices[r] - vertices[u];
                    if (pl.half() != pr.half())
                        return pl.half() < pr.half();
                    return TipoCurva(vertices[u],vertices[l],vertices[r]) > 0;
                }) - adj[u].begin() + 1;
                if (e1 == adj[u].size()) {
                    e1 = 0;
                }
                v = u;
                e = e1;
            }
                faces.emplace_back(face);
            
        }
    }
    return faces;
}

int main() {

    std::vector<Point> vertices;

    int qtdVertices = 0;
    int qtdArestas = 0;

    cin >> qtdVertices >> qtdArestas;

    int qtdAdjacencia = 0;
    int idVerticeAdj = 0;

    std::vector<std::vector<size_t>> adjacencies(qtdVertices);

    Point aux;


    for (int i = 0; i < qtdVertices; i++) {
    dbl x,y;
    cin >> x >> y;
    aux.x = x;
    aux.y = y;
    vertices.push_back(aux);
    cin >> qtdAdjacencia;
    for(int j = 0; j < qtdAdjacencia; j++){
        cin >> idVerticeAdj;
        adjacencies[i].push_back(idVerticeAdj - 1);
    }
    }

    // Encontre as faces do grafo
    std::vector<std::vector<size_t>> faces = find_faces(vertices, adjacencies);
    cout << faces.size() << endl;

    for (size_t i = 0; i < faces.size(); i++) {
        std::cout << faces[i].size() +1 << " ";
        for (size_t j = 0; j < faces[i].size(); j++) {
            std::cout << faces[i][j] + 1 << " ";
        }
        cout << faces[i][0] + 1;
        std::cout << "\n";
    }

    return 0;
}



