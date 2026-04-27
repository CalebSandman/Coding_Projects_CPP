#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

//tree node
struct Node
{
    string content, edgeLabel;
    int positionPreorder;
    vector<Node*> children;

    Node(const string& c, const int& position, const string& label = "") : content(c), positionPreorder(position), edgeLabel(label) {}
};
struct TempNode {
    int level;
    int preorder;
    string edgeLabel;
    string content;
};

/*****************************************
    DELETION FINCTION
*****************************************/
void deleteTree(Node* node)
{
    if(node == nullptr)
        return;
    for(Node* child : node->children)
        deleteTree(child);
    delete node;
}



/*****************************************
    OUTPUT FILE FUNCTIONS
*****************************************/

//print a map of the tree
void treeVisualization(Node* node, ofstream& out, int level = 0)
{
    //print dashes
    for(int i = 0; i < level * 2; i++)
        out << "-";

    //node print
    if(level == 0)  //root node
        out << node->content << "\n";
    else    //branch nodes
        out << "[" << node->edgeLabel << "] " << node->content << "\n";

    //recursive calls for children
    for(Node* child : node->children)
        treeVisualization(child, out, level + 1);
}

/*TREE PROPERTIES and HELPERS*/
//count the number of external and internal nodes
void countNodeTypes(Node* node, int& internal, int& external)
{
    if(node == nullptr)
        return;
    if(node->children.empty())  //leaf node
        external++;
    else    //branch node
    {
        internal++;
        for(Node* child : node->children)
            countNodeTypes(child, internal, external);
    }
}

//get the height of the tree
int getHeight(Node* node)
{
    if(node == nullptr)
        return -1;

    int height = -1;

    for(Node* child : node->children)
        height = max(height, getHeight(child));

    return height + 1;
}

void collectPreorder(Node* node, vector<string>& internal, vector<string>& external)
{
    if(node == nullptr)
        return;

    // Preorder visit
    if(node->children.empty())
        external.push_back(node->content);
    else
        internal.push_back(node->content);

    for(Node* child : node->children)
    {
        collectPreorder(child, internal, external);
    }
}



//print properties of the tree
void treeProperties(Node* root, ofstream& out)
{
    out << "1. Root node: " << root->content << "\n";  //1. root node

    int numNodesInternal = 0, numNodesExternal = 0;
    countNodeTypes(root, numNodesInternal, numNodesExternal);
    out << "2. Internal nodes: " << numNodesInternal << "\n";   //2. internal nodes
    out << "3. External nodes: " << numNodesExternal << "\n";   //3. external nodes
    out << "4. Tree height: " << getHeight(root) << "\n";   //4. tree height

    vector<string> internalNodes;
    vector<string> externalNodes;

    collectPreorder(root, internalNodes, externalNodes);
    out << "\n5. Internal Nodes (Preorder):\n";
    for(const string& str : internalNodes)
        out << str << "\n";

    out << "\n6. External Nodes (Preorder):\n";
    for(const string& str : externalNodes)
        out << str << "\n";
}

/*TREE ANALYSIS and HELPERS*/
bool isBinaryTree(Node* node)
{
    if(node == nullptr)
        return true;

    if(node->children.size() > 2)
        return false;

    for(Node* child : node->children)
        if(!isBinaryTree(child))
            return false;

    return true;
}

bool isProperTree(Node* node)
{
    if(node == nullptr)
        return true;

    if(node->children.size() != 0 && node->children.size() != 2)
        return false;
    
    for(Node* child : node->children)
        if(!isProperTree(child))
            return false;

    return true;
}

bool leavesSameDepth(Node* node, int& compDepth, int depth = 0)
{
    if(node == nullptr)
        return true;

    if(node->children.size() == 0)
    {
        if(compDepth == -1)
        {
            compDepth = depth;
        }
        else
        {
            if(compDepth != depth)
                return false;
        }
    }

    for(Node* child : node->children)
    {
        if(!leavesSameDepth(child, compDepth, depth + 1))
            return false;
    }

    return true;
}

bool isPerfectTree(Node* node)
{
    if(node == nullptr)
        return true;

    int refDepth = -1;
    if(!isProperTree(node) || !leavesSameDepth(node, refDepth))
        return false;

    return true;
}

int checkBalanced(Node* node, bool& isBalanced)
{
    if(node == nullptr)
        return -1;

    int leftHeight = -1;
    int rightHeight = -1;

    //left child
    if(node->children.size() >= 1)
        leftHeight = checkBalanced(node->children[0], isBalanced);

    //right child
    if(node->children.size() == 2)
        rightHeight = checkBalanced(node->children[1], isBalanced);

    //check for balance
    if(abs(leftHeight - rightHeight) > 1)
        isBalanced = false;

    return max(leftHeight, rightHeight) + 1;
}

bool isBalancedTree(Node* node)
{
    bool isBalanced = true;
    checkBalanced(node, isBalanced);
    return isBalanced;
}

