#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <memory>
#include <algorithm>
#include <queue>

using namespace std;

/*****************************************
    CLASS DECLARATIONS
*****************************************/
class Edge; //forward declaration

class Vertex
{
    //vertex variables
    string vertexLabel;                 //name of the vertex
    vector<Vertex*> adjacentVertices;   //vector of all adjacent vertices
    vector<shared_ptr<Edge>> edges;     //vector of all incident edges

    friend class Graph;

    public:
        //prints the edges incident to the vertex
        void incidentEdges();   //declaration only. Relies on class Edge

        //returns true if a vertex is adjacent to another vertex, v
        bool isAdjacentTo(Vertex* v)
        {
            for(Vertex* vertex : adjacentVertices)
                if(vertex == v)
                    return true;

            return false;
        }

        //operator* overload
        string& operator*()
        {
            return vertexLabel;
        }

        string getLabel()
        {
            return vertexLabel;
        }

        //constructor
        Vertex(const string& label = "") : vertexLabel(label){}
};

class Edge
{
    string edgeLabel;
    Vertex* endpoint1;
    Vertex* endpoint2;

    friend class Graph;

    public:
        //prints the endpoints of the edge
        void endVertices()
        {
            cout << "End points of" << edgeLabel << ": " << endpoint1->getLabel() << ", " << endpoint2->getLabel() << "\n";
        }

        //returns the vertex label that is opposite to the vertex v
        string opposite(Vertex* v)
        {
            if(v == endpoint1)
                return endpoint2->getLabel();
            return endpoint1->getLabel();
        }

        //returns if the edge is adjacent to another edge, e
        bool isAdjacentTo(Edge* e)
        {
            if(e->endpoint1 == endpoint1 || e->endpoint1 == endpoint2 || e->endpoint2 == endpoint1 || e->endpoint2 == endpoint2)
                return true;
            return false;
        }

        //returns if the edge is incident on a vertex, v
        bool isIncidentOn(Vertex* v)
        {
            if(v == endpoint1 || v == endpoint2)
                return true;
            return false;
        }

        //operator* overload
        string& operator*()
        {
            return edgeLabel;
        }

        string& getLabel()
        {
            return edgeLabel;
        }

        Vertex* getEndpoint(int i)
        {
            if(i == 1)
                return endpoint1;
            if(i == 2)
                return endpoint2;
            return nullptr;
        }
    
        //constructor
        Edge(Vertex* end1, Vertex* end2, const string& label = "") : endpoint1(end1), endpoint2(end2), edgeLabel(label){}
};

/*INITIALIZATION OF incidentEdges()*/
void Vertex::incidentEdges()
{
    bool atLeastOneEdge = false;

    cout << "Incident Edges of " << vertexLabel << ":\n";
    for(shared_ptr<Edge> edge : edges)
    {
        cout << vertexLabel << " to ";
        if(edge->getEndpoint(1) == this)    //if current vertex is the first endpoint of the edge print the other endpoint's label
            cout << edge->getEndpoint(2)->getLabel();
        else
            cout << edge->getEndpoint(1)->getLabel();
        cout << " take " << edge->getLabel() << "\n";

        atLeastOneEdge = true;
    }

    if(!atLeastOneEdge)
        cout << "None\n";
}


class Graph
{
    //vector<Vertex*> listOfVertices;
    unordered_map<string, Vertex*> listOfVertices;
    int numVertices = 0, numEdges = 0;

    public:
        //returns number of verticies
        int vertices()
        {
            for(auto pair : listOfVertices)
                cout << pair.second->getLabel() << "\n";

            return numVertices;
        }

        //returns number of edges
        int edges()
        {
            return numEdges;
        }

        //inserts a vertex with a label, l
        void insertVertex(string l)
        {
           listOfVertices.insert({l, new Vertex(l)});
           numVertices++;
        }

