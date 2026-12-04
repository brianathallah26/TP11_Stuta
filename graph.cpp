#include "graph.h"

void createGraph(Graph &G) {
    G.first = nullptr;
}

adrNode allocateNode(infoGraph x) {
    adrNode P = new ElmNode;
    P->info = x;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge allocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

void insertNode(Graph &G, infoGraph x) {
    adrNode P = allocateNode(x);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode findNode(Graph G, infoGraph x) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == x) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

adrEdge findEdge(adrNode N, adrNode NFind) {
    if (N == nullptr) {
        return nullptr;
    }
    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node == NFind) {
            return E;
        }
        E = E->Next;
    }
    return nullptr;
}

static void insertEdgeLast(adrNode N, adrNode target) {
    adrEdge E = allocateEdge(target);
    if (N->firstEdge == nullptr) {
        N->firstEdge = E;
    } else {
        adrEdge Q = N->firstEdge;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void connectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    if (findEdge(N1, N2) == nullptr) {
        insertEdgeLast(N1, N2);
    }
    if (findEdge(N2, N1) == nullptr) {
        insertEdgeLast(N2, N1);
    }
}

void resetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

void printBFS(Graph G, adrNode N) {
    resetVisited(G);
    if (N == nullptr) {
        std::cout << '\n';
        return;
    }

    int jumlah = 0;
    for (adrNode P = G.first; P != nullptr; P = P->Next) {
        jumlah++;
    }

    adrNode *antrian = new adrNode[jumlah];
    int depan = 0, belakang = 0;
    bool pertama = true;

    N->visited = 1;
    antrian[belakang++] = N;

    while (depan < belakang) {
        adrNode cur = antrian[depan++];

        if (!pertama) {
            std::cout << ' ';
        }
        std::cout << cur->info;
        pertama = false;

        for (adrEdge E = cur->firstEdge; E != nullptr; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                antrian[belakang++] = E->Node;
            }
        }
    }
    std::cout << '\n';

    delete[] antrian;
}

static void dfs(adrNode N, bool &pertama) {
    N->visited = 1;

    if (!pertama) {
        std::cout << ' ';
    }
    std::cout << N->info;
    pertama = false;

    for (adrEdge E = N->firstEdge; E != nullptr; E = E->Next) {
        if (E->Node->visited == 0) {
            dfs(E->Node, pertama);
        }
    }
}

void printDFS(Graph G, adrNode N) {
    resetVisited(G);
    if (N != nullptr) {
        bool pertama = true;
        dfs(N, pertama);
    }
    std::cout << '\n';
}
