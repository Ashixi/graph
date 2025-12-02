#include <iostream>
#include <vector>
#include <string>
#include <fstream>   
#include <cstdlib>   
#include <ctime>     

using namespace std;


struct Node {
    int id;
    string name;
    int x, y;
};

struct Edge {
    int from;
    int to;
};

int main() {

    srand(time(0));

    vector<Node> nodes;
    vector<Edge> edges;
    int n, m;

    cout << "Let's create a graph.\n";
    cout << "How many nodes will there be? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Node temp;
        temp.id = i;
        cout << "Enter a name for node #" << i + 1 << ": ";
        cin >> temp.name;

        temp.x = rand() % 700 + 50;
        temp.y = rand() % 500 + 50;

        nodes.push_back(temp);
    }

    cout << "Connections.\n";
    cout << "How many edges will there be? ";
    cin >> m;

    cout << "Enter pairs of node numbers (e.g., 1 2) that are connected:\n";

    for (int i = 0; i < m; i++) {
        int u, v;
        cout << "Edge #" << i + 1 << ": ";
        cin >> u >> v;


        if (u > 0 && u <= n && v > 0 && v <= n) {
            edges.push_back({ u - 1, v - 1 });
        }
        else {
            cout << "Error: Those node numbers don't exist. Skipping edge.\n";
        }
    }


    ofstream file("graph.html");

    if (!file.is_open()) {
        cout << "Error creating file! Something went wrong.\n";
        return 1;
    }


    file << "<!DOCTYPE html>\n<html>\n<head>\n";
    file << "<title>Graph Visualization</title>\n";
    file << "<style>\n";
    file << "body { font-family: sans-serif; background-color: #f0f0f0; text-align: center; }\n";
    file << "svg { border: 1px solid #ccc; background-color: white; box-shadow: 0 0 10px rgba(0,0,0,0.1); }\n";
    file << ".node { fill: #4CAF50; stroke: #333; stroke-width: 2px; }\n";
    file << ".text { font-size: 14px; fill: white; font-weight: bold; pointer-events: none; text-anchor: middle; dominant-baseline: middle; }\n";
    file << ".line { stroke: #555; stroke-width: 2px; }\n";
    file << "</style>\n</head>\n<body>\n";
    file << "<h1>Graph Visualization</h1>\n";


    file << "<svg width='800' height='600'>\n";


    for (const auto& edge : edges) {
        Node start = nodes[edge.from];
        Node end = nodes[edge.to];
        file << "<line x1='" << start.x << "' y1='" << start.y
            << "' x2='" << end.x << "' y2='" << end.y
            << "' class='line' />\n";
    }

    for (const auto& node : nodes) {
        file << "<circle cx='" << node.x << "' cy='" << node.y << "' r='20' class='node' />\n";
        file << "<text x='" << node.x << "' y='" << node.y << "' class='text'>" << node.name << "</text>\n";
    }

    file << "</svg>\n";
    file << "</body>\n</html>";

    file.close();

    cout << "\n------------------------------------------------\n";
    cout << "Done! File 'graph.html' created.\n";
    cout << "Open it in Chrome or any other browser.\n";

    system("pause");
    return 0;
}