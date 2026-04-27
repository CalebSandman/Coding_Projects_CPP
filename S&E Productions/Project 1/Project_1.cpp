#include <cstdio>
#include <iostream>
#include <unordered_map>
#include <limits>

using namespace std;

enum Type
{
    TYPELESS,
    NORMAL,
    FIRE,
    WATER,
    ELECTRIC,
    GRASS,
    ICE,
    FIGHTING,
    POISON,
    GROUND,
    FLYING,
    PSYCHIC,
    BUG,
    ROCK,
    GHOST,
    DRAGON,
    DARK,
    STEEL,
    FARIY
};

//for printing the Type variable as a string instead of an int. Typeless prints nothing
string typeToString(Type t)
{
    switch(t)
    {
        case NORMAL:return "Normal";
        case FIRE: return "Fire";
        case WATER: return "Water";
        case ELECTRIC: return "Electric";
        case GRASS: return "Grass";
        case ICE: return "Ice";
        case FIGHTING: return "Fighting";
        case POISON: return "Poison";
        case GROUND: return "Ground";
        case FLYING: return "Flying";
        case PSYCHIC: return "Psychic";
        case BUG: return "Bug";
        case ROCK: return "Rock";
        case GHOST: return "Ghost";
        case DRAGON: return "Dragon";
        case DARK: return "Dark";
        case STEEL: return "Steel";
        case FARIY: return "Fairy";
        default: return "";
    }
}

//Node Template
template <typename T1, typename T2, typename T3> class Pkmn
{
    public:
        //data values for the node
        T1 name;
        T2 dexNo;
        T3 type1;
        T3 type2;
        
        //pointers to next and previous nodes
        Pkmn* next;
        Pkmn* prev;

        //constructors
        Pkmn(T1 val1, T2 val2, T3 val3, T3 val4) : name(val1), dexNo(val2), type1(val3), type2(val4), next(nullptr), prev(nullptr) {}
        Pkmn(T1 val1, T2 val2, T3 val3) : name(val1), dexNo(val2), type1(val3), type2(), next(nullptr), prev(nullptr) {}
};




