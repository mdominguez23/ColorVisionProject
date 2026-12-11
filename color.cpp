#include "Color.h"
using namespace std;


Color::Color() {
    hex = "#000000";
    red = 0;
    green = 0;
    blue = 0;
}

// Checks that code looks like #RRGGBB
bool Color::setFromHex(string code) {
    
    if (code.length() != 7 || code[0] != '#') {
        return false;
    }

    
    for (int i = 1; i <= 6; i++) {
        char ch = code[i];
        if (!((ch >= '0' && ch <= '9') ||
              (ch >= 'A' && ch <= 'F') ||
              (ch >= 'a' && ch <= 'f'))) {
            return false;
        }
    }

    
    hex = code;
    red = hexDigitValue(code[1]) * 16 + hexDigitValue(code[2]);
    green = hexDigitValue(code[3]) * 16 + hexDigitValue(code[4]);
    blue = hexDigitValue(code[5]) * 16 + hexDigitValue(code[6]);
    return true;
}


void Color::simulate(int visionType) {
    double newR = red;
    double newG = green;
    double newB = blue;

    switch (visionType) {
        case 1:   // protanopia (red-blind)
            newR =  0.152286 * red + 1.052583 * green - 0.204868 * blue;
            newG =  0.114503 * red + 0.786281 * green + 0.099216 * blue;
            newB = -0.003882 * red - 0.048116 * green + 1.051998 * blue;
            break;
        case 2:   // deuteranopia (green-blind)
            newR =  0.367322 * red + 0.860646 * green - 0.227968 * blue;
            newG =  0.280085 * red + 0.672501 * green + 0.047413 * blue;
            newB = -0.011820 * red + 0.042940 * green + 0.968881 * blue;
            break;
        case 3:   // tritanopia (blue-blind)
            newR =  1.255528 * red - 0.076749 * green - 0.178779 * blue;
            newG = -0.078411 * red + 0.930809 * green + 0.147602 * blue;
            newB =  0.004733 * red + 0.691367 * green + 0.303900 * blue;
            break;
        default:  
            return;
    }

    
    if (newR < 0) {
        newR = 0;
    } else if (newR > 255) {
        newR = 255;
    }
    if (newG < 0) {
        newG = 0;
    } else if (newG > 255) {
        newG = 255;
    }
    if (newB < 0) {
        newB = 0;
    } else if (newB > 255) {
        newB = 255;
    }

    red = newR;
    green = newG;
    blue = newB;
}

double Color::getBrightness() const {
    return 0.299 * red + 0.587 * green + 0.114 * blue;
}

string Color::getHex() const {
    return hex;
}


int Color::hexDigitValue(char ch) const {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    } else if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    } else {
        return ch - 'a' + 10;
    }
}