void treeAnalysis(Node* root, ofstream& out)
{
    if(isBinaryTree(root))
    {
        out << "Binary tree: YES\n";    //binary

        if(isProperTree(root))          //proper
            out << "Proper tree: YES\n";
        else
            out << "Proper tree: NO\n";

        if(isPerfectTree(root))         //perfect
            out << "Perfect tree: YES\n";
        else
            out << "Perfect tree: NO\n";

        if(isBalancedTree(root))        //balanced
            out << "Balanced tree: YES\n";
        else
            out << "Balanced tree: NO\n";
    }
    else
        out << "Binary tree: NO\n";
}



/*****************************************
    USER INPUT FUNCTIONS
*****************************************/

Node* findByPreorder(Node* node, int targetPosition)
{
    if(node == nullptr)
        return nullptr;

    if(node->positionPreorder == targetPosition)
        return node;

    for(Node* child : node->children)
    {
        Node* result = findByPreorder(child, targetPosition);
        if(result != nullptr)
            return result;
    }

    return nullptr;
}

Node* findParentPreorder(Node* current, Node* target)
{
    if(current == nullptr)
        return nullptr;

    for(Node* child : current->children)
        if(child == target)
            return current;

    for(Node* child : current->children)
    {
        Node* result = findParentPreorder(child, target);
        if(result != nullptr)
            return result;
    }

    return nullptr;
}

void printNodeInfo(Node* root, int position)
{
    Node* target = findByPreorder(root, position);
    if(target == nullptr)
    {
        cout << "No node found\n";
        return;
    }

    //printing root
    cout << "Content: " << target->content << "\n\n";

    Node* parent = findParentPreorder(root, target);

    //printing parent
    cout << "Parent: ";
    if(parent == nullptr)
        cout << "None (root node)";
    else
        cout << parent->content;
    cout << "\n\n";

    //printing children
    cout << "Children: ";
    if(target->children.empty())
        cout << "None (leaf node)";
    else
        for(Node* child : target->children)
            cout << child->content << "\n\t";
    cout << "\n";

    //printing siblings
    cout << "Siblings: ";
    if(parent == nullptr)
        {
            cout << "None\n";
            return;
        }

    bool found = false;
    for(Node* sibling : parent->children)
        if(sibling != target)
        {
            cout << sibling->content << "\n\t";
            found = true;
        }
    
    if(!found)
        cout << "None";
    cout << "\n";
}



/*****************************************
    MAIN FUNCTION
*****************************************/
int main()
{
    //file name input prompt
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename);

    //error if file cannot be opened
    if(!file.is_open())
    {
        cout << "Error: File could not be opened.\n";
        return EXIT_FAILURE;
    }

    
    vector<TempNode> nodes;
    string line;

    //read lines into temp nodes
    while(getline(file, line))
    {
        vector<string> tokens;
        string temp;
        stringstream ss(line);

        while(getline(ss, temp, '\t'))
            tokens.push_back(temp);

        int level = stoi(tokens[0]);
        int preorder = stoi(tokens[1]);

        string edgeLabel = "";
        string content;

        if(tokens.size() == 3)  //root
            content = tokens[2];
        else    //other nodes
        {

            edgeLabel = tokens[2];
            content = tokens[3];
        }

        //add the temp nodes to the vector
        nodes.push_back({level, preorder, edgeLabel, content});
    }

    //sort nodes by preorder
    sort(nodes.begin(), nodes.end(), [](const TempNode& a, const TempNode& b)
    {
        return a.preorder < b.preorder;
    });


    //create tree
    Node* root = new Node(nodes[0].content, 1);

    vector<Node*> stack;
    stack.push_back(root);

    for(int i = 1; i < nodes.size(); i++)
    {
        int level = nodes[i].level;

        Node* newNode = new Node(nodes[i].content, nodes[i].preorder, nodes[i].edgeLabel);

        while(stack.size() > level)
            stack.pop_back();

        Node* parent = stack.back();
        parent->children.push_back(newNode);

        stack.push_back(newNode);
    }

    //close file. Tree has been built
    file.close();
    cout << "Tree is built. Generating about_tree.txt\n";

    //output file creation
    ofstream outFile("about_tree.txt");

    //error if file cannot be created
    if(!outFile.is_open())
    {
        cout << "Error: File could not be created.\n";
        return EXIT_FAILURE;
    }

    /*TREE VISUALIZATION*/
    outFile << "Tree Visualization\n";
    outFile << "==================\n";
    treeVisualization(root, outFile);
    outFile << "\n";

    /*TREE PROPERTIES*/
    outFile << "Tree Properties\n";
    outFile << "==================\n";
    treeProperties(root, outFile);
    outFile << "\n";

    /*TREE ANALYSIS*/
    outFile << "Tree Analysis\n";
    outFile << "==================\n";
    treeAnalysis(root, outFile);
    
    outFile.close();

    //user inputs
    string command;
    cout << "Which node would you like to explore? Enter position or \"exit\": ";
    cin >> command;

    while(true)
    {
        if(command == "exit")
            break;

        try
        {
            int position = stoi(command);
            if(position >= 0)
            {
                printNodeInfo(root, position);
            }
        }
        catch(...)
        {
            cout << "Error in command. Try again\n";
        }

        cout << "Which node would you like to explore? Enter position or \"exit\": ";
        cin >> command;
    }

    //delete tree
    cout << "Goodbye";
    deleteTree(root);

    return EXIT_SUCCESS;
}