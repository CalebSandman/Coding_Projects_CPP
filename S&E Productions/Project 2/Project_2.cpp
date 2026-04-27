//#include <cstdio>
#include <iostream>
#include <random>
#include <algorithm>
#include <vector>
#include <stdexcept>

using namespace std;



/**********************************************
    Enums for Card suit and rank
**********************************************/

enum Suit
{
    SPADES,
    DIAMONDS,
    CLUBS,
    HEARTS
};

enum Rank
{
    ACE = 1,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,   //end of standard 13 card suit
    BLACKJACK,
    BLACKERJACK
};



/**********************************************
    Templates for Cards(node) and Deck(stack)
**********************************************/

//Card (Node) Template
template <typename SuitType, typename RankType> class Card
{
    public:
        //card suit and value
        SuitType suit;
        RankType rank;

        //pointers to next node
        Card* next;

        //constructor
        Card(SuitType val1, RankType val2) : suit(val1), rank(val2), next(nullptr){}
};

//Deck (Stack) Template
template <typename SuitType, typename RankType> class Deck
{
    //pointers to cards
    Card<SuitType, RankType>* head;

    //size var
    int size = 0;

    public:
        //constructor
        Deck() : head(nullptr){}

        //stack functions
        bool empty()
        {
            return size == 0;
        }

        Card<SuitType, RankType> top()
        {
            if(empty())
                throw runtime_error("Deck is empty");
            return *head;
        }

        void pop()
        {
            if(empty())
                return;
            
            Card<SuitType, RankType>* temp;
            temp = head;
            head = head->next;
            delete temp;
            size--;
        }

        void push(Suit s, Rank r)
        {
            Card<SuitType, RankType>* pushed_card = new Card<SuitType, RankType>(s, r);
            if(size == 0)
                head = pushed_card;
            else
            {
                Card<SuitType, RankType>* temp;
                temp = head;
                head = pushed_card;
                head->next = temp;
            }

            size++;
        }

        void delete_deck()
        {
            while(!empty())
                pop();
        }
};



/**********************************************
    Player Classes
**********************************************/

class Player
{
    public:
        int hand_val = 0;

        void hit(Deck<Suit, Rank>& hit_deck)
        {
            //adds top card's rank to hand
            int x = hit_deck.top().rank;
            if(x == 16)
                hand_val += 43;
            else
                hand_val += x;

            //display the card
            display_card(hit_deck.top());

            //removes the top card
            hit_deck.pop();
        }

        void display_card(Card<Suit, Rank> hand_card)
        {
            switch(hand_card.rank)
            {
                case ACE: cout << "Ace of "; break;
                case TWO: cout << "Two of "; break;
                case THREE: cout << "Three of "; break;
                case FOUR: cout << "Four of "; break;
                case FIVE: cout << "Five of "; break;
                case SIX: cout << "Six of "; break;
                case SEVEN: cout << "Seven of "; break;
                case EIGHT: cout << "Eight of "; break;
                case NINE: cout << "Nine of "; break;
                case TEN: cout << "Ten of "; break;
                case JACK: cout << "Jack of "; break;
                case QUEEN: cout << "Queen of "; break;
                case KING: cout << "King of "; break;
                case BLACKJACK: cout << "Blackjack of "; break;
                case BLACKERJACK: cout << "Blackerjack of "; break;
            }
            switch(hand_card.suit)
            {
                case SPADES: cout << "Spades" << endl; break;
                case DIAMONDS: cout << "Diamonds" << endl; break;
                case CLUBS: cout << "Clubs" << endl; break;
                case HEARTS: cout << "Hearts" << endl; break;
            }
        }
};

class Dealer : public Player
{
    public:
        void hit(Deck<Suit, Rank>& hit_deck)
            {
                //adds top card's rank to hand
                int x = hit_deck.top().rank;
                if(x == 16)
                    hand_val += 43;
                else
                    hand_val += x;

                //removes the top card
                hit_deck.pop();
            }
};



/**********************************************
    Main Function
**********************************************/

int main()
{
    //intro text
    string command;
    cout << "Welcome to Blackerjack \nIt's like Blackjack but the goal is to get as close to 42 without going over \nType \"play\" to start \nType \"exit\" to exit \nType \"help\" for a more info and a command list \n" << endl;
    cin >> command;
    
    //Deck creation
    Deck<Suit, Rank> blackerjack;

    //main loop, when command = "exit" program closes
    while(command != "exit")
    {
        if(command == "help")
        {
            cout << "Commands: \n\"hit\" - draw another card \n\"stand\" - end your turn and let the Dealer draw" << endl;
            cout << "Rules: \n1. Player and Dealer both draw two cards. \n2. Aces are always have a value of 1. Face cards have a value of 11, 12, and 13. Each suit has a Blackjack and Blackerjack worth 14 and 15. \n3. Dealer must draw if its hand value is lower than 34. \n4. Get as close to 42 without going over. Getting exactly 42 instantly wins the game" << endl;
        }
        else if(command == "play")
        {

            /**********************************************
                Game Setup
            **********************************************/

            //vector to hold the cards before they are shuffled
            vector<Card<Suit, Rank>> card_vector;
            for(int s = 0; s < 4; s++)
                for(int r = 0; r < 15; r++)
                    card_vector.push_back(Card{(Suit)(s), (Rank)(r + 1)});

            //RNG and shuffle
            random_device rd;
            mt19937 g(rd());
            shuffle(card_vector.begin(), card_vector.end(), g);
            for(const auto& c : card_vector)
                blackerjack.push(c.suit, c.rank);

            //creation of Player and Dealer
            Player the_player;
            Dealer the_dealer;

            /*
            //test print to confirm shuffle
            for (const auto& c : card_vector)
            cout << c.suit << " (" << c.rank << ")\n";
            */

            
            /**********************************************
                Game Loop
            **********************************************/
        //play and dealer get two cards
            the_player.hit(blackerjack);
            the_player.hit(blackerjack);
            the_dealer.hit(blackerjack);
            the_dealer.hit(blackerjack);
            while(command != "stand")   //allow player to hit until they stand
            {
                //show player and dealer hand values
                cout << "You: " << the_player.hand_val << endl;
                cout << "Dealer: " << the_dealer.hand_val << endl;

                //check for player bust or hand value of 42
                if(the_player.hand_val > 42)
                {
                    cout << "BUST \nThe Dealer wins"<< endl << endl;
                    break;
                }
                else if(the_player.hand_val == 42)
                {
                    cout << "BLACKERJACK! \nThe Player wins" << endl << endl;
                    break;
                }

                //ensure command is "hit" or "stand"
                do
                {
                    cout << "H/S: ";
                    cin >> command; //hit or stand
                    cout << endl;
                } while(command != "hit" && command != "stand");

                if(command == "hit")
                    the_player.hit(blackerjack);
                else if(command == "stand") //dealer turns
                {
                    while(the_dealer.hand_val < 34) //dealer hits when at 34 or lower
                    {
                        the_dealer.hit(blackerjack);
                        cout << "Dealer: " << the_dealer.hand_val << endl;
                    }

                    //win conditions
                    if(the_player.hand_val > the_dealer.hand_val)
                        cout << "The Player wins" << endl << endl;
                    else if(the_player.hand_val < the_dealer.hand_val && the_dealer.hand_val <= 42)
                        cout << "The Dealer wins" << endl << endl;
                    else if(the_dealer.hand_val > 42)
                        {
                            cout << "Dealer BUST \nThe Player wins" << endl << endl;
                            break;
                        }
                    else
                        cout << "Push (Tie)" << endl << endl;
                }
            }
        }

        cin >> command;
    }

    blackerjack.delete_deck();
    return EXIT_SUCCESS;
}