//Circular Linked List Template
template <typename T1, typename T2, typename T3> class Box
{
    //defaults to private

    //pointer to head and tail node
    Pkmn<T1, T2, T3>* head;
    Pkmn<T1, T2, T3>* current;
    int size = 0;

    public:
        //constructor
        Box() : head(nullptr) {}

    /*Insertion functions*/

        //insert new node to end of list
        void add(T1 val1, T2 val2, T3 val3, T3 val4)
        {
            Pkmn<T1, T2, T3>* newPkmn = new Pkmn<T1, T2, T3>(val1, val2, val3, val4);   //create a new node with val1-4
            if(head == nullptr) //if there are no nodes, head becomes the new node
            {
                head = newPkmn;
                head->next = newPkmn;
                head->prev = newPkmn;
            }
            else
            {
                newPkmn->prev = head->prev; //new pkmn points back to where the head pointed back to
                head->prev->next = newPkmn; //the former last pkmn points forward to the new pkmn
                head->prev = newPkmn;       //head points back to the new pkmn
                newPkmn->next = head;       //new pkmn points forward to head
            }
            current = newPkmn;  //current actually points to something now
            size++;
        }
        void insert(T1 val1, T2 val2, T3 val3, T3 val4)
        {
            Pkmn<T1, T2, T3>* newPkmn = new Pkmn<T1, T2, T3>(val1, val2, val3, val4);
            if(head == nullptr) 
            {
                head = newPkmn;
                head->next = newPkmn;
                head->prev = newPkmn;
            }
            else
            {
                newPkmn->next = current->next;  //new pkmn points forward to the current's next
                newPkmn->prev = current;        //new pkmn points back to the current
                current->next = newPkmn;        //current points forward toward the new pkmn
            }
            current = newPkmn;
            size++;
        }
        /*void add(T1 val1, T2 val2, T3 val3)
        {
            Pkmn<T1, T2, T3>* newPkmn = new Pkmn<T1, T2, T3>(val1, val2, val3);
            if(head == nullptr)
            {
                head = newPkmn;
                head->next = newPkmn;
                head->prev = newPkmn;
            }
            else
            {
                newPkmn->prev = head->prev;
                head->prev->next = newPkmn;
                head->prev = newPkmn;
                newPkmn->next = head;
            }
            current = newPkmn;
        }*/



    /*Deletion functions*/

        //Destructor to free memory when the list is destroyed
        void delBox() 
        {
            if(head == nullptr)
                return;
                
            current = head;
            Pkmn<T1, T2, T3>* nextPkmn;
            do
            {
                nextPkmn = current->next;
                delete current;
                current = nextPkmn;
            }while(current != head);
        }
        void del()
        {
            if(current == nullptr)
                return;
            else if(size == 1)  //if only one node
            {
                delete head;
                head = nullptr;
                current = nullptr;
                return;
            }
            if(current == head) //reassigns the head if we delete it
                head = head->next;
            Pkmn<T1, T2, T3>* temp = current->next; //pointer to reassign current to the next Pokemon in the list after deletion
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
            current = temp;
            size--;
        }



    /*Selection functions*/

        //selecting the next and previous pkmn
        void next()
        {
            if(current == nullptr)
                return;
            current = current->next;
        }
        void prev()
        {
            if(current == nullptr)
                return;
            current = current->prev;
        }
        //finds the first pkmn, after the current, based on name, number, or type
        void find(string name)
        {
            if(current == nullptr)
                return;
            Pkmn<T1, T2, T3>* start = current;  //ensures we don't loop forever
            while(current->name != name)
            {
                current = current->next;
                if(current == start)
                {
                    cout << "NOT FOUND\n";
                    return;
                }
            }
            cout << "FOUND\n";
        }
        void find(int num)
        {
            if(current == nullptr)
                return;
            Pkmn<T1, T2, T3>* start = current;  //ensures we don't loop forever
            while(current->dexNo != num)
            {
                current = current->next;
                if(current == start)
                {
                    cout << "NOT FOUND\n";
                    return;
                }
            }
            cout << "FOUND\n";
        }
        void find(Type t1, Type t2)
        {
            if(current == nullptr)
                return;
            Pkmn<T1, T2, T3>* start = current;  //ensures we don't loop forever
            while(     (current->type1 != t1 && current->type1 != t2) || (current->type2 != t1 && current->type2 != t2)       )
            {
                current = current->next;
                if(current == start)
                {
                    cout << "NOT FOUND\n";
                    return;
                }
            }
            cout << "FOUND\n";
        }




    /*Printing functions*/

        //Prints all pokemon in the box
        void printAll()
        {
            if(head == nullptr) //if list is empty do nothing
                return;

            Pkmn<T1, T2, T3>* temp = current;
            current = head;
            do
            {
                cout << "Name:\t" << current->name << endl << "No.\t" << current->dexNo << endl << "Type:\t" << typeToString(current->type1);
                if(current->type2 != TYPELESS)
                    cout << ", " << typeToString(current->type2);
                cout << endl << endl;

                current = current->next;
            }while(current != head);
            current = temp; //reassigns current to where it used to be;
        }
        //Prints the selected pokemon
        void print()
        {
            if(current == nullptr)
                return;
            else
            {
                cout << "Name:\t" << current->name << endl << "No.\t" << current->dexNo << endl << "Type:\t" << typeToString(current->type1);
                if(current->type2 != TYPELESS)
                    cout << ", " << typeToString(current->type2);
                cout << endl << endl;
            }
        }
};










//command enum
//this is for code readability
enum Command
{
    HELP,
    EXIT,
    UNKNOWN,
    ADD,
    INSERT,
    DELETE,
    FIND_NAME,
    FIND_NUM,
    FIND_TYPE,
    NEXT,
    PREV,
    PRINT,
    PRINT_ALL
};

//maps specific strings to the values in the Command enum. Allows for a switch statement while storing user input as a string
//these strings are what the user is expected to enter to run specific commands
Command stringToCommand(string cmd)
{
    unordered_map<string, Command> cmdMap =
    {
        {"help", HELP},         //displays commands and their functions
        {"exit", EXIT},         //exits program
        {"add", ADD},           //adds to end of list
        {"insert", INSERT},     //inserts after the selected node
        {"delete", DELETE},     //deletes the current node
        {"findn", FIND_NAME},   //finds the next node based off of its name
        {"findnum", FIND_NUM},  //finds the next node based off of its number
        {"findt", FIND_TYPE},   //finds the next node based off its types
        {"next", NEXT},         //moves cursor to next node
        {"prev", PREV},         //moves cursor to the previous node
        {"print", PRINT},       //prints the current node
        {"printa", PRINT_ALL}   //prints all nodes
    };

    auto it = cmdMap.find(cmd);
    if(it != cmdMap.end())
        return it->second;
    return UNKNOWN;
}

