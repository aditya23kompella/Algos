#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <cstring>

#define MAX_N 20001

using namespace std;

int n, m, numComponents;

struct Node {
  vector<int> adj;
  vector<int> rev;
};

Node nodes[MAX_N];
bool visited[MAX_N];
stack<int> st;

void FirstDFS(int curr) {
  visited[curr] = true;

  for (int i=0; i<nodes[curr].adj.size(); i++) {
    if (!visited[nodes[curr].adj[i]]) {
      FirstDFS(nodes[curr].adj[i]);
    }
  }

  st.push(curr);
}

void SecondDFS(int curr) {
  cout << curr << " ";
  visited[curr] = true;

  for (int i=0; i<nodes[curr].rev.size(); i++) {
    if (!visited[nodes[curr].rev[i]]) {
      SecondDFS(nodes[curr].rev[i]);
    }
  }
}

void Kosaraju() {
  for (int i=0; i<n; i++) {
    if (!visited[i]) {
      FirstDFS(i);
    }
  }

  for (int i=0; i<n; i++) {
    visited[i] = false;
  }

  while (!st.empty()) {
    int node = st.top();
    st.pop();
    if (!visited[node]) {
      cout << "Component " << numComponents << ": ";
      SecondDFS(node);
      numComponents++;
      cout << endl;
    }
  }
}

int main () {
  cin >> n >> m;
  int a, b;

  while (m--) {
    cin >> a >> b;
    nodes[a].adj.push_back(b);
    nodes[b].rev.push_back(a);
  }

  Kosaraju();
  cout << "The number of strongly connected components in this graph is " << numComponents << endl;
  return EXIT_SUCCESS;
}