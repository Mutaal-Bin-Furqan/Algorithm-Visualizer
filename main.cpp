#include <iostream>   // Standard Input/Output
#include <iomanip>    // Input/Output Manipulators
#include <string>     // Dynamic & Safe String
#include <chrono>     // Modern Handling Time
#include <cstdlib>    // C Utility Toolbox
#include <ctime>      // Older Handling Time Inherited from C
#include <fstream>    // File Handeling

#ifdef _WIN32    // Compilor Identifies the System
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>  // For Windows
#else
    #include <unistd.h>   // For Linux
#endif

using namespace std;

const int MAX_SIZE = 5000;     // Biggest Array the Program will ever Handle
const int VISUAL_LIMIT = 20;   // Biggest Array the Program can Draw
const int NUM_ALGOS = 4;       // Number of Sorting Algorithms

struct Stats {                 // Stats is a struct (custom data type) that stores the Performance Counters of a Sorting Algorithm
    long comparisons;
    long swaps;
};

bool showSteps = true;   // true = animate, false = silent (for timing)
int delayMs = 400;       // Pause between steps

const string RESET = "\033[0m", RED = "\033[91m", GREEN = "\033[92m",   // Colors
 YELLOW = "\033[93m", CYAN = "\033[96m", MAGENTA = "\033[95m",
 GRAY = "\033[90m", BOLD = "\033[1m";

const string ALGO_NAMES[NUM_ALGOS] = {
 "Bubble Sort", "Selection Sort", "Insertion Sort",
 "Merge Sort"
};

// TASK 1
void clearScreen(){
    cout << "\033[2J\033[H"; // clears terminal screen when returned to main menu
}

// to make sure the user chooses the right range
int readInt(string prompt, int low, int high){
    int value;  // num taken from user

    // keeps asking user until they enter a valid num
    while(true){

        cout << prompt;  // shows "enter choice"

        if(cin >> value && value >= low && value <= high){
            cin.ignore(10000, '\n'); // removes any extra input from the input buffer
            return value;
        }

        // if input is invalid
        cin.clear(); // resets the error state of the input stream
        cin.ignore(); // removes the input from input buffer
    }
    // displays error msg
    cout << RED << "Invalid! Enter " << low << "to" << high << RESET << endl;
}

// copies source arr into destination arr to prevent next alg to recieve an alr sorted arr
void copyArray(int *src, int *dest, int n){ 
    for(int i = 0; i < n; i++){ // n = num of elements
        *(dest +  i) = *(src + i); 
    }
}

void printBanner(){
    cout << CYAN << BOLD; // changes text color to cyan
    cout << " ╔====================================╗ \n";
    cout << " ║        ALGORITHM VIUSALISER        ║ \n";
    cout << " ║         sorting algorithms         ║ \n";
    cout << " ╚====================================╝ \n" << RESET; // turns of color and bold format
}

void printMenu(){
    cout << "\n " << GREEN << "1." << RESET << "Visualise a sorting algorithm";
    cout << "\n " << GREEN << "2." << RESET << "Compare all 4 algorithms";
    cout << "\n " << GREEN << "3." << RESET << "View saved comparison history";
    cout << "\n " << GREEN << "4." << RESET << "Change animation speed";
    cout << "\n " << GREEN << "5." << RESET << "Exit\n\n";

}

// Draws the array as horizontal bars.
void drawBars(int arr[], int n, int a, int b, bool done, Stats &s, string title) {

// to remove previous display of bars and show updated one
clearScreen();

cout << MAGENTA << BOLD << " >> " << title << " <<" << RESET << "\n\n";

// display every element of the array
for (int i = 0; i < n; i++) {

// setting default color to cyan
// if array not sorted it will appear cyan
string color = CYAN;

// if done is true make the bar green (sorting complete)
if (done) color = GREEN;

// if first element equals a, make it red(active element)
else if (i == a) color = RED;

// second positon, yellow (partner element)
else if (i == b) color = YELLOW;

// set(2), reserves 2 spaces for index so the numbs can line up
cout << GRAY << " [" << setw(2) << i << "] " << RESET << color;

// printing bars acc to value, bigger element, bigger block
for (int k = 0; k < arr[i]; k++) cout << "█";
cout << RESET << " " << arr[i] << "\n";
}

// tells user what each color means
cout << "\n " << RED << "■" << RESET << " active "
<< YELLOW << "■" << RESET << " partner "
<< GREEN << "■" << RESET << " sorted\n";

//shows number of comparisons and swaps made
cout << " Comparisons: " << BOLD << s.comparisons << RESET
<< " Swaps/Moves: " << BOLD << s.swaps << RESET << endl;
}


