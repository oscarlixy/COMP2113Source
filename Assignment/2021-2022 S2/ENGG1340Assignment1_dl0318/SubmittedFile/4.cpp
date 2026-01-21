#include <iostream>
#include <cstdlib>      // for calling srand(), rand()
#include <ctime>        // for calling time()

#define SPADE   "\xE2\x99\xA0"
#define CLUB    "\xE2\x99\xA3"
#define HEART   "\xE2\x99\xA5"
#define DIAMOND "\xE2\x99\xA6"
#define NUMCARDS  5

using namespace std;

void DealHand(int cards[]){
    int x;
    cin >> x;                                 //read integer
    srand(x);                           //use the integer as a seed
    for (int i = 0; i <= 4; i++){            //generate 5 "random" numbers
        cards[i] = rand()%52;                //make sure the number is between 0 - 51 and store those number into an array
    }
}

//SPADE : 0 - 12
//HEART : 13 - 25
//CLUB : 26 - 38
//DIAMOND : 39 - 51

void PrintHand(const int cards[]){
    string suit[]={SPADE,HEART,CLUB,DIAMOND};
    string value[]={"A","2","3","4","5","6","7","8","9","10","J","Q","K"}; //define two string array to store the suit and value
    for (int i = 0; i <= 4; i++){
        cout << value[cards[i] % 13] << suit[cards[i] / 13] << " ";                 //print the array by for loop
    }
    cout << endl;
}

bool IsFourOfAKind(const int cards[]){            // return if the hand is a four of a kind
    int count_value[13];                          //array to store card value
    for (int i = 0; i <= 12; i++)                 //initial array
        count_value[i] = 0;
    for (int i = 0 ; i <= 4; i++)                 //get all card value and store to count_value
        count_value[cards[i]%13]++;
    for (int j = 0 ; j <= 12; j++){               //traverse all element in the array, if there are four same value, return ture
        if (count_value[j] == 4)
            return true;
    }
    return false;
}

bool IsFullHouse(const int cards[]){              // return if the hand is a full house
    if (IsFourOfAKind(cards))                     //if the card is Four of a Kind, it must contain full house
        return false;
    int count_value[13];                          //array to store card value
    int diff = 0;                                 //int to identify different of pair
    for (int i = 0; i <= 12; i++)                 //initial array
        count_value[i] = 0;
    for (int i = 0 ; i <= 4; i++)                 //get all card value and store to count_value
        count_value[cards[i]%13]++;
    for (int i = 0 ; i <= 12 ; i++){              //find different card value by loop
        if (count_value[i] != 0)
            diff++;
    }
    if (diff == 2)                               //if there are only two different value in the array, it must be full house
        return true;
    return false;
}

bool IsFlush(const int cards[]){                 // return if the hand is a flush
    if (cards[0]/13 == cards[1]/13 && cards[1]/13 == cards[2]/13 && cards[2]/13 == cards[3]/13 && cards[3]/13 == cards[4]/13) //check whether all the suit is the same
        return true;
    return false;
}

bool IsThreeOfAKind(int cards[]){                // return if the hand is a three of a kind
    if (IsFullHouse(cards) || IsFourOfAKind(cards))  //if it is full house of four of a kind, it must contain three of a kind
        return false;
    int count_value[13];                          //array to store card value
    for (int i = 0; i <= 12; i++)                 //initial array
        count_value[i] = 0;
    for (int i = 0 ; i <= 4; i++)                 //get all card value and store to count_value
        count_value[cards[i]%13]++;
    for (int j = 0 ; j <= 12; j++){               //traverse all element in the array, if there are four same value, return ture
        if (count_value[j] == 3)
            return true;
    }
    return false;
}

bool IsTwoPair(int cards[]){                     // return if the hand is a two pair
    if (IsThreeOfAKind(cards))                   //if the cards is three of a kind it must contain two pairs
        return false;
    int count_value[13];
    int pairs = 0;                                 //int to identify number of pairs
    for (int i = 0; i <= 12; i++)                 //initial array
        count_value[i] = 0;
    for (int i = 0 ; i <= 4; i++)                 //get all card value and store to count_value
        count_value[cards[i]%13]++;
    for (int i = 0 ; i <= 12 ; i++){              //find different card value by loop
        if (count_value[i] == 2)                  //if any two cards is same, it must be a pair
            pairs++;
    }
    if (pairs == 2)                               //check whether there are two pairs
        return true;
    return false;
}

bool IsOnePair(int cards[]){                     // return if the hand is a one pair
    if (IsTwoPair(cards))                        //if the card is two pairs, it must contain two pairs
        return false;
    int count_value[13];
    int pairs = 0;                                //int to identify number of pairs
    for (int i = 0; i <= 12; i++)                 //initial array
        count_value[i] = 0;
    for (int i = 0 ; i <= 4; i++)                 //get all card value and store to count_value
        count_value[cards[i]%13]++;
    for (int i = 0 ; i <= 12 ; i++){              //find different card value by loop
        if (count_value[i] == 2)                  //get all the pair
            pairs++;
    }
    if (pairs == 1)                               //check whether there are one pair
        return true;
    return false;
}

int main()
{
  int hand[NUMCARDS];   // declare an array of 5 integers to store a hand
  DealHand(hand);
  PrintHand(hand);
  if (IsFourOfAKind(hand))		//check Four of a kind
      cout << "four of a kind";
  else if (IsFullHouse(hand))	//check full house
      cout << "full house";
  else if (IsFlush(hand))		//check flush
      cout << "flush";
  else if (IsThreeOfAKind(hand)) //check three of a kind
      cout << "three of a kind";
  else if (IsTwoPair(hand))		//check two pairs
      cout << "two pair";
  else if (IsOnePair(hand))		//check one pair
      cout << "one pair";
  else
      cout << "others";			//not the above = others
  cout << endl;
  return 0;
}
