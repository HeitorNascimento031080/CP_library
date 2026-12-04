#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

// ============================================================================
// 1. BASE: PONTO, VETOR E ORIENTAÇÃO
// ============================================================================

struct Point {
    ll x, y;

    Point operator+(const Point& p) const { return {x + p.x, y + p.y}; }
    Point operator-(const Point& p) const { return {x - p.x, y - p.y}; }
    Point operator*(ll k) const { return {x * k, y * k}; }

    // Produto escalar (Dot): > 0 agudo (<90°), == 0 reto (90°), < 0 obtuso (>90°)
    ll dot(const Point& p) const { return x * p.x + y * p.y; }

    // Produto vetorial (Cross): > 0 p à esquerda, == 0 colinear, < 0 p à direita
    ll cross(const Point& p) const { return x * p.y - y * p.x; }

    // Norma ao quadrado: use para comparar distâncias sem erro de sqrt()
    ll norm2() const { return x * x + y * y; }

    // Metade do plano para ordenação polar: [0°, 180°) -> 0 | [180°, 360°) -> 1
    int half() const { return (y < 0 || (y == 0 && x < 0)); }

    // Ordenação padrão por (x, y) (C++20/23)
    bool operator<(const Point& p) const { return tie(x, y) < tie(p.x, p.y); }
    bool operator==(const Point& p) const { return x == p.x && y == p.y; }
};

int sgn(ll x) { return (x > 0) - (x < 0); }

// Utilidade: indica de que lado C está ao olhar de A para B.
// Contrato: > 0 esquerda (CCW), == 0 colinear, < 0 direita (CW). O(1).
// Atenção: se |coord| <= 1e9, o resultado cabe em ll (até ~4e18).
ll orient(Point a, Point b, Point c) {
    return (b - a).cross(c - a);
}

// ============================================================================
// 2. SEGMENTOS E RETAS
// ============================================================================

// Utilidade: verifica se o ponto P pertence ao segmento fechado AB.
// Contrato: retorna true inclusive se P == A ou P == B (funciona se A == B). O(1).
bool onSegment(Point p, Point a, Point b) {
    return orient(a, b, p) == 0 && (a - p).dot(b - p) <= 0;
}

// Utilidade: verifica se os segmentos fechados AB e CD se intersectam.
// Contrato: retorna true para cruzamento próprio, toque em ponta ou sobreposição. O(1).
bool segInter(Point a, Point b, Point c, Point d) {
    int o1 = sgn(orient(a, b, c)), o2 = sgn(orient(a, b, d));
    int o3 = sgn(orient(c, d, a)), o4 = sgn(orient(c, d, b));
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;
    return onSegment(c, a, b) || onSegment(d, a, b) ||
           onSegment(a, c, d) || onSegment(b, c, d);
}

// Utilidade: calcula o ponto exato de interseção entre as retas infinitas AB e CD.
// Contrato: EXIGE que as retas não sejam paralelas -> (b - a).cross(d - c) != 0. O(1).
pair<ld, ld> lineInter(Point a, Point b, Point c, Point d) {
    ll num = (c - a).cross(d - c);
    ll den = (b - a).cross(d - c);
    ld t = (ld)num / den;
    return {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
}

// Utilidade: menor distância do ponto P à reta infinita AB.
// Contrato: retorna em long double. Se A == B, retorna distância P até A. O(1).
ld distPointLine(Point p, Point a, Point b) {
    if (a == b) return sqrt((ld)(p - a).norm2());
    return abs((b - a).cross(p - a)) / sqrt((ld)(b - a).norm2());
}

// Utilidade: menor distância do ponto P ao segmento fechado AB.
// Contrato: trata projeções fora do segmento automaticamente. O(1).
ld distPointSeg(Point p, Point a, Point b) {
    if (a == b) return sqrt((ld)(p - a).norm2());
    if ((p - a).dot(b - a) < 0) return sqrt((ld)(p - a).norm2());
    if ((p - b).dot(a - b) < 0) return sqrt((ld)(p - b).norm2());
    return distPointLine(p, a, b);
}

// Utilidade: menor distância entre os segmentos fechados AB e CD.
// Contrato: retorna 0.0 se eles se intersectam. O(1).
ld distSegSeg(Point a, Point b, Point c, Point d) {
    if (segInter(a, b, c, d)) return 0.0L;
    return min({
        distPointSeg(a, c, d), distPointSeg(b, c, d),
        distPointSeg(c, a, b), distPointSeg(d, a, b)
    });
}

// ============================================================================
// 3. SWEEP RADIAL (ORDENAÇÃO POLAR SEM atan2)
// ============================================================================

// Utilidade: comparador para ordenar vetores/pontos em sentido anti-horário
//            ao redor da origem (0, 0), começando do eixo +X [0°, 360°).
// Contrato: passe em sort(v.begin(), v.end(), cmp_ang). Empates de ângulo
//           são desempatados por menor distância à origem. Evite incluir (0,0).
//           Para girar em torno de um pivô O, subtraia O antes de comparar.
bool cmp_ang(Point p, Point q) {
    if (p.half() != q.half()) return p.half() < q.half();
    ll cr = p.cross(q);
    if (cr != 0) return cr > 0;
    return p.norm2() < q.norm2();
}

// ============================================================================
// 4. POLÍGONOS (SHOELACE, PREFIX SUM, PICK E PONTO EM POLÍGONO)
// ============================================================================

// Utilidade: calcula o DOBRO da área com sinal de um polígono simples (Shoelace).
// Contrato: vértices devem estar em ordem (CW ou CCW).
//           Retorno > 0 se CCW, < 0 se CW. Use abs() para área sem sinal. O(N).
// Atenção: se N * coord^2 puder passar de 9e18, acumule em __int128.
ll signedArea2(const vector<Point>& poly) {
    ll ans = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++)
        ans += poly[i].cross(poly[(i + 1) % n]);
    return ans;
}

