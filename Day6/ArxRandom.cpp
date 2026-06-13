#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string>
#include <random> // Required for generating random 32-bit inputs

// ========================================================================
// --- 1. HELPER FUNCTIONS ---
// ========================================================================

// The ARX Left Rotation Helper
uint32_t rotl(uint32_t value, int shift) {
    return (value << shift) | (value >> (32 - shift));
}

// Helper function to print the 16-word array as a 4x4 hex grid
void print_matrix(const uint32_t matrix[16], const std::string& title) {
    std::cout << "--- " << title << " ---\n";
    for (int i = 0; i < 16; ++i) {
        std::cout << "0x" << std::setfill('0') << std::setw(8) << std::hex << matrix[i] << "  ";
        if ((i + 1) % 4 == 0) std::cout << "\n";
    }
    std::cout << "\n";
}

// ========================================================================
// --- 2. THE SALSA20 ENGINE ---
// ========================================================================

// The Quarter-Round Blender (ARX Chain Reaction)
void quarter_round(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) {
    b ^= rotl(a + d, 7);
    c ^= rotl(b + a, 9);
    d ^= rotl(c + b, 13);
    a ^= rotl(d + c, 18);
}

// The 2-Round Debug Engine
void salsa20_block(uint32_t keystream_out[16], const uint32_t original_state[16]) {
    uint32_t x[16];
    
    // Step 1: Copy the pristine state into the working matrix 'x'
    for (int i = 0; i < 16; ++i) {
        x[i] = original_state[i];
    }

    std::cout << "\n[*] Starting Engine: 2-Round Salsa20 Execution...\n\n";
    print_matrix(x, "INITIAL STATE (Random Inputs)");

    // ==========================================================
    // ROUND 1: The Column Shuffling (Vertical)
    // ==========================================================
    quarter_round(x[0], x[4], x[8],  x[12]); // Column 0
    quarter_round(x[5], x[9], x[13], x[1]);  // Column 1 
    quarter_round(x[10], x[14], x[2], x[6]); // Column 2 
    quarter_round(x[15], x[3], x[7], x[11]); // Column 3 

    print_matrix(x, "STATE AFTER ROUND 1 (Columns Scrambled)");

    // ==========================================================
    // ROUND 2: The Row Shuffling (Horizontal)
    // ==========================================================
    quarter_round(x[0], x[1], x[2],  x[3]);  // Row 0
    quarter_round(x[5], x[6], x[7],  x[4]);  // Row 1 
    quarter_round(x[10], x[11], x[8], x[9]); // Row 2 
    quarter_round(x[15], x[12], x[13], x[14]);// Row 3 

    print_matrix(x, "STATE AFTER ROUND 2 (Rows Scrambled)");

    // Step 3: The Final Lock (Z = X + X_n)
    for (int i = 0; i < 16; ++i) {
        keystream_out[i] = x[i] + original_state[i];
    }
}

// ========================================================================
// --- 3. MAIN EXECUTION ---
// ========================================================================

int main() {
    // 1. Setup the C++ Random Number Generator
    std::random_device rd;  // Obtains a random seed from your computer's hardware
    std::mt19937 gen(rd()); // Seeds the standard Mersenne Twister engine
    
    // Define the range: From 0 to the absolute maximum 32-bit hex value (0xFFFFFFFF)
    std::uniform_int_distribution<uint32_t> dist(0, 0xFFFFFFFF);

    uint32_t initial_state[16];

    // 2. Fill the matrix with completely random 32-bit numbers
    for (int i = 0; i < 16; ++i) {
        initial_state[i] = dist(gen);
    }

    // 3. Create the empty bucket for the output
    uint32_t keystream[16];

    // 4. Run the Engine!
    salsa20_block(keystream, initial_state);
    
    // 5. Print the final locked output
    print_matrix(keystream, "FINAL KEYSTREAM Z (Output)");

    return 0;
}