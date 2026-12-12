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
const int NUM_ALGOS = 6;       // Number of Sorting Algorithms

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
 "Merge Sort", "Quick Sort", "Heap Sort"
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
        cin.clear() // resets the error state of the input stream
        cin.ignore() // removes the input from input buffer
    }
    // displays error msg
    cout << RED << "Invalid! Enter " << low << "to" << high << RESET << endl;
}

// copies source arr into destination arr to prevent next alg to recieve an alr sorted arr
void copyArray(int *src, int *dest, *int n){ 
    for(int i = 0; i < n; i++){ // n = num of elements
        *(dest +  i) = *(src + i); 
    }
}

void printBanner(){
    cout << CYAN << BOLD; // changes text color to cyan
    cout << " ╔====================================╗ \n";
    cout << " ║     ALGORITHM VIUSALISER V1.0      ║ \n";
    cout << " ║         sorting algorithms         ║ \n";
    cout << " ╚====================================╝ \n" << RESET; // turns of color and bold format
}

void printMenu(){
    cout << "\n " << GREEN << "1." << RESET << "Visualise a sorting algorithm";
    cout << "\n " << GREEN << "2." << RESET << "Compare all 6 algorithms(time + efficiency)";
    cout << "\n " << GREEN << "3." << RESET << "View saved comparison history";
    cout << "\n " << GREEN << "4." << RESET << "Change animation speed";
    cout << "\n " << GREEN << "5." << RESET << "Exit\n\n";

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