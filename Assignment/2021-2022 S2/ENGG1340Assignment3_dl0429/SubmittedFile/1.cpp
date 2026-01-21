#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>

using namespace std;

struct Node
{
    int value;
    Node * next;
};

Node *tail = NULL;

// output the linked list
void print_list(Node * head)
{
    Node * current = head;
    while (current != NULL)
    {
        // process the current node, e.g., print the content
        cout << current->value << " -> ";
        current = current->next;
    }
    cout << "NULL\n";
}

// output the sum
void print_sum(Node * head)
{
    Node * current = head;
    string temp;
    string sum = "";
    while (current != NULL)
    {
        // process the current node, e.g., print the content
        temp = to_string(current->value);
        if (current->next != NULL){
            if (temp.length() == 2)
                sum = "0" + to_string(current->value) + sum;    //if the current integer is only two digits, add a zero before the two digits
            else if (temp.length() == 1)
                sum = "00" + to_string(current->value) + sum;    //if the current integer is only one digits, add two zero before the two digits
            else if (temp == "0")
                sum = "000" + sum;                                  //if the current integer is 0, output 000
            else
                sum = to_string(current->value) + sum;
        }
        else
            sum = to_string(current->value) + sum;
        current = current->next;
    }
    cout << sum;
}

// insert a value as a node to the head of a linked list
void tail_insert(Node * & head, int v)
{
    Node * p = new Node;
    p->value = v;
    p->next = NULL;
    if (head == NULL){
        head = p;
        tail = p;
    }
    else{
        tail->next = p;
        tail = p;
    }

}

// delete the head node from a linked list
void delete_head( Node * & head)
{
    if (head != NULL) {
        Node * p = head;
        head = head->next;
        delete p;
    }
}

// free an entire linked list
void delete_list(Node * & head)
{
    while ( head != NULL )
    {
        delete_head(head);
    }
}

// double the capacity of an array
// array: input array
// size: original size of array, updated to new size of array
void grow_array( char * & array, int & size )
{
    if (array == NULL)
        return;

    int newSize = size * 2;

    // doubled the size of the array;
    char * tmp = new char [ newSize ];
    // copy original contents
    for (int i = 0; i < size; ++i)
        tmp[i] = array[i];

    delete [] array;

    array = tmp;
    size = newSize;
}

// get a number from a user
// by reading character by character until a space is hit
// use dynamic array to store the digits
// digits:  character array that stores the digits of the number
// numDigits: number of digits read from input
void input_num(char * & digits, int & numDigits)
{
    int arraysize = 32;
    digits = new char [arraysize];
    char c;
    int numRead = 0;

    // read each digit as a character until a white space is hit
    c = cin.get();
    while (!isspace(c))
    {
        if (numRead >= arraysize)
            grow_array( digits, arraysize );

        digits[numRead] = c;
        numRead++;

        c = cin.get();
    }

    numDigits = numRead;

}

// get a large integer from user input
// and store in a linked list of Node
// each node stores the value of a chunk of 5 digits taken from the large integer
// e.g., if the input is 999999999, the linked list is
// 999 -> 999 -> 999 -> NULL
//
Node * create_num_list()
{
    // TASK 1a: declare a pointer pointing to the head of the link list
    Node * head = NULL;

    string str;
    char * digits = NULL;  // a dynamic array for storing an input number
    int numDigits;
    int val;

    // get a number from the user
    input_num( digits, numDigits);

    // scan the digits in reverse, and create a list of nodes for
    // the value of every 5 digits
    str.clear();
    for (int i = numDigits-1; i >=0; --i) {
        str = digits[i] + str;
        if (str.length()==3) {
            val = atoi(str.c_str());

            // TASK 1b: insert a value as a node to the tail of the linked list
            tail_insert(head, val);

            str.clear();
        }
    }
    // the digits array is scanned and there are still digits
    // stored in str that are not inserted into the list yet
    if (!str.empty()) {
        val = atoi(str.c_str());

        // TASK 1c: insert a value as a node to the head of the linked list
        tail_insert(head, val);
    }

    if (digits != NULL) {
        delete [] digits;

    }

    // TASK 1d: return the pointer to the linked list
    return head;
}

Node * SumList(Node * n1, Node * n2){
    // initialize the
    int val;
    string str;
    string temp = "";
    int carry = 0;
    Node * head = NULL;
    Node * curr1 = n1, * curr2 = n2;
    while (curr1 != NULL or curr2 != NULL){
        if (curr1 == NULL){
            str = to_string(curr2->value + carry);          //if curr1 is NULL, add the carry and curr2
            curr2 = curr2->next;
        }
        else if (curr2 == NULL){
            str = to_string(curr1->value + carry);          //if curr2 is NULL, add the carry and curr1
            curr1 = curr1->next;
        }
        else{
            str = to_string(curr1->value + curr2->value + carry);  //if both are not NULL, add them together with carry
            curr1 = curr1->next;
            curr2 = curr2->next;
        }
        if (str.length() == 4){                                        //if the length of the number is 4 digits
            temp = temp + str[1]+str[2]+str[3];                        //get the last 3 digits
            val = atoi(temp.c_str());
            tail_insert(head, val);
            temp.clear();
            carry = 1;                                                 //and turn carry to 1;
        }
        else{
            carry = 0;
            tail_insert(head, atoi(str.c_str()));              //else insert directly
            temp.clear();
        }
    }
    if (carry == 1)                                                  //if both curr is NULL, and carry is 1
        tail_insert(head, 1);                                     //insert 1 directly
    return head;
}



int main()
{
    Node * n1, * n2, *n3;

    n1 = create_num_list();
    cin.get();       // skip the '>' sign
    cin.get();       // the space after the '>' sign
    n2 = create_num_list();
    n3 = SumList(n1, n2);    //create a linked list with the sum of two linked list

    //call print_list() on n1 and n2 for checking
    print_list(n1);
    print_list(n2);
    print_list(n3);
    //call print_sum() on n3 to output the sum of two numbers
    print_sum(n3);
    cout << endl;
    //free the linked lists
    delete_list(n1);
    delete_list(n2);
    delete_list(n3);

    return 0;
}