ll area2(const vector<Point>& poly) { return abs(signedArea2(poly)); }

// Utilidade: responde o DOBRO da área do sub-polígono formado pelo corte (l, r) em O(1).
// Contrato: passe o polígono em ordem (CW ou CCW). Suporta l > r (dá a volta no polígono).
//           Build O(N), query O(1).
struct ShoelacePS {
    int n;
    vector<Point> poly;
    vector<ll> ps;

    ShoelacePS(const vector<Point>& p) : n(p.size()), poly(p), ps(n + 1, 0) {
        for (int i = 0; i < n; i++)
            ps[i + 1] = ps[i] + poly[i].cross(poly[(i + 1) % n]);
    }

    ll query(int l, int r) const {
        ll val = (l <= r) ? (ps[r] - ps[l]) : (ps[n] - ps[l] + ps[r]);
        return abs(val + poly[r].cross(poly[l]));
    }
};

// Utilidade: Teorema de Pick — conta pontos inteiros dentro e na borda do polígono.
// Contrato: polígono simples com vértices inteiros em ordem (CW ou CCW).
//           Retorna {pontos_estritamente_dentro, pontos_na_borda}. O(N log(coord)).
pair<ll, ll> pickTheorem(const vector<Point>& poly) {
    ll a2 = area2(poly);
    ll boundary = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        Point d = poly[(i + 1) % n] - poly[i];
        boundary += std::gcd(abs(d.x), abs(d.y));
    }
    ll inside = (a2 - boundary + 2) / 2;
    return {inside, boundary};
}

// Utilidade: testa se o ponto A está dentro (ou na borda) de um polígono CONVEXO.
// Contrato: EXIGE polígono estritamente convexo em ordem ANTI-HORÁRIA (CCW),
//           com n >= 3 e sem 3 vértices colineares (se tiver dúvida, rode convexHull).
//           Retorna true se dentro ou na borda. O(log N).
bool inConvex(const vector<Point>& p, Point a) {
    int n = p.size();
    if (orient(p[0], p[1], a) < 0 || orient(p[0], p[n - 1], a) > 0)
        return false;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        if (orient(p[0], p[mid], a) >= 0) l = mid;
        else r = mid;
    }
    return orient(p[l], p[l + 1], a) >= 0;
}

// Utilidade: testa se o ponto P está em QUALQUER polígono simples (convexo ou côncavo).
// Contrato: vértices em ordem (CW ou CCW).
//           Retorna: 0 = fora | 1 = estritamente dentro | 2 = na borda. O(N).
int inPolygon(const vector<Point>& poly, Point p) {
    int n = poly.size();
    bool inside = false;
    for (int i = 0; i < n; i++) {
        Point a = poly[i], b = poly[(i + 1) % n];
        if (onSegment(p, a, b)) return 2;
        if (a.y > b.y) swap(a, b);
        if (a.y <= p.y && p.y < b.y && orient(a, b, p) > 0)
            inside = !inside;
    }
    return inside ? 1 : 0;
}

// ============================================================================
// 5. CONVEX HULL (MONOTONE CHAIN / ANDREW'S ALGORITHM)
// ============================================================================

// Utilidade: constrói o fecho convexo de um conjunto de pontos.
// Contrato: remove duplicatas automaticamente. Retorna vértices em ordem ANTI-HORÁRIA (CCW).
//           include_collinear = false -> descarta pontos intermediários nas arestas (padrão).
//           include_collinear = true  -> mantém pontos colineares na borda.
//           Complexidade: O(N log N).
vector<Point> convexHull(vector<Point> pts, bool include_collinear = false) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = pts.size();
    if (n <= 1) return pts;

    auto bad = [&](Point a, Point b, Point c) {
        ll o = orient(a, b, c);
        return include_collinear ? (o < 0) : (o <= 0);
    };

    vector<Point> lower, upper;
    for (const auto& p : pts) {
        while (lower.size() >= 2 && bad(lower[lower.size() - 2], lower.back(), p))
            lower.pop_back();
        lower.push_back(p);
    }
    if (include_collinear && (int)lower.size() == n) return lower;

    for (int i = n - 1; i >= 0; i--) {
        const auto& p = pts[i];
        while (upper.size() >= 2 && bad(upper[upper.size() - 2], upper.back(), p))
            upper.pop_back();
        upper.push_back(p);
    }

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

// ============================================================================
// 6. BUSCA TERNÁRIA (OTIMIZAÇÃO EM FUNÇÕES UNIMODAIS CONTÍNUAS)
// ============================================================================

// Utilidade: encontra o ponto x em [l, r] que MINIMIZA uma função unimodal f(x).
// Contrato: f deve ser unimodal (só cai e depois só sobe) em [l, r].
//           Para MAXIMIZAR, passe [&](ld x){ return -f(x); } ou inverta '<' para '>'.
//           Retorna o argumento x ótimo (chame f(x) para obter o valor). O(iters * custo(f)).
template <typename F>
ld ternarySearchMin(ld l, ld r, F f, int iters = 100) {
    for (int i = 0; i < iters; i++) {
        ld m1 = l + (r - l) / 3.0L;
        ld m2 = r - (r - l) / 3.0L;
        if (f(m1) < f(m2)) r = m2;
        else l = m1;
    }
    return (l + r) / 2.0L;
}