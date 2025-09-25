#include <bits/stdc++.h>

using namespace std;

// Problem: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=5&page=show_problem&problem=319

/*
    Class representing a graph of warehouses connected by shipping legs.
    Uses adjacency list representation.
*/
class Graph {
private:
    int numWarehouses;                  // Number of warehouses
    vector< vector<int> > adjacencyList;// Adjacency list for connections
    map<string, int> warehouseIndex;    // Map from warehouse code to index
    vector<string> warehouseCodes;      // Map from index to warehouse code

public:
    Graph(int n)
        : numWarehouses(n),
          adjacencyList(n),
          warehouseCodes(n)
        {}

    // Add a warehouse with a specific code and index
    void addWarehouse(const string& code, int index) {
        warehouseIndex[code] = index;
        warehouseCodes[index] = code;
    }

    // Add a bidirectional shipping leg between two warehouses
    void addLeg(const string& from, const string& to) {
        int u = warehouseIndex[from];
        int v = warehouseIndex[to];

        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u);
    }

    // BFS to find the shortest path in terms of legs
    int shortestPath(const string& source, const string& destination) {
        if (warehouseIndex.find(source) == warehouseIndex.end() ||
            warehouseIndex.find(destination) == warehouseIndex.end())
            return -1;

        int srcIdx = warehouseIndex[source];
        int destIdx = warehouseIndex[destination];
        vector<int> distance(numWarehouses, -1);
        queue<int> q;

        distance[srcIdx] = 0;
        q.push(srcIdx);

        while (!q.empty()) {
            int current = q.front(); q.pop();
            if (current == destIdx) return distance[current];

            for (int neighbor : adjacencyList[current]) {
                if (distance[neighbor] == -1) {
                    distance[neighbor] = distance[current] + 1;
                    q.push(neighbor);
                }
            }
        }

        return -1;
    }
};

/*
    Class to handle the entire shipping system solution.
*/
class ShippingSystem {
private:
    int numDatasets;  // Number of datasets

public:
    ShippingSystem(int t) : numDatasets(t) {}

    // Solve the all of the datasets
    void solve() {
        cout << "SHIPPING ROUTES OUTPUT\n\n";
        for (int dataset = 1; dataset <= numDatasets; dataset++) {
            processDataset(dataset);
        }
        cout << "\nEND OF OUTPUT";
    }

private:
    // Solve individual dataset task
    void processDataset(int datasetNumber) {
        int numWarehouses, numLegs, numShipments;
        cin >> numWarehouses >> numLegs >> numShipments;

        Graph graph(numWarehouses);
        readWarehouses(graph, numWarehouses);
        readLegs(graph, numLegs);

        cout << "\nDATA SET " << datasetNumber << "\n\n";
        processShipments(graph, numShipments);
    }

    // Read warehouses input data
    void readWarehouses(Graph& graph, int numWarehouses) {
        for (int i = 0; i < numWarehouses; i++) {
            string code;
            cin >> code;
            graph.addWarehouse(code, i);
        }
    }

    // Read legs input data
    void readLegs(Graph& graph, int numLegs) {
        for (int i = 0; i < numLegs; i++) {
            string from, to;
            cin >> from >> to;
            graph.addLeg(from, to);
        }
    }

    // Solve shipment task
    void processShipments(Graph& graph, int numShipments) {
        for (int i = 0; i < numShipments; i++) {
            int shipmentSize;
            string source, destination;
            cin >> shipmentSize >> source >> destination;

            int legsRequired = graph.shortestPath(source, destination);
            if (legsRequired == -1) {
                cout << "NO SHIPMENT POSSIBLE\n";
            } else {
                cout << "$" << (shipmentSize * legsRequired * 100) << "\n";
            }
        }
    }
};

int main() {
    ofstream outFile("output.txt");
    streambuf* coutBackup = cout.rdbuf();
    cout.rdbuf(outFile.rdbuf());

    int numDatasets;
    cin >> numDatasets;

    ShippingSystem system(numDatasets);
    system.solve();

    cout.rdbuf(coutBackup);
    return 0;
}