// we need to pause b/w the sorting steps so user can see bars changing
void sleepMs(int ms) {

// checks whether the program is being complied on windows
#ifdef _WIN32
    Sleep(ms); // if windows, uses ms to pause
#else
    usleep(ms * 1000);  // else uses microseconds if not windows
#endif //  end of ifdef
}

// Every sorting function calls this after each step
// uses setspeed delay during animation 
void showStep(int arr[], int n, int a, int b, Stats &s, string title) {
    
    // checks whether animation is enabled
    if (!showSteps) return;   // silent mode(running sorting alg w/o showing )
    
    // display array as colored bars
    drawBars(arr, n, a, b, false, s, title);

    // func to pause the program(speed selected by user)
    sleepMs(delayMs);         
}


// displays the final sorted array
void showFinal(int arr[], int n, Stats &s, string title) {

// displays final bars, no such index as -1 so i == a false(no highlighting as yellow or red)
drawBars(arr, n, -1, -1, true, s, title + " - DONE!");
}

// letting the user choose animation speed
void setSpeed() {
cout << "\n 1. Slow 2. Medium 3. Fast\n";

// calls read int func with range 1 to 3
int c = readInt(" Speed: ", 1, 3);
switch (c) {
case 1: delayMs = 800; break;
case 2: delayMs = 400; break;
case 3: delayMs = 100; break;
}
cout << GREEN << " Speed updated!" << RESET << endl;
}

void getArray(int arr[], int &n) {

// gives 2 options to user
cout << "\n 1. Random array\n 2. Type my own numbers\n";

// takes input from user with a proper range
int choice = readInt(" Choice: ", 1, 2);

// asks user how many elements they want in array
n = readInt(" How many elements (2-20)? ", 2, VISUAL_LIMIT);

// if user selects choice 1, program generates random numbers
if (choice == 1) {

// runs for every element in the array
for (int i = 0; i < n; i++)

// rand = generates randm num, %46 = remainder 0 to 45, +5 = shifts range to 5 to 50
arr[i] = rand() % 46 + 5; 
}

// if user wants to enter their own numbers
else {
for (int i = 0; i < n; i++)
arr[i] = readInt(" Enter number (1-50): ", 1, 50);
}
}
//TASK 2
void swapValues(int *a, int*b){    //swaps two integers directly in memory using their pointers so changes stay permanent.

    int temp =*a;   // save the value at address 'a' in 'temp' so we dont lose it when overwriting *a
    *a=*b;    // copy value from address b into address a
    *b=temp; // put the original *a value from temp into *b
}

void bubbleSort (int arr[], int n, Stats &s){   //bubble sort chcecks adjacent elements and swaps them if in wrong order
    // pushing the  largest remaining value to the end on every pass

    for(int i=0; i<n-1; i++){     //outer loop runs up to (n-1) passes to sort array
        bool swapped = false;     // tracks if any swap happens in this pass(starts as false)
                                  
        for (int j=0; j<n-i-1; j++){   //inner loop scans unsorted adjacent pairs
                                       //'-i' skips already sorted items at the end
        s.comparisons++ ;               //count one comparison

        if (arr[j]> arr[j+1]) {        //if left element is greater than right element, they are out of order
            swapValues(&arr[j], &arr[j+1]);  // swap the two adjacent elements

            s.swaps++;     // count one swap
            swapped= true;  // record that a swap occured in this pass
        }
        showStep (arr, n, j, j+1, s, "Bubble Sort");  // visualize the current step and highlight indices j and j+1
      }
      if (!swapped) break;    // if no swaps happened in a pass, the array is already sorted. Stop early

    }
}

