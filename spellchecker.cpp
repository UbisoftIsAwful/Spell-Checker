#include <iostream>
#include <iomanip>
#include <fstream>
#include <string.h>

using namespace std;

//print a row of a 2d array
void printrow(int array[], int rowsize) {
    for(int i = 0; i < rowsize; i++) {
        cout << setw(5) << array[i];
    }
    cout << '\n';
}

//returns a value representing how misspelled a word is 0 being perfeclty spelled
int checkspelling(string teststring, string userstring) {
    //string to test user input against
    //string teststring = "test";

    //2d array the size of the test array plus one by the user array plus one
    int array [userstring.size() + 1][teststring.size() + 1];

    //set the bottom left corner to 0
    array[0][0] = 0;

    //set bottom row to 2 plus element to the left (represents if all characters are selected as blank)
    for(int i = 1; i < userstring.size() + 1; i++) {
        array[i][0] = array[i - 1][0] + 2;
    }

    //set left column to 2 plus element below (represents if all characters are selected as blank)
    for(int j = 1; j < teststring.size() + 1; j++) {
        array[0][j] = array[0][j - 1] + 2;
    }

    //nested for loop that iterates to every element of the 2d array
    for(int j = 1; j < teststring.size() + 1; j++) {
        for(int i = 1; i < userstring.size() + 1; i++) {
            //declaring important variables
            int match = 0;

            bool uservowel;
            bool testvowel;

            //if the current element of the user string is a vowel set uservowel to true
            if(userstring[i - 1] == 'a' ||
               userstring[i - 1] == 'e' ||
               userstring[i - 1] == 'i' ||
               userstring[i - 1] == 'o' ||
               userstring[i - 1] == 'u' ||
               userstring[i - 1] == 'y') 
               {uservowel = true;}

            //otherwise set uservowel to false
            else {uservowel = false;}

            //if the current element of the test string is a vowel set testvowel to true
            if(teststring[j - 1] == 'a' ||
               teststring[j - 1] == 'e' ||
               teststring[j - 1] == 'i' ||
               teststring[j - 1] == 'o' ||
               teststring[j - 1] == 'u' ||
               teststring[j - 1] == 'y') 
               {testvowel = true;}
               
            //otherwise set test vowel to false
            else {testvowel = false;}

            //if the 2 characters match set match to 0
            if(userstring[i - 1] == teststring[j - 1]) {match = 0;}
            //otherwise if they are both vowels or both consonats set match to 1
            else if(uservowel == testvowel) {match = 1;}
            //otherwise they must be a consonant compared to a vowel so set match to 3
            else {match = 3;}

            //declare some useful ints
            int right, up, diagonal;

            //set right to the member on the left plus 2 (if character in teststring is considered blank)
            right = array[i - 1][j] + 2;
            //set left to the member below plus 2 (if character in userstring is considered blank)
            up = array[i][j - 1] + 2;
            //set diagonal to the member down left of the current member plus match
            diagonal = array[i - 1][j - 1] + match;

            //find the lowest of right, left, and diagonal
            int lowest = right;

            if (up < lowest) {lowest = up;}
            if (diagonal < lowest) {lowest = diagonal;}

            //set the current member to the lowest of the three
            array[i][j] = lowest;
        }
    }

    /*
    //print all rows of 2d array
    for(int i = userstring.size(); i >= 0; i--) {
        printrow(array[i], teststring.size() + 1);
    }
    */

    return array[userstring.size()][teststring.size()];
}

void printcloseststrings(int closness[10], string strings[10]) {
    cout << "Closest strings: \n";
    cout << setw(2) << "Index" << setw(14) << "String" << setw(10) << "Closeness\n";

    for(int i = 0; i < 10; i++) {
        cout << setw (2) << i << ": " << setw(14) << strings[i] << setw(10) << closness[i] << '\n';
    }
}

//main function
int main() {
    int worddistance[10];
    string closeststrings[10];

    for(int i = 0; i < 10; i++) {
        worddistance[i] = 100;
    }

    //ask user for a string to test
    string userinput;
    cout << "Please enter a word to spell check: ";
    cin >> userinput;

    //open dictionary file
    ifstream dictionary;

    dictionary.open("dictionary.txt");

    if(!dictionary.is_open()) {
        cerr << "ERROR: File not opened";
        exit;
    }

    string testinput;

    //for every word in the given dictionary
    while(dictionary >> testinput) {
        //return the nearness of the current word of the dictionary
        int spellingnearness = checkspelling(testinput, userinput);

        //for every element of the 10 string list
        for(int i = 0; i < 10; i++) {
            //if the nearness of the current word is less than the nearness of the current array element
            if(spellingnearness < worddistance[i]) {
                //set array elements to the current string and nearness
                worddistance[i] = spellingnearness;
                closeststrings[i] = testinput;

                //break out of for loop
                break;
            }
        }
    }

    printcloseststrings(worddistance, closeststrings);

    

    //call checkspelling fucntion on user inputted string
    //checkspelling(userinput);
    return 0;
}//end of main