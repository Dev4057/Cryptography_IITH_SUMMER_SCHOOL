#include <iostream>
#include <vector>
#include <iomanip>
// The S box have the ability of only taking 6 bnits and throwing 4 bits so then the more than 6 bit cannot be taken 
// S-box 1 (from your provided tables)
const int WEAK_S_BOXES[8][4][16] = {
    {
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    {
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    {
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    {
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    {
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
    },
    {
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
    },
    {
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
    },
    {
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
    }
};

// ==========================================
// 1. Hardware Functions
// ==========================================

//This function is only used to extract binary values of row from any number that is given like 40 34 etc and it is called in the compute ddt function
static inline int extract_row(int x) {
    // DES Rule: Row = bit 5 (outermost) and bit 0 (innermost)
    int bit_5 = (x >> 5) & 1;
    int bit_0 = x & 1;
    return (bit_5 << 1) | bit_0;
}
//This function is only used to extract binary values of column from any number that is given like 40 34 etc and it is called in the compute ddt function

static inline int extract_col(int x) {
    // DES Rule: Column = the inner 4 bits (bits 4, 3, 2, 1)
    return (x >> 1) & 0x0F;
}

// ==========================================
// 2. The DDT Builder
// ==========================================
std::vector<std::vector<int>> compute_ddt(const int sbox[4][16]) {
    
    // Step 1: Build the blank scoreboard
    // 64 rows (Input Differences), 16 columns (Output Differences), filled with 0s.
    std::vector<std::vector<int>> ddt(64, std::vector<int>(16, 0));

    // Step 2: The Master Loops
    // Outer loop locks in the "Red Dye" difference we want to test
    // Yh starting mai delaki value tum decide karoge and the x1 value bhi tum hi decide karoge 
    // Matlab basicaly vo mai hi jayegii 
    for (int delta_X = 0; delta_X < 64; ++delta_X) {
        
        // Inner loop cycles through all possible normal inputs (Bucket 1)
        // X1 ka value set hoo rha hai yaha 
        for (int X1 = 0; X1 < 64; ++X1) {
            
            // 1. Calculate Bucket 2 using XOR logic
            //uske baad kya hoga ki yeh jo x2 yeh hume pata nhi hai and instead of aur ek loop lagane se acca hum use jo bhi hume difference pata hai usko x1 ke saath XOR krr hai rhe 
            int X2 = X1 ^ delta_X;

            // 2. Push Bucket 1 through the S-Box
            // yaha prr ek baar x1 mi gaya toh use basically kya karo is binary mai convert krr valo and fir y1 bhi miljayega 
            int r1 = extract_row(X1);
            int c1 = extract_col(X1);
            int Y1 = sbox[r1][c1];


            // 3. Push Bucket 2 through the S-Box
            // And yaha prr x2 se y2 find out krr lo jaise y1 find out kiya hai 
            int r2 = extract_row(X2);
            int c2 = extract_col(X2);
            int Y2 = sbox[r2][c2];

            // 4. Find the Output Difference (Where the Red Dye came out)
            //fir kya karo is hum basically rhe delta_y find out karege cause hume y1 and y2 mil gaye 
            int delta_Y = Y1 ^ Y2;

            // 5. Add the tally mark to the scoreboard!

            // Yaha prr jakar kya karenge is basically hume jo bhi difference milahai y ka and x difference jo humne deide kiya hai uspe jaa krr +1 krr dege 
            ddt[delta_X][delta_Y]++;
        }
    }
    
    return ddt;
}

// ==========================================
// 3. Main Function
// ==========================================
int main() {
    std::cout << "======================================================================\n";
    std::cout << "              MASTER DIFFERENCE DISTRIBUTION TABLE (DDT)              \n";
    std::cout << "======================================================================\n\n";

    // Loop through all 8 S-Boxes
    for (int b = 0; b < 8; ++b) {
        
        // 1. Build the DDT for the current S-Box
        std::vector<std::vector<int>> my_ddt = compute_ddt(WEAK_S_BOXES[b]);

        // 2. Print the Header for this specific S-Box
        std::cout << "======================================================================\n";
        std::cout << "                             S-BOX " << (b + 1) << "                              \n";
        std::cout << "======================================================================\n";
        std::cout << " dX | ";
        for (int col = 0; col < 16; ++col) {
            std::cout << std::setw(3) << col << " ";
        }
        std::cout << "\n----|-----------------------------------------------------------------\n";

        // 3. Print all 64 Rows for this S-Box
        for (int row = 0; row < 64; ++row) {
            
            std::cout << std::setw(3) << row << " | "; 
            
            for (int col = 0; col < 16; ++col) {
                // The Hacker Trick: Replace '0' with a '.' to make vulnerabilities pop out
                if (my_ddt[row][col] == 0) {
                    std::cout << "  . "; 
                } else {
                    std::cout << std::setw(3) << my_ddt[row][col] << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n\n"; // Add space before printing the next S-Box
    }

    return 0;
}