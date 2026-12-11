#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "Color.h"
using namespace std;


string suggestSafeColor(const Color &problemColor, int visionType);
void printLine(ofstream &report, string message);

// suggestion palette: 8 colors that stay distinguishable for colorblind viewers
const int NUM_SAFE = 8;
const string SAFE_HEX[NUM_SAFE] = {"#000000", "#E69F00", "#56B4E9", "#009E73",
                                   "#F0E442", "#0072B2", "#D55E00", "#CC79A7"};

int main() {
    const int MAX_COLORS = 10;
    Color palette[MAX_COLORS];
    int count;
    bool allSafe = true;   

    
    do {
        cout << "How many colors are in your palette (2-10): ";
        cin >> count;
        if (cin.fail()) {         
            cin.clear();
            cin.ignore(1000, '\n');
            count = 0;         
        }
        if (count < 2 || count > MAX_COLORS) {
            cout << "Try again.\n";
        }
    } while (count < 2 || count > MAX_COLORS);

    
    int visionType;
    do {
        cout << "Choose a vision type:\n"
             << "1. Protanopia (red-blind)\n"
             << "2. Deuteranopia (green-blind)\n"
             << "3. Tritanopia (blue-blind)\n"
             << "4. Normal vision\n"
             << "Choice: ";
        cin >> visionType;
        if (cin.fail()) {          
            cin.clear();
            cin.ignore(1000, '\n');
            visionType = 0;    
        }
        if (visionType < 1 || visionType > 4) {
            cout << "Try again.\n";
        }
    } while (visionType < 1 || visionType > 4);

    // Read each color as a hex code, re-asking until it is valid
    
    for (int i = 0; i < count; i++) {
        string hexInput;
        bool valid = false;

        while (!valid) {
            cout << "Color " << i + 1 << " - enter hex code (like #FF8000): ";
            cin >> hexInput;
            valid = palette[i].setFromHex(hexInput);
            if (!valid) {
                cout << "Invalid hex code. Use # followed by 6 digits/letters A-F.\n";
            }
        }

        palette[i].simulate(visionType);
    }

    
    ofstream report("palette_report.txt");
    if (!report) {
        cout << "Error: could not open palette_report.txt\n";
    }

    
    int i = 0;
    while (i < count) {
        int j = i + 1;
        while (j < count) {
            double gap = abs(palette[i].getBrightness() - palette[j].getBrightness());

            
            if (gap < 30) {
                printLine(report, "Color " + to_string(i + 1) + " (" + palette[i].getHex()
                          + ") and Color " + to_string(j + 1) + " (" + palette[j].getHex()
                          + "): Hard to tell apart.");
                string suggestion = suggestSafeColor(palette[i], visionType);
                printLine(report, "  Suggestion: replace Color " + to_string(j + 1) + " with "
                          + suggestion + " from the Okabe-Ito colorblind-safe palette.");
                allSafe = false;
            } else if (gap < 70) {
                printLine(report, "Color " + to_string(i + 1) + " and " + to_string(j + 1)
                          + ": Okay to tell apart.");
            } else {
                printLine(report, "Color " + to_string(i + 1) + " and " + to_string(j + 1)
                          + ": Easy to tell apart.");
            }
            j++;
        }
        i++;
    }

    
    if (allSafe) {
        printLine(report, "\nYour palette looks good!");
        printLine(report, "Every pair of colors has enough brightness difference to be told apart.");
    } else {
        printLine(report, "\nWarning: Some colors in your palette are too similar.");
        printLine(report, "People with color blindness may not be able to tell them apart.");
    }

    report.close();
    return 0;
}

// Tries every  color and returns the one whose brightness is farthest from problemColor 
string suggestSafeColor(const Color &problemColor, int visionType) {
    string bestHex = "";
    double bestGap = -1;
    for (int k = 0; k < NUM_SAFE; k++) {
        Color safe;
        safe.setFromHex(SAFE_HEX[k]);
        safe.simulate(visionType);
        double gap = abs(safe.getBrightness() - problemColor.getBrightness());

        if (gap > bestGap) {
            bestGap = gap;
            bestHex = SAFE_HEX[k];
        }
    }
    return bestHex;
}


// Prints a message to the screen and also writes it to the report file
void printLine(ofstream &report, string message) {
    cout << message << endl;
    report << message << endl;
}