        //inserts an edge between two vertexes, v1 and v2, with a label, l
        void insertEdge(string v1, string v2, string l)
        {
            Vertex* vertex1 = listOfVertices.find(v1)->second;
            Vertex* vertex2 = listOfVertices.find(v2)->second;

            if(vertex1 == nullptr || vertex2 == nullptr)
                return;

            shared_ptr<Edge> newEdge = make_shared<Edge>(vertex1, vertex2, l);
            vertex1->edges.push_back(newEdge);
            vertex2->edges.push_back(newEdge);

            vertex1->adjacentVertices.push_back(vertex2);
            vertex2->adjacentVertices.push_back(vertex1);

            numEdges++;
        }

        //erases a vertex, v, and adjacent edges
        void eraseVertex(Vertex* v)
        {
            //erase edges
            vector<shared_ptr<Edge>> edgesToErase = v->edges;
            for(shared_ptr<Edge> e : edgesToErase)
            {
                eraseEdge(e);
            }

            //erase vertex
            string label = v->vertexLabel;
            delete listOfVertices[label];
            listOfVertices.erase(label);

            numVertices--;
        }

        //erases an edge, e
        void eraseEdge(shared_ptr<Edge> e)
        {
            //erase edge from endpoint1
            auto& end1 = e->endpoint1->edges;
            end1.erase(remove(end1.begin(), end1.end(), e), end1.end());

            //erase edge from endpoint2
            auto& end2 = e->endpoint2->edges;
            end2.erase(remove(end2.begin(), end2.end(), e), end2.end());

            numEdges--;
        }

        //deletion function
        void deleteGraph()
        {
            vector<Vertex*> verticesToErase;
            for(auto& pair : listOfVertices) verticesToErase.push_back(pair.second);
            for(Vertex* v : verticesToErase) eraseVertex(v);
        }

        vector<Vertex*> findPath(Vertex* start, Vertex* end)
        {
            if(!start || !end)
                return {};

            queue<Vertex*> q;
            unordered_map<Vertex*, Vertex*> parent;

            q.push(start);
            parent[start] = nullptr;

            while(!q.empty())
            {
                Vertex* current = q.front();
                q.pop();

                //cout << "Visiting: " << current->getLabel() << endl;

                if(current == end)
                    break;

                for(auto& e : current->edges)
                {
                    Vertex* neighbor;
                    if (e->endpoint1 == current)
                        neighbor = e->endpoint2;
                    else
                        neighbor = e->endpoint1;

                    if(parent.find(neighbor) == parent.end())
                    {
                        parent[neighbor] = current;
                        q.push(neighbor);
                    }
                    //cout << "  Neighbor: " << neighbor->getLabel() << endl;
                }
            }

            vector<Vertex*> path;
            if(parent.find(end) == parent.end())
                return path;    //no path found
            
            for(Vertex* v = end; v != nullptr; v = parent[v])
                path.push_back(v);

            reverse(path.begin(), path.end());
            return path;
        }

        Vertex* getVertex(string label)
        {
            auto it = listOfVertices.find(label);
            if(it == listOfVertices.end())
                return nullptr;
            return it->second;
        }
};

