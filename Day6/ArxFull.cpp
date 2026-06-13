#include <iostream>
#include <iomanip>
#include <cstdint>
#include <random>

// ========================================================================
// --- 1. THE SALSA20 ENGINE (2-Round Debug Version) ---
// ========================================================================

uint32_t rotl(uint32_t value, int shift) {
    return (value << shift) | (value >> (32 - shift));
}

// Visual Helper
void print_matrix(const uint32_t matrix[16], const std::string& title) {
    std::cout << "--- " << title << " ---\n";
    for (int i = 0; i < 16; ++i) {
        std::cout << "0x" << std::setfill('0') << std::setw(8) << std::hex << matrix[i] << "  ";
        if ((i + 1) % 4 == 0) std::cout << "\n";
    }
    std::cout << "\n";
}

void quarter_round(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) {
    b ^= rotl(a + d, 7);
    c ^= rotl(b + a, 9);
    d ^= rotl(c + b, 13);
    a ^= rotl(d + c, 18);
}

void salsa20_block(uint32_t keystream_out[16], const uint32_t original_state[16]) {
    uint32_t x[16];
    for (int i = 0; i < 16; ++i) { x[i] = original_state[i]; }

    // Round 1 (Columns)
    quarter_round(x[0], x[4], x[8],  x[12]);
    quarter_round(x[5], x[9], x[13], x[1]); 
    quarter_round(x[10], x[14], x[2], x[6]);
    quarter_round(x[15], x[3], x[7], x[11]);

    // Round 2 (Rows)
    quarter_round(x[0], x[1], x[2],  x[3]);
    quarter_round(x[5], x[6], x[7],  x[4]); 
    quarter_round(x[10], x[11], x[8], x[9]);
    quarter_round(x[15], x[12], x[13], x[14]);

    // Final Lock (Z = X + X_n)
    for (int i = 0; i < 16; ++i) {
        keystream_out[i] = x[i] + original_state[i];
    }
}

// ========================================================================
// --- 2. DIFFERENTIAL CRYPTANALYSIS LABORATORY ---
// ========================================================================

int main() {
    // Setup Random Hardware Seed
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> dist(0, 0xFFFFFFFF);

    int NUM_TRIALS = 1000000;
    int flip_tally = 0;

    std::cout << "[*] INITIATING CRYPTANALYSIS PROTOCOL...\n";
    std::cout << "[*] Target: 2-Round Salsa20 Algorithm\n\n";

    for (int i = 0; i < NUM_TRIALS; i++) {
        
        // 1. Generate Matrix A (Pure Random)
        uint32_t matrix_A[16];
        for (int j = 0; j < 16; ++j) {
            matrix_A[j] = dist(gen); 
        }

        // 2. Generate Matrix B (Clone of A)
        uint32_t matrix_B[16];
        for (int j = 0; j < 16; ++j) {
            matrix_B[j] = matrix_A[j];
        }

        // 3. Inject the Fault: Flip the 31st bit of Index 0
        matrix_B[0] ^= (1U << 31);

        // 4. Fire the Engine
        uint32_t keystream_A[16];
        uint32_t keystream_B[16];
        salsa20_block(keystream_A, matrix_A);
        salsa20_block(keystream_B, matrix_B);

        // 5. Calculate the Output Difference (XOR, not multiply!)
        uint32_t output_difference = keystream_A[0] ^ keystream_B[0];

        // 6. Visual Showcase (ONLY for the very first loop)
        if (i == 0) {
            std::cout << "========================================================\n";
            std::cout << "               SHOWCASE: LOOP 1 OF 100,000             \n";
            std::cout << "========================================================\n\n";

            print_matrix(matrix_A, "INPUT MATRIX A (Random State)");
            print_matrix(matrix_B, "INPUT MATRIX B (Fault Injected: Index 0, Bit 31 flipped)");
            
            print_matrix(keystream_A, "OUTPUT KEYSTREAM A");
            print_matrix(keystream_B, "OUTPUT KEYSTREAM B");

            std::cout << "--- THE XOR COLLISION (Finding the Differences) ---\n";
            std::cout << "Output A [0] : 0x" << std::setw(8) << std::setfill('0') << std::hex << keystream_A[0] << "\n";
            std::cout << "Output B [0] : 0x" << std::setw(8) << std::setfill('0') << std::hex << keystream_B[0] << "\n";
            std::cout << "XOR Result   : 0x" << std::setw(8) << std::setfill('0') << std::hex << output_difference << "\n";
            std::cout << "(Any bit that is a '1' in the XOR Result means that bit flipped!)\n\n";
            
            std::cout << "========================================================\n";
            std::cout << "[*] Executing remaining 99,999 loops in the background...\n\n";
        }

        // 7. The Scoreboard (Check if the 14th bit flipped)
        int bit_14 = (output_difference >> 14) & 1;
        if (bit_14 == 1) {
            flip_tally++;
        }
    }

    // --- 3. FINAL STATISTICAL REPORT ---
    double percentage = (static_cast<double>(flip_tally) / NUM_TRIALS) * 100.0;

    std::cout << "========================================================\n";
    std::cout << "              FINAL CRYPTANALYSIS REPORT                \n";
    std::cout << "========================================================\n";
    std::cout << "Target     : 31st Bit of Input 0 -> 14th Bit of Output 0\n";
    std::cout << "Total Runs : " << std::dec << NUM_TRIALS << "\n";
    std::cout << "Flips Seen : " << flip_tally << "\n";
    std::cout << "Probability: " << percentage << "%\n\n";

    if (percentage > 48.0 && percentage < 52.0) {
        std::cout << "[SUCCESS] The 14th bit acts like a perfectly fair coin.\n";
        std::cout << "[SUCCESS] The cipher is highly secure against this differential.\n";
    } else {
        std::cout << "[WARNING] MASSIVE STATISTICAL BIAS DETECTED!\n";
        std::cout << "[WARNING] The 14th bit is predictable. The cipher is mathematically broken.\n";
    }

    return 0;
}