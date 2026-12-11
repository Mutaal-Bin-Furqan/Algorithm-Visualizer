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



// TASK 3

//task sss
void clearScreen(){
    cout << "\033[2J\033[H"; 
}
// TASK 4
