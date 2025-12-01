//Author: Jack Fontenot
//Assignment Title: Program 8
//Assignment Description: Karger's
//Due Date: 12/01/2025
//Date Created: 11/28/2025
//Date Last Modified: 11/28/2025

#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
using namespace std;

static int y = 0;

struct point;
struct edge;
struct graph;

struct point {
    int n;
    bool w;
    vector<edge*> es;

    point(int n) : n(n), w(false){}

    point(int n, bool w) : n(n), w(w){}

    void push(edge* e) {
        es.push_back(e);
    }
};

struct edge {
    point* a;
    point* b;

    edge(point* a, point* b) {
        if (a->n > b->n) {
            this->a = b;
            this->b = a;
        }else {
            this->a = a;
            this->b = b;
        }
    }

    point* getO(point* p) {
        point* o = nullptr;

        if (p == a) {
            o = b;
        }else {
            o = a;
        }

        return o;
    }

    point* getSelf(point* p) {
        point* o = nullptr;

        if (p == a) {
            o = a;
        }else {
            o = b;
        }

        return o;
    }

    void set(point* p, point* w) {
        if (p == a) {
            this->a = w;
        }else {
            this->b = w;
        }
    }
};

struct graph {
    vector<point*> ps;
    vector<edge*> es;

    void push(point* p) {
        ps.push_back(p);
    }

    void push(edge* e) {
        es.push_back(e);
    }

    point* find(int n) {
        point* res = nullptr;

        for (size_t i = 0; i < ps.size(); i++) {
            if (ps.at(i)->n == n) {
                res = ps.at(i);
            }
        }

        return res;
    }

    void contract(edge* e) {
        size_t pos;
        point* a = e->a;
        point* b = e->b;
        edge* uv;

        for (size_t i = 0; i < es.size(); i++) {
            if (es.at(i) == e) {
                pos = i;
            }
        }

        es.erase(es.begin() + pos);

        for (size_t i = 0; i < a->es.size(); i++) {
            if (a->es.at(i) == e) {
                pos = i;
            }
        }

        a->es.erase(a->es.begin() + pos);


        for (size_t i = 0; i < b->es.size(); i++) {
            if (b->es.at(i) == e) {
                pos = i;
            }
        }

        b->es.erase(b->es.begin() + pos);

        removeEquals(e);

        point* w = new point(y, true);
        y++;

        for (size_t i = 0; i < a->es.size(); i++) {
            uv = a->es.at(i);

            uv->set(a, w);
        }

        for (size_t i = 0; i < b->es.size(); i++) {
            uv = b->es.at(i);

            uv->set(b, w);
        }
    }

    void removeEquals(edge* e) {
        edge* e2;
        point* a = e->a;
        point* b = e->b;
        size_t pos;

        for (size_t i = 0; i < es.size(); i++) {
            e2 = es.at(i);
            if ((e2->a == e->a && e2->b == e->b) || (e2->b == e->a && e2->a == e->b)) {
                pos = i;
                es.erase(es.begin() + pos);
            }
        }

        for (size_t i = 0; i < a->es.size(); i++) {
            e2 = a->es.at(i);
            if ((e2->a == a && e2->b == b) || (e2->b == a && e2->a == b)) {
                pos = i;
                a->es.erase(a->es.begin() + pos);
            }
        }

        for (size_t i = 0; i < b->es.size(); i++) {
            e2 = b->es.at(i);
            if ((e2->a == a && e2->b == b) || (e2->b == a && e2->a == b)) {
                pos = i;
                b->es.erase(b->es.begin() + pos);
            }
        }
    }
};

//adds numbers to num vector
void push(vector<int>&, int&, int&);

//checks if a number has already been entered
bool contains(vector<int>&, int&);

int contractG(graph);

int main() {
    int n, m;
    int v, u;
    int MCV = 0;
    double prob = 0;
    vector<int> nums;
    edge* e;
    point* p1;
    point* p2;
    graph g;

    cin >> n;
    cin >> m;

    cout << n << " " << m << endl;

    for (int i = 0; i < m; i++) {
        cin >> v >> u;
        cout << v << " " << u << endl;

        if (i == 0) {
            p1 = new point(v);
            p2 = new point(u);
            g.push(p1);
            g.push(p2);
        }else {
            if(!contains(nums, v)){
                p1 = new point(v);
                g.push(p1);
            }else {
                p1 = g.find(v);
            }

            if(!contains(nums, u)) {
                p2 = new point(u);
                g.push(p2);
            }else {
                p2 = g.find(u);
            }
        }

        push(nums, v, u);

        e = new edge(p1, p2);
        g.push(e);
        p1->push(e);
        p2->push(e);
    }

    for (size_t i = 0; i < g.ps.size(); i++) {
        cout << g.ps.at(i)->n << ": ";
        for (size_t j = 0; j < g.ps.at(i)->es.size(); j++) {
            cout << g.ps.at(i)->es.at(j)->getO(g.ps.at(i))->n << " ";
        }
        cout << endl;
    }

    cout << "Observed Cut Values and Frequencies:" << endl;


    cout << endl;
    cout << "Most Frequent Min-Cut Value: " << MCV << endl;

    cout << "Empirical Success Probability: ";
    cout << fixed << setprecision(3) << prob << endl;

    return 0;
}

//adds numbers to num vector
void push(vector<int>& v, int& a, int& b){
    if (!contains(v, a)) {
        v.push_back(a);
    }

    if (!contains(v, b)) {
        v.push_back(b);
    }
}

//checks if a number has already been entered
bool contains(vector<int>& v , int& a){
    bool flag = false;

    for (size_t i = 0; i < v.size(); i++) {
        if (v.at(i) == a) {
            flag = true;
        }
    }

    return flag;
}

int contractG(graph g) {

}