//maps specific strings to the values in the Type enum. Allows for the user to type the word for the type rather than the number
//these strings are what the user is expected to enter on an ADD or INSERT command
Type stringToType(string str)
{
    unordered_map<string, Type> typeMap =
    {
        {"normal", NORMAL},
        {"fire", FIRE},
        {"water", WATER},
        {"electric", ELECTRIC},
        {"grass", GRASS},
        {"ice", ICE},
        {"fighting", FIGHTING},
        {"poison", POISON},
        {"ground", GROUND},
        {"flying", FLYING},
        {"psychic", PSYCHIC},
        {"bug", BUG},
        {"rock", ROCK},
        {"ghost", GHOST},
        {"dragon", DRAGON},
        {"dark", DARK},
        {"steel", STEEL},
        {"fairy", FARIY}
    };

    auto it = typeMap.find(str);
    if(it != typeMap.end())
        return it->second;
    return TYPELESS;
}

//clears input of extra values
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main()
{
    cout << "Welcome to the Pokemon Box System (PBS)" << endl << endl << "This program is a rudimentary reconstruction of the box system in mainline Pokemon games." << endl << "User functions are described in the accompanied PDF but can also be found in the program by using the \"help\" command." << endl << "Type \"exit\" to exit the application." << endl;

    string command, name, type1Str, type2Str = "";
    int dexNo;
    Box<string, int, Type> myBox;

    while(command != "exit")
    {
        cin >> command;
        
        switch(stringToCommand(command))
        {
            case HELP:
                cout << "Command List: \nhelp: Displays command list \nexit: Closes the program \nadd: Adds a Pokemon to the end of the list \ninsert: Inserts a Pokemon after the selected Pokemon \ndelete: Deletes the selected Pokemon \nfindn: Finds the next Pokemon based off the name \nfindnum: Finds the next Pokemon based off the dex No. \nfindt: Finds the next Pokemon based off the type \nnext: Selects the next Pokemon \nprev: Selects the previous Pokemon \nprint: Prints the selected Pokemon \nprinta: Prints all Pokemon" << endl;
                break;

            case EXIT:
                myBox.delBox();
                break;

            case ADD:
                cout << "Enter name, dex number, and one or two types: ";
                cin >> name >> dexNo >> type1Str;
                if(cin.peek() != '\n' && cin.peek() != EOF)    //checks to see if a second type was inputted
                    cin >> type2Str;
                myBox.add(name, dexNo, stringToType(type1Str), stringToType(type2Str));
                break;

            case INSERT:
                cout << "Enter name, dex number, and one or two types: ";
                cin >> name >> dexNo >> type1Str;
                if(cin.peek() != '\n' && cin.peek() != EOF)    //checks to see if a second type was inputted
                    cin >> type2Str;
                myBox.insert(name, dexNo, stringToType(type1Str), stringToType(type2Str));
                break;

            case DELETE:
                myBox.del();
                break;

            case FIND_NAME:
                cout << "Enter name: ";
                cin >> name;
                myBox.find(name);
                break;
            
            case FIND_NUM:
                cout << "Enter dex No.: ";
                cin >> dexNo;
                myBox.find(dexNo);
                break;

            case FIND_TYPE:
                cout << "Enter one or two types: ";
                cin >> type1Str;
                if(cin.peek() != '\n' && cin.peek() != EOF)
                    cin >> type2Str;
                myBox.find(stringToType(type1Str), stringToType(type2Str));
                break;

            case NEXT:
                myBox.next();
                break;

            case PREV:
                myBox.prev();
                break;

            case PRINT:
                myBox.print();
                break;

            case PRINT_ALL:
                myBox.printAll();
                break;

            default:
                cout << "ERROR: Unknown command" << endl;
                break;
        }
        clearInput();
        //reset values so new pokemon don't take old values
        name = "no_name";
        dexNo = -1;
        type1Str = "typeless";
        type2Str = "typeless";
    }

    return EXIT_SUCCESS;
}