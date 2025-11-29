//Author: Jack Fontenot
//Assignment Title: Program 8
//Assignment Description: Karger's
//Due Date: 12/01/2025
//Date Created: 11/28/2025
//Date Last Modified: 11/28/2025

#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

struct point;
struct edge;
struct graph;

struct point {
    int n;
    vector<edge*> es;

    point(int n) : n(n){}
};

struct edge {
    point* a;
    point* b;

    edge(point* a, point* b) : a(a), b(b){}
};

struct graph {
    vector<point*> ps;
};

//adds numbers to num vector
void push(vector<int>&, int&, int&);

//checks if a number has already been entered
bool contains(vector<int>&, int&);

int main() {
    int n, m;
    int v, u;
    int MCV = 0;
    double prob;
    vector<int> nums;
    edge* e;

    cin >> n;
    cin >> m;

    cout << n << " " << m << endl;

    for (int i = 0; i < m; i++) {
        cin >> v >> u;
        cout << v << " " << u << endl;
        push(nums, v, u);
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

    for (int i = 0; i < v.size(); i++) {
        if (v.at(i) == a) {
            flag = true;
        }
    }

    return flag;
}