void selectionSort(int arr[], int n, Stats &s){    //finds smallest remaining value in unsorted part and moves it to front index

    for(int i=0; i<n-1; i++){    //index 'i' is the target position to fill next
        int minIndex = i;        //start by assuming index 'i'  holds the smallest value

        for(int j= i+1; j<n; j++){        //scan remaining elements to the right of 'i'
            s.comparisons++;              //count one comparison

            if (arr[j] < arr[minIndex]) minIndex = j;        //update minIndex if a smaller value is found at 'j'
            showStep (arr, n, i, minIndex,s, "Selection Sort");     //visualize current scan index 'j' and smallest found so far
        }

        if (minIndex != i){            //swap only if a smaller value was found past index 'i'
            swapValues(&arr[i], &arr[minIndex]);         //move smallest value to index i using pointers
            s.swaps++;        //count swap

            showStep(arr, n, i, minIndex, s, "Selection Sort");    //show swap step between 'i' and 'minIndex'
        }
    }
}
void insertionSort(int arr[], int n, Stats &s) {          //inserts each element into its proper spot on the sorted left side.

    for (int i = 1; i < n; i++) {                         // start at index 1 as index 0 is already sorted
        int key = arr[i];                                 // value to insert into the left side
        int j = i - 1;                                    // index immediately left of key
                                   
        while (j >= 0) {                                  // Shift elements right while 'j' stays inside the array
            s.comparisons++;                              // Count comparison

            if (arr[j] > key) {                           // is left value bigger than key?
                arr[j + 1] = arr[j];                      // shift value right by 1 index
                s.swaps++;                                // Count shift in swaps

                showStep(arr, n, j, j + 1, s, "Insertion Sort"); // Show shift step between j and j+1
                j--;                                      // move left to check next value

            } else {                                      // Found right spot   //left value is not larger than 'key'
                break;                                    // exit the shift loop
            }
        }
        arr[j + 1] = key;                                 // Insert key at open index after shifted values
        showStep(arr, n, j + 1, -1, s, "Insertion Sort"); // Show final placement (-1 = no second highlight)
    }
}

// TASK 3

void merge(int arr[], int left, int mid, int right, int n, Stats &s) 
   
{   /*So, Basically, this function is used to merge the two halves of the array that have been divided by the mergeSort function
    It takes in the array, the left index, the mid index, the right index, the size of the array, 
    and a Stats object to keep track of comparisons and swaps.*/
    
    
    
    
    int temp[MAX_SIZE];                                             
    int i = left, j = mid + 1, k = 0;  // i is the index for the left half of the array, j is the index for the right half of the array, and k is the index for the temporary array


    while (i <= mid && j <= right) // The loop runs while both parts still have values.

    {

        s.comparisons++; // Increment the comparison counter


        if (arr[i] <= arr[j]) // If the value in the left half is less than or equal to the value in the right half, it is added to the temporary array

            temp[k++] = arr[i++];

        else                 // else, the value in the right half is added to the temporary array

            temp[k++] = arr[j++];
    }

    while (i <= mid)  // copy the remaining elements of the left half, if any

        temp[k++] = arr[i++];

    while (j <= right) // copy the remaining elements of the right half, if any

        temp[k++] = arr[j++];

    for (int x = 0; x < k; x++) // copy the sorted elements back to the original array

    {
        arr[left + x] = temp[x]; // Copy the sorted elements back to the original array

        s.swaps++;                 // Increment the swap counter

        showStep(arr, n, left + x, -1, s, "Merge Sort");// Show the current step of the sorting process

    }
}

void mergeSort(int arr[], int left, int right, int n, Stats &s)  // arr[]: Entered by the user, left: index 0 or first element, right: last element, n: SIZE of the array

{

    if (left >= right) //Checks if the array has more than 1 element if not the function returns none

        return;

    int mid = (left + right) / 2; // Divides the array into two parts

    mergeSort(arr, left, mid, n, s);   // Divides the indivitual elements before the midpoint

    mergeSort(arr, mid + 1, right, n, s);// Divides the indivitual elements after the midpoint hence the +1

    merge(arr, left, mid, right, n, s); // Calls the mesge function to merge indivitual elements into one ascending or descending order
}

// TASK 4

// Runs any algorithm by its menu number (SWITCH)

void runAlgorithm(int choice, int arr[], int n, Stats &s) {
 switch (choice) {
 case 1: bubbleSort(arr, n, s); break;
 case 2: selectionSort(arr, n, s); break;
 case 3: insertionSort(arr, n, s); break;
 case 4: mergeSort(arr, 0, n - 1, n, s); break;
 }
}

// Saves the table to results.txt

void saveResults(double results[][3], int n) {
 ofstream file("results.txt", ios::app);
 file << "--- Comparison, array size " << n << " ---\n";
 for (int a = 0; a < NUM_ALGOS; a++) {                                  // "left" alligns text to the left edge of its field
 file << left << setw(16) << ALGO_NAMES[a]                              // "setw(16)" If a name is shorter than 16 characters, spaces are added so rows don't shift left or right unevenly
 << " time(ms): " << fixed << setprecision(3) << results[a][0]          // "fixed" + "setprecision(3)" locks output to 3 decimal places
 << " comparisons: " << (long)results[a][1]
 << " swaps: " << (long)results[a][2] << "\n";
 }
 file << "\n";
 cout << GREEN << " Saved to results.txt" << RESET << endl;
}

// Reads results.txt and prints it