/*****************************************
    MAIN FUNCTION
*****************************************/
int main()
{
    //file input and prompt
    string inFile;
    cout << "Enter file name: ";
    cin >> inFile;

    ifstream file(inFile);

    //error if file cannot be opened
    if(!file.is_open())
    {
        cout << "Error: File could not be opened";
        return EXIT_FAILURE;
    }

    //create instance of the Graph class
    Graph graph;

    //read lines of input file
    string inLine;

    //first line, insert vertices
    getline(file, inLine);
    stringstream ss(inLine);
    string temp;
    while(getline(ss, temp, '\t'))
        graph.insertVertex(temp);

    //read the rest of the lines, insert edges
    while(getline(file, inLine))
    {
        ss.clear();
        ss.str(inLine);
        vector<string> tokens;
        while(getline(ss, temp, '\t'))
            tokens.push_back(temp);

        graph.insertEdge(tokens[0], tokens[1], tokens[2]);
        //graph.insertEdge()
    }

    /*****************************************
        USER INPUT
    *****************************************/
    string command;
    do
    {
        cout << "What would you like to do?\n 1. Find edges incident on a vertex\n 2. Find a path in the graph\n 3. Insert an edge\n 4. Erase a vertex\n 5. Exit\n Enter command: ";
        cin >> command;
        cin.ignore();

        try
        {
            int cmd = stoi(command);
            
            switch(cmd)
            {
                case 1: //Find edges incident on a vertex
                {
                    string vertexName;
                    cout << "Enter a vertex name: ";
                    getline(cin, vertexName);

                    Vertex* v = graph.getVertex(vertexName);
                    if(v)
                        v->incidentEdges();
                    else
                        cout << "Vertex not found\n";

                    break;
                }
                case 2: //Find a path in the graph
                {
                    //prompt vertex names
                    string vertexName1, vertexName2;
                    cout << "Enter the name of the first vertex: ";
                    getline(cin, vertexName1);
                    Vertex* v1 = graph.getVertex(vertexName1);
                    if(!v1)
                    {
                        cout << "ERROR: vertex does not exist\n";
                        break;
                    }
                    cout << "Enter the name of the second vertex: ";
                    getline(cin, vertexName2);
                    Vertex* v2 = graph.getVertex(vertexName2);
                    if(!v2)
                    {
                        cout << "ERROR: vertex does not exist\n";
                        break;
                    }

                    vector<Vertex*> path = graph.findPath(v1, v2);
                    if(path.empty())
                    {
                        cout << "No path found\n";
                        break;
                    }

                    cout << path[0]->getLabel();
                    for(size_t i = 1; i < path.size(); i++)
                        cout << " to " << path[i]->getLabel();
                    cout << "\n";
                    break;
                }
                case 3: //Insert an edge
                {
                    //prompt vertex names
                    string vertexName1, vertexName2;
                    cout << "Enter the name of the first vertex: ";
                    getline(cin, vertexName1);
                    Vertex* v1 = graph.getVertex(vertexName1);
                    if(!v1)
                    {
                        cout << "ERROR: vertex does not exist\n";
                        break;
                    }
                    cout << "Enter the name of the second vertex: ";
                    getline(cin, vertexName2);
                    Vertex* v2 = graph.getVertex(vertexName2);
                    if(!v2)
                    {
                        cout << "ERROR: vertex does not exist\n";
                        break;
                    }

                    //check for parallel edge
                    if(v1->isAdjacentTo(v2))
                    {
                        cout << "ERROR: parallel edges\n";
                        break;
                    }

                    //prompt new edge name
                    string edgeName;
                    cout << "Enter the name for the new edge: ";
                    getline(cin, edgeName);

                    //insert edge
                    graph.insertEdge(vertexName1, vertexName2, edgeName);
                    cout << "Edge inserted\n";
                    break;
                }
                case 4: //Erase a vertex
                {
                    //prompt vertex name
                    string vertexName;
                    cout << "Enter vertex to remove: ";
                    getline(cin, vertexName);
                    Vertex* v = graph.getVertex(vertexName);
                    if(!v)
                    {
                        cout << "ERROR: vertex does not exist\n";
                        break;
                    }

                    //erase vertex
                    graph.eraseVertex(v);
                    cout << "Vertex removed\n";
                    break;
                }
                case 5: //Exit
                    break;
                case 6: //TESTING
                    graph.vertices();
                    break;
                default:
                    cout << "ERROR: invalid command\n";
                    break;
            }
        }
        catch(const invalid_argument&)
        {
            cout << "ERROR: invalid command\n";
        }
        
    } while(command != "5");

    graph.deleteGraph();
    return EXIT_SUCCESS;
}