void viewHistory() {
    ifstream file("results.txt");
    if (!file) {                 // If file does not exists
        cout << YELLOW << "\n  No history yet. Run a comparison and save it first." << RESET << endl;
        return;
    }
    cout << "\n";
    string line;
    while (getline(file, line, '\n'))        // Treats end of line "\n" as stopping point
        cout << "  " << line << "\n";
}

// Comparison of All

void compareAll() {
 static int original[MAX_SIZE];     // static does same work as const, but inside the function (creates it globally)
 static int work[MAX_SIZE];
 int n = readInt("\n Array size for the test (10-5000): ", 10, MAX_SIZE);     // asks you how many random numbers to put in the test array, forces your answer to be a valid integer between 10 and MAX_SIZE, and saves that count in n
 for (int i = 0; i < n; i++) original[i] = rand() % 10000;

    double results[NUM_ALGOS][3];   // 2D ARRAY: 4 rows x 3 columns
    showSteps = false;              // no animation (to get precise time)
        for (int a = 0; a < NUM_ALGOS; a++) {
        int reps = (n < 500) ? 1000 : 1;    // tiny arrays sort too fast to time once, so repeat and average
        double totalMs = 0;
        Stats s = {0, 0};
        for (int r = 0; r < reps; r++) {
            copyArray(original, work, n);   // fresh unsorted copy every run
            s.comparisons = 0;              // reset counters so they describe ONE run
            s.swaps = 0;
            auto start = chrono::steady_clock::now();   // steady_clock = high precision timer
            runAlgorithm(a + 1, work, n, s);            // runs specific algorithm
            auto end = chrono::steady_clock::now();
            totalMs += chrono::duration<double, milli>(end - start).count();   // add this run's time
        }
        results[a][0] = totalMs / reps;     // average time of one run
        results[a][1] = s.comparisons;
        results[a][2] = s.swaps;
    }
    showSteps = true;

    int fastest = 0;                // find the fastest
    for (int a = 1; a < NUM_ALGOS; a++)
        if (results[a][0] < results[fastest][0]) fastest = a;

    cout << "\n\n  " << BOLD << left << setw(16) << "Algorithm" << right
         << setw(12) << "Time (ms)" << setw(14) << "Comparisons" << setw(10) << "Swaps"
         << RESET << "\n  " << string(52, '-') << "\n";
    for (int a = 0; a < NUM_ALGOS; a++) {
        cout << "  " << (a == fastest ? GREEN : "") << left << setw(16) << ALGO_NAMES[a] << right
             << setw(12) << fixed << setprecision(3) << results[a][0]
             << setw(14) << (long)results[a][1]
             << setw(10) << (long)results[a][2]
             << (a == fastest ? "  <- fastest" : "") << RESET << "\n";
    }

    cout << "\n  Save this table to results.txt? (1 = yes, 2 = no)\n";           // asks user if he wants to save or not
    if (readInt("  Choice: ", 1, 2) == 1)
        saveResults(results, n);
}
// TASK 1 continued
// Option 1 // created to visualise diff kinds of sorting
void visualise() {
cout << "\n";

// displaying names of the sorting
for (int i = 0; i < 4; i++)
cout << " " << (i + 1) << ". " << ALGO_NAMES[i] << "\n";

// gets user algorithm choice
int algo = readInt("\n Choose algorithm (1-4): ", 1, 4);

// shared visual limit = 20, arr[20], stores 20 numbs for sorting
int arr[VISUAL_LIMIT];
int n;
// get arr from user and n stores elements
getArray(arr, n); 

// to make comparison and swaps equal to zero
Stats s = {0, 0};

// enables animation(option 1, user wants to see it)
showSteps = true;

// calls runalgorithm (algo = option selected by user for sorting )
runAlgorithm(algo, arr, n, s);

// displays final result
// algo -1 bcz arr position starts at 0 where as user selects options 1 - 4
showFinal(arr, n, s, ALGO_NAMES[algo - 1]);
}
int main() {

// time(0) gets the curent time and generates new set of num each time
srand(time(0));  

// compile the program if running on windows
#ifdef _WIN32

// changes windows terminal code to show block characters clearly
system("chcp 65001 > nul"); 

// allows window to display colors used in our program
system("");
// end of windows only code
#endif

// runs until Exit
while (true) { 
clearScreen();
printBanner();
printMenu();
int choice = readInt(" Enter choice: ", 1, 5);
switch (choice) {
case 1: visualise(); break;
case 2: compareAll(); break;
case 3: viewHistory(); break;
case 4: setSpeed(); break;
case 5:
cout << CYAN << "\n Thanks for using Algorithm Visualiser!\n" << RESET;
return 0;
}
cout << "\n Press Enter to return to the menu...";
cin.get();